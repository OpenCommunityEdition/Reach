#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\logic_matchmaking_seeker.cpp"

/* ---------- headers */

#include <string.h>

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\networking\logic\logic_matchmaking_seeker.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\logic_matchmaking_query_builder.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_search_stage_descriptions[k_matchmaking_search_stage_count] =
{
    "best",
    "acceptible",
};

/* ---------- public code */

void c_matchmaking_seeker::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(36, m_flags.test(_matchmaking_seeker_search_in_progress_bit));
    if (!m_flags.test(_matchmaking_seeker_search_failed_bit))
    {
        update_session_search();
    }
}

void c_matchmaking_seeker::search_begin(s_matchmaking_session_properties const * session_properties, c_matchmaking_quality * matchmaking_quality)
{
    initialize();
    set_search_properties(session_properties);
    m_search_start_time = network_time_get();
    if (!network_session_tracker_start(_network_session_tracker_sort_desirability, _network_session_qos_status_data_matchmaking, matchmaking_quality))
    {
        generate_event(_event_error, "networking:logic:matchmaking_seeker: failed to start session tracker, we got nothing");
        m_flags.set(_matchmaking_seeker_search_failed_bit, true);
    }
    else
    {
        m_flags.set(_matchmaking_seeker_search_in_progress_bit, true);
    }
}

unsigned long network_time_get(void)
{
    unsigned long time;
    if (network_time_globals.clock_paused)
    {
        time = network_time_globals.time;
    }
    else
    {
        time = network_time_get_exact();
    }
    return time;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void c_matchmaking_seeker::search_end(void)
{
    assert_tag_debug_untracked_jul_11_2011(81, m_flags.test(_matchmaking_seeker_search_in_progress_bit));
    if (m_flags.test(_matchmaking_seeker_online_search_in_progress_bit))
    {
        cleanup_online_session_search();
    }
    network_session_tracker_stop();
    m_flags.set(_matchmaking_seeker_search_in_progress_bit, false);
}

void c_matchmaking_seeker::search_clear_outstanding_and_move_on(void)
{
    assert_tag_debug_untracked_jul_11_2011(101, m_flags.test(_matchmaking_seeker_search_in_progress_bit));
    if (m_flags.test(_matchmaking_seeker_online_search_in_progress_bit))
    {
        cleanup_online_session_search();
    }
    m_flags.set(_matchmaking_seeker_online_search_results_being_tracked_bit, false);
    network_session_tracker_clear();
}

bool c_matchmaking_seeker::get_session_to_join(s_suitable_matchmaking_session * session_out)
{
    bool success = false;
    long tracked_session_count = network_session_tracker_get_session_count();
    assert_tag_debug_untracked_jul_11_2011(121, m_flags.test(_matchmaking_seeker_search_in_progress_bit));
    assert_tag_debug_untracked_jul_11_2011(122, session_out);
    if (m_flags.test(_matchmaking_seeker_online_search_results_being_tracked_bit))
    {
        update_tracked_sessions();
        for (long tracked_session_index = 0; tracked_session_index < tracked_session_count; tracked_session_index++)
        {
            s_network_session_tracker_session_status session_status;
            network_session_tracker_get_session_status(tracked_session_index, &session_status);
            if (session_status.status == _tracked_session_completed_full_qos)
            {
                bool session_data_obtained = network_session_tracker_get_session_data(tracked_session_index, &session_out->tracked_session_data);
                assert_tag_debug_untracked_jul_11_2011(143, session_joinable_for_current_search_latency(session_out));
                assert_tag_debug_untracked_jul_11_2011(144, session_data_obtained);
                success = true;
                break;
            }
        }
    }
    return success;
}

void c_matchmaking_seeker::notify_session_join_failed(s_suitable_matchmaking_session const * session, e_life_cycle_join_result join_result)
{
    assert_tag_debug_untracked_jul_11_2011(159, search_in_progress());
    if (m_current_query_index == NONE)
    {
        generate_event(_event_warning, "networking:logic:matchmaking_seeker: query index is invalid, not marking join failed");
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(169, m_current_query_index >= 0);
        m_session_searches[m_current_query_index].status.join_results[join_result]++;
        if (!network_session_tracker_try_and_mark_session_unsuitable(&session->tracked_session_data.description, _session_unsuitable_join_failed))
        {
            generate_event(_event_warning, "networking:logic:matchmaking_seeker: failed to mark join failure as unsuitable");
        }
    }
}

bool c_matchmaking_seeker::search_in_progress(void) const
{
    return m_flags.test(_matchmaking_seeker_search_in_progress_bit);
}

unsigned long c_matchmaking_seeker::get_initial_search_start_time(void) const
{
    assert_tag_debug_untracked_jul_11_2011(198, search_in_progress());
    return m_search_start_time;
}

unsigned long c_matchmaking_seeker::get_current_search_start_time(void) const
{
    unsigned long search_start_time = network_time_get();
    assert_tag_debug_untracked_jul_11_2011(208, search_in_progress());
    if (m_current_query_index >= 0)
    {
        search_start_time = m_session_searches[m_current_query_index].status.start_timestamp;
    }
    return search_start_time;
}

long c_matchmaking_seeker::get_total_session_search_count(void) const
{
    long search_count = 0;
    if (search_in_progress())
    {
        search_count = m_total_session_searches;
    }
    return search_count;
}

e_matchmaking_search_stage c_matchmaking_seeker::get_session_search_stage(void) const
{
    return m_search_stage;
}

long c_matchmaking_seeker::get_session_search_query_index(void) const
{
    long query_index = 0;
    if (m_current_search_stage_query_index == NONE)
    {
        query_index = 0;
    }
    else
    {
        query_index = m_current_search_stage_query_index;
    }
    return query_index;
}

bool c_matchmaking_seeker::is_session_search_in_desperation(void) const
{
    bool in_desperation = false;
    if (get_session_search_stage() == _matchmaking_search_stage_acceptible && m_flags.test(_matchmaking_seeker_no_more_queries_available_for_current_stage_bit))
    {
        in_desperation = true;
    }
    return in_desperation;
}

long c_matchmaking_seeker::get_total_sessions_contacted_count(void) const
{
    long total_contacted = 0;
    if (search_in_progress())
    {
        total_contacted = m_current_sessions_contacted_count + m_total_sessions_contacted_count;
    }
    return total_contacted;
}

void c_matchmaking_seeker::get_current_skill_range(long * skill_min_out, long * skill_max_out) const
{
    *skill_min_out = 1;
    *skill_max_out = 1;
    if (m_current_query_index >= 0)
    {
        *skill_min_out = m_session_searches[m_current_query_index].query.min_skill_level;
        *skill_max_out = m_session_searches[m_current_query_index].query.max_skill_level;
    }
}

long c_matchmaking_seeker::get_current_sessions_joinable_count(void) const
{
    long joinable_count = 0;
    if (m_current_query_index >= 0)
    {
        joinable_count = m_session_searches[m_current_query_index].status.full_qos_completed_count;
    }
    return joinable_count;
}

bool c_matchmaking_seeker::current_search_has_pending_or_outstanding_qoses(void) const
{
    bool pending_or_outstanding = false;
    assert_tag_debug_untracked_jul_11_2011(317, search_in_progress());
    if (m_current_query_index >= 0)
    {
        s_matchmaking_session_search const * current_search = &m_session_searches[m_current_query_index];
        pending_or_outstanding = current_search->status.qos_desired_count > 0 || current_search->status.probe_only_qos_completed_count > 0;
    }
    return pending_or_outstanding;
}

long c_matchmaking_seeker::current_search_get_tracked_session_count(void) const
{
    long tracked_session_count = 0;
    if (m_current_query_index >= 0)
    {
        s_matchmaking_session_search const * current_search = &m_session_searches[m_current_query_index];
        tracked_session_count = current_search->status.tracked_session_count;
    }
    return tracked_session_count;
}

s_matchmaking_session_properties const * c_matchmaking_seeker::get_current_session_properties(void) const
{
    assert_tag_debug_untracked_jul_11_2011(349, search_in_progress());
    return &m_session_properties;
}

void c_matchmaking_seeker::get_search_query_progress(
    e_matchmaking_search_query_state * query_states_out,
    s_replicated_life_cycle_matchmaking_query_result * query_results_out,
    long result_count,
    long joining_query_index) const
{
    e_matchmaking_search_query_state query_state = _matchmaking_search_query_state_none;
    assert_tag_debug_untracked_jul_11_2011(362, search_in_progress());
    memset(query_results_out, 0, result_count * sizeof(s_replicated_life_cycle_matchmaking_query_result));
    if (m_flags.test(_matchmaking_seeker_online_search_in_progress_bit))
    {
        query_state = _matchmaking_search_query_state_1;
    }
    else if (m_flags.test(_matchmaking_seeker_online_search_results_being_tracked_bit))
    {
        query_state = _matchmaking_search_query_state_2;
        long tracked_session_count = network_session_tracker_get_session_count();
        for (long tracked_session_index = 0; tracked_session_index < tracked_session_count; tracked_session_index++)
        {
            s_network_session_tracker_session_status session_status;
            s_replicated_life_cycle_matchmaking_query_result query_result;
            query_result.state = _replicated_life_cycle_matchmaking_query_result_state_none;
            network_session_tracker_get_session_status(tracked_session_index, &session_status);
            long remapped_index = m_query_results_progress_map[session_status.insertion_index];
            assert_tag_debug_untracked_jul_11_2011(389, VALID_INDEX(remapped_index, result_count));
            switch (session_status.status)
            {
            case _tracked_session_status_none:
                query_result.state = _replicated_life_cycle_matchmaking_query_result_state_none;
                break;
            case _tracked_session_qos_needed:
                query_result.state = _replicated_life_cycle_matchmaking_query_result_state_qos_needed;
                break;
            case _tracked_session_completed_probe_only_qos:
                query_result.state = _replicated_life_cycle_matchmaking_query_result_state_probe_completed;
                break;
            case _tracked_session_completed_full_qos:
                query_result.state = _replicated_life_cycle_matchmaking_query_result_state_full_qos_completed;
                break;
            case _tracked_session_unsuitable:
                query_result.state = _replicated_life_cycle_matchmaking_query_result_state_unsuitable;
                break;
            }
            if (joining_query_index == session_status.insertion_index)
            {
                query_result.state = _replicated_life_cycle_matchmaking_query_result_state_joining;
            }
            query_results_out[remapped_index] = query_result;
        }
    }
    *query_states_out = query_state;
}

void c_matchmaking_seeker::set_session_properties(s_matchmaking_session_properties const * session_properties)
{
    assert_tag_debug_untracked_jul_11_2011(428, search_in_progress());
    assert_tag_debug_untracked_jul_11_2011(429, session_properties);
    generate_event(
        _event_message,
        "networking:logic:matchmaking_seeker: new session properties have been set, clearing the current search",
        m_session_properties.player_count,
        session_properties->player_count);
    search_clear_outstanding_and_move_on();
    set_search_properties(session_properties);
    set_search_stage(_matchmaking_search_stage_best);
    m_current_query_index = NONE;
    m_flags.set(_matchmaking_seeker_search_failed_bit, false);
    if (m_flags.test(_matchmaking_seeker_expect_local_machine_in_search_results_bit))
    {
        m_local_machine_expected_time = network_time_get();
    }
}

void c_matchmaking_seeker::set_local_machine_expected_in_search_results(bool expected)
{
    if (expected != m_flags.test(_matchmaking_seeker_expect_local_machine_in_search_results_bit))
    {
        m_flags.set(_matchmaking_seeker_expect_local_machine_in_search_results_bit, expected);
        generate_event(_event_message, "networking:logic:matchmaking_seeker: local machine expected in search results - %s", expected ? "YES" : "NO");
        if (expected)
        {
            m_local_machine_expected_time = network_time_get();
        }
    }
}

void c_matchmaking_seeker::dump_active_sessions_to_log(void) const
{
    if (m_flags.test(_matchmaking_seeker_online_search_results_being_tracked_bit))
    {
        long tracked_session_count = network_session_tracker_get_session_count();
        generate_event(
            _event_message,
            "networking:logic:matchmaking_seeker: tracked sessions follow [qos-desired %d probe-completed %d full-completed %d unsuitable %d]",
            m_session_searches[m_current_query_index].status.qos_desired_count,
            m_session_searches[m_current_query_index].status.probe_only_qos_completed_count,
            m_session_searches[m_current_query_index].status.full_qos_completed_count,
            m_session_searches[m_current_query_index].status.unsuitable_session_count);
        for (long tracked_session_index = 0; tracked_session_index < tracked_session_count; tracked_session_index++)
        {
            s_network_session_tracker_session_status session_status;
            network_session_tracker_get_session_status(tracked_session_index, &session_status);
            if (session_status.status == _tracked_session_completed_full_qos || session_status.status == _tracked_session_completed_probe_only_qos)
            {
                network_session_tracker_log_session(tracked_session_index);
            }
        }
        generate_event(_event_message, "networking:logic:matchmaking_seeker: active sessions end");
    }
}

/* ---------- private code */

void c_matchmaking_seeker::initialize(void)
{
    m_flags.clear();
    m_local_machine_expected_time = 0;
    m_current_query_index = NONE;
    m_total_session_search_failures = 0;
    m_total_sessions_found = 0;
    m_total_session_searches = 0;
    m_total_sessions_contacted_count = 0;
    m_current_sessions_contacted_count = 0;
    memset(&m_session_searches, 0, sizeof(m_session_searches));
    set_search_stage(_matchmaking_search_stage_best);
    m_search_start_time = 0;
    m_current_search_completed_time = 0;
    memset(&m_session_properties, 0, sizeof(m_session_properties));
    m_game_mode = _online_context_value_default;
    m_game_type = _online_context_value_default;
}

void c_matchmaking_seeker::set_search_properties(s_matchmaking_session_properties const * session_properties)
{
    assert_tag_debug_untracked_jul_11_2011(532, session_properties->flags.test(_network_session_matchmaking_composition_valid_bit));
    m_session_properties = *session_properties;
    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    assert_tag_debug_untracked_jul_11_2011(541, hopper_configuration!=NULL);
    assert_tag_debug_untracked_jul_11_2011(542, session_properties->hopper_identifier == hopper_configuration->get_hopper_identifier());
    m_game_mode = online_constant_get_game_mode_by_xlast_index(hopper_configuration->get_xlast_index());
    m_game_type = online_constant_get_game_type(hopper_configuration->is_ranked());
}

void c_matchmaking_seeker::update_session_search(void)
{
    if (!m_flags.test(_matchmaking_seeker_online_search_in_progress_bit) && !m_flags.test(_matchmaking_seeker_online_search_results_being_tracked_bit))
    {
        e_online_session_search_status search_status = online_session_search_get_status();
        if (search_status == _online_session_search_status_searching)
        {
            if (!m_flags.test(_matchmaking_seeker_online_search_blocked_bit))
            {
                generate_event(_event_warning, "networking:logic:matchmaking_seeker: online session search has a currently running task, we must wait");
                m_flags.set(_matchmaking_seeker_online_search_blocked_bit, true);
            }
        }
        else
        {
            if (m_flags.test(_matchmaking_seeker_online_search_blocked_bit))
            {
                generate_event(_event_warning, "networking:logic:matchmaking_seeker: online session search running task completed, we can initiate our search");
                m_flags.set(_matchmaking_seeker_online_search_blocked_bit, false);
            }
            update_online_session_search_initiate();
        }
    }
    if (m_flags.test(_matchmaking_seeker_online_search_in_progress_bit))
    {
        update_online_session_search();
    }
    if (m_flags.test(_matchmaking_seeker_online_search_results_being_tracked_bit))
    {
        update_tracked_sessions();
        update_tracked_session_statistics();
    }
}

void c_matchmaking_seeker::update_online_session_search(void)
{
    e_online_session_search_status search_status = online_session_search_get_status();
    bool session_search_succeeded = false;
    bool session_search_complete = true;
    bool session_search_failed = false;

    switch (search_status)
    {
    case _online_session_search_status_none:
        generate_event(_event_error, "networking:logic:matchmaking_seeker: found session search in unexpected state");
        session_search_failed = true;
        break;
    case _online_session_search_status_searching:
        session_search_complete = false;
        break;
    case _online_session_search_status_succeeded:
        session_search_succeeded = true;
        break;
    case _online_session_search_status_failed:
        generate_event(_event_warning, "networking:logic:matchmaking_seeker: session search failed");
        session_search_failed = true;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(628, "unreachable");
        break;
    }

    if (session_search_succeeded)
    {
        s_online_session_search_results search_results = { 0, s_static_array<s_online_session_search_result, 50>() };
        if (!online_session_search_get_results(&search_results))
        {
            generate_event(_event_warning, "networking:logic:matchmaking_seeker: failed to get results from session search");
            session_search_failed = true;
        }
        else
        {
            m_flags.set(_matchmaking_seeker_online_search_results_being_tracked_bit, true);
            m_session_searches[m_current_query_index].status.session_count = search_results.result_count;
            m_session_searches[m_current_query_index].status.completed_timestamp = network_time_get();
            m_current_search_completed_time = network_time_get();
            m_total_sessions_found += search_results.result_count;
            generate_event(
                _event_message,
                "networking:logic:matchmaking_seeker: %d search completed in %d ms, %d sessions returned [total now %d]",
                m_current_query_index,
                network_time_difference_msec(m_session_searches[m_current_query_index].status.start_timestamp, m_session_searches[m_current_query_index].status.completed_timestamp),
                m_session_searches[m_current_query_index].status.session_count,
                m_total_sessions_found);

            {
                s_transport_secure_address const * local_secure_address = transport_secure_address_get_safe();
                long found_local_machine_count = 0;

                for (long result_index = 0; result_index < search_results.result_count; result_index++)
                {
                    s_online_session_search_result const * result_session = &search_results.results[result_index];
                    char session_name[16];
                    csstrnzcpy(session_name, "UNKNOWN", NUMBEROF(session_name));
                    wchar_string_to_ascii_string(result_session->session_name, session_name, NUMBEROF(session_name), NULL);
                    if (transport_secure_address_compare(local_secure_address, &result_session->description.host_address))
                    {
                        bool unexpected_local_machine = false;
                        if (m_flags.test(_matchmaking_seeker_expect_local_machine_in_search_results_bit))
                        {
                            if (found_local_machine_count == 0)
                            {
                                generate_event(_event_message, "networking:logic:matchmaking_seeker: found local machine [%s] in search results, ignoring", session_name);
                            }
                            else
                            {
                                generate_event(
                                    _event_error,
                                    "networking:logic:matchmaking_seeker: found local machine [%s] in search results [slots %d/%d/%d/%d] too many times [already %d], ignoring",
                                    session_name,
                                    result_session->open_private_slots,
                                    result_session->open_public_slots,
                                    result_session->filled_private_slots,
                                    result_session->filled_public_slots,
                                    found_local_machine_count);
                                unexpected_local_machine = true;
                            }
                        }
                        else
                        {
                            generate_event(
                                _event_error,
                                "networking:logic:matchmaking_seeker: found local machine [%s] in search results (not expected [slots %d/%d/%d/%d]), ignoring",
                                session_name,
                                result_session->open_private_slots,
                                result_session->open_public_slots,
                                result_session->filled_private_slots,
                                result_session->filled_public_slots);
                            unexpected_local_machine = true;
                        }

                        if (unexpected_local_machine)
                        {
                            c_network_session * group_session = NULL;
                            if (network_life_cycle_in_group_session(&group_session) && group_session->established_or_electing())
                            {
                                s_transport_session_description group_description;
                                if (!managed_session_get_security_information(group_session->managed_session_index(), true, &group_description, NULL))
                                {
                                    generate_event(_event_warning, "networking:logic:matchmaking_seeker: failed to get security info from group");
                                }
                                else
                                {
                                    bool advertisement_is_old = false;
                                    if (memcmp(&result_session->description, &group_description, sizeof(group_description)) != 0)
                                    {
                                        advertisement_is_old = true;
                                    }
                                    generate_event(_event_error, "networking:logic:matchmaking_seeker: our local machine advertisement is %s", advertisement_is_old ? "OLD" : "CURRENT");
                                }
                            }
                        }
                        found_local_machine_count++;
                    }
                    else
                    {
                        float session_score = -1.0f;
                        if (result_index <= 10)
                        {
                            for (long property_index = 0; property_index < result_session->property_count; property_index++)
                            {
                                if (result_session->properties[property_index].id == _online_property_id_session_score)
                                {
                                    session_score = result_session->properties[property_index].value.data_as_float;
                                    generate_event(_event_message, "networking:logic:matchmaking_seeker: #%d '%s' [session score %f]", result_index, session_name, session_score);
                                    break;
                                }
                            }
                        }
                        if (!network_session_tracker_track_session(session_name, session_score, &result_session->description))
                        {
                            generate_event(_event_warning, "networking:logic:matchmaking_seeker: failed to add session %s to tracker", session_name);
                        }
                    }
                }

                {
                    long tracked_session_count = network_session_tracker_get_session_count();
                    m_query_results_progress_map.set_all(NONE);
                    c_flags<long, unsigned long, 25> used_indices;
                    for (long tracked_session_index = 0; tracked_session_index < tracked_session_count; tracked_session_index++)
                    {
                        s_network_session_tracker_session_status session_status;
                        network_session_tracker_get_session_status(tracked_session_index, &session_status);
                        assert_tag_debug_untracked_jul_11_2011(801, VALID_INDEX(session_status.insertion_index, m_query_results_progress_map.get_count()));
                        assert_tag_debug_untracked_jul_11_2011(802, m_query_results_progress_map[session_status.insertion_index] == NONE);
                        long available_count = used_indices.k_maximum_count - used_indices.count_set();
                        long available_index = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 806, 0, static_cast<short>(available_count));
                        long skipped_count = 0;
                        for (long progress_index = 0; progress_index < used_indices.k_maximum_count; progress_index++)
                        {
                            if (!used_indices.test(progress_index))
                            {
                                if (skipped_count == available_index)
                                {
                                    used_indices.set(progress_index, true);
                                    m_query_results_progress_map[session_status.insertion_index] = progress_index;
                                    break;
                                }
                                else
                                {
                                    skipped_count++;
                                }
                            }
                        }
                        assert_tag_debug_untracked_jul_11_2011(826, m_query_results_progress_map[session_status.insertion_index] != NONE);
                    }
                }

                {
                    bool nat_compatible = m_session_properties.nat_type <= online_get_maximum_compatible_nat_type(m_session_properties.most_restrictive_nat_type);
                    bool advertised_long_enough = network_time_since(m_local_machine_expected_time) > 10000;
                    bool every_party_can_join = true;
                    vassert_tag_debug_untracked_jul_11_2011(
                        843,
                        m_session_properties.party_player_counts_can_join.get_count() == m_session_properties.party_sizes.get_count(),
                        "m_session_properties.party_player_counts_can_join.get_count() == m_session_properties.party_player_counts.get_count()");
                    for (long party_index = 0; party_index < m_session_properties.party_player_counts_can_join.get_count(); party_index++)
                    {
                        if (m_session_properties.party_player_counts_can_join[party_index] < m_session_properties.party_sizes[party_index])
                        {
                            every_party_can_join = false;
                            break;
                        }
                    }
                    if (m_flags.test(_matchmaking_seeker_expect_local_machine_in_search_results_bit) &&
                        found_local_machine_count == 0 &&
                        nat_compatible &&
                        every_party_can_join &&
                        advertised_long_enough)
                    {
                        generate_event(_event_error, "networking:logic:matchmaking_seeker: should have found local machine in search results and we did not! this most likely means we are not being advertised!");
                    }
                }

                {
                    long tracked_session_count = network_session_tracker_get_session_count();
                    if (tracked_session_count > 0)
                    {
                        long unsuitable_session_count = 0;
                        for (long tracked_session_index = 0; tracked_session_index < tracked_session_count; tracked_session_index++)
                        {
                            s_network_session_tracker_session_status session_status;
                            network_session_tracker_get_session_status(tracked_session_index, &session_status);
                            if (session_status.status == _tracked_session_unsuitable)
                            {
                                unsuitable_session_count++;
                            }
                        }
                        if (unsuitable_session_count == tracked_session_count)
                        {
                            generate_event(_event_message, "networking:logic:matchmaking_seeker: all sessions we added to track are already unsuitable [count %d], wiping the list", unsuitable_session_count);
                            network_session_tracker_clear_unsuitable_session_cache();
                        }
                    }
                }
            }
        }
    }

    if (session_search_failed)
    {
        mark_current_session_search_query_failed();
    }

    if (session_search_complete)
    {
        cleanup_online_session_search();
    }
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

void c_matchmaking_seeker::update_tracked_sessions(void)
{
    long tracked_session_count = network_session_tracker_get_session_count();
    assert_tag_debug_untracked_jul_11_2011(931, m_flags.test(_matchmaking_seeker_online_search_results_being_tracked_bit));
    for (long tracked_session_index = 0; tracked_session_index < tracked_session_count; tracked_session_index++)
    {
        s_network_session_tracker_session_status session_status;
        network_session_tracker_get_session_status(tracked_session_index, &session_status);
        if (session_status.status == _tracked_session_completed_full_qos)
        {
            s_suitable_matchmaking_session session;
            if (!network_session_tracker_get_session_data(tracked_session_index, &session.tracked_session_data))
            {
                halt_tag_debug_untracked_jul_11_2011(945, "failed to get session data?");
            }
            else if (!session_joinable_for_current_search_latency(&session))
            {
                network_session_tracker_mark_session_unsuitable(&session.tracked_session_data.description, _session_unsuitable_latency);
            }
        }
    }
}

void c_matchmaking_seeker::update_tracked_session_statistics(void)
{
    long tracked_session_count = network_session_tracker_get_session_count();
    s_matchmaking_session_search_status * search_status = &m_session_searches[m_current_query_index].status;
    assert_tag_debug_untracked_jul_11_2011(965, m_flags.test(_matchmaking_seeker_online_search_results_being_tracked_bit));
    m_current_sessions_contacted_count = 0;
    search_status->tracked_session_count = tracked_session_count;
    search_status->qos_desired_count = 0;
    search_status->probe_only_qos_completed_count = 0;
    search_status->full_qos_completed_count = 0;
    search_status->unsuitable_reasons_count.set_all(0);
    search_status->unsuitable_session_count = 0;
    for (long tracked_session_index = 0; tracked_session_index < tracked_session_count; tracked_session_index++)
    {
        if (network_session_tracker_session_contacted(tracked_session_index))
        {
            m_current_sessions_contacted_count++;
        }
        s_network_session_tracker_session_status session_status;
        network_session_tracker_get_session_status(tracked_session_index, &session_status);
        switch (session_status.status)
        {
        case _tracked_session_qos_needed:
            search_status->qos_desired_count++;
            break;
        case _tracked_session_completed_probe_only_qos:
            search_status->probe_only_qos_completed_count++;
            break;
        case _tracked_session_completed_full_qos:
            search_status->full_qos_completed_count++;
            break;
        case _tracked_session_unsuitable:
            search_status->unsuitable_session_count++;
            search_status->unsuitable_reasons_count[session_status.unsuitable_reason]++;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1002, "unreachable");
            break;
        }
    }
    if (search_status->unsuitable_session_count == tracked_session_count)
    {
        m_flags.set(_matchmaking_seeker_online_search_results_being_tracked_bit, false);
    }
}

void c_matchmaking_seeker::dump_session_query(char const * description, long search_index, long search_count, s_matchmaking_session_search_query const * query)
{
    assert_tag_debug_untracked_jul_11_2011(1023, VALID_INDEX( query->stage, NUMBEROF(k_search_stage_descriptions)));
    assert_tag_debug_untracked_jul_11_2011(1024, query->search_preference.valid());
    generate_event(
        _event_message,
        "networking:logic:matchmaking_seeker: '%s' search index %d (total %d) type '%s' round %d preference '%s':",
        description,
        search_index,
        search_count,
        k_search_stage_descriptions[query->stage],
        query->stage_round,
        query->search_preference.to_string().get_string());
    generate_event(_event_message, "networking:logic:matchmaking_seeker: [hopper-id 0x%08X]", query->hopper_identifier);
    generate_event(_event_message, "networking:logic:matchmaking_seeker: [min-skill %d][max-skill %d]", query->min_skill_level, query->max_skill_level);
    generate_event(
        _event_message,
        "networking:logic:matchmaking_seeker: [party-sizes '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d' '%d']",
        query->party_sizes[0],
        query->party_sizes[1],
        query->party_sizes[2],
        query->party_sizes[3],
        query->party_sizes[4],
        query->party_sizes[5],
        query->party_sizes[6],
        query->party_sizes[7],
        query->party_sizes[8],
        query->party_sizes[9],
        query->party_sizes[10],
        query->party_sizes[11],
        query->party_sizes[12],
        query->party_sizes[13],
        query->party_sizes[14],
        query->party_sizes[15]);
    generate_event(
        _event_message,
        "networking:logic:matchmaking_seeker: [big-party '%s'][team-matching '%s'][nat-type %d]",
        query->query_flags.test(_matchmaking_session_search_query_big_party_bit) ? "yes" : "no",
        query->query_flags.test(_matchmaking_session_search_query_team_matching_bit) ? "yes" : "no",
        query->nat_type);

    if (query->query_flags.test(_matchmaking_session_search_query_average_skill_excluded_bit))
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [average-skill EXCLUDED]");
    }
    else
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [min-average-skill %d][max-average-skill %d]", query->min_average_skill_level, query->max_average_skill_level);
    }

    if (query->query_flags.test(_matchmaking_session_search_query_average_mu_excluded_bit))
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [average-mu EXCLUDED]");
    }
    else
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [min-average-mu %f][max-average-mu %f]", query->average_mu_min, query->average_mu_max);
    }

    if (query->query_flags.test(_matchmaking_session_search_query_locality_excluded_bit))
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [locality EXCLUDED]");
    }
    else
    {
        generate_event(
            _event_message,
            "networking:logic:matchmaking_seeker: [min-locality %f/%f/%f][max-locality %f/%f/%f]",
            query->min_locality.locality_x,
            query->min_locality.locality_y,
            query->min_locality.locality_z,
            query->max_locality.locality_x,
            query->max_locality.locality_y,
            query->max_locality.locality_z);
    }

    if (query->query_flags.test(_matchmaking_session_search_query_language_excluded_bit))
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [language EXCLUDED]");
    }
    else
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [language %d]", query->language);
    }

    if (query->query_flags.test(_matchmaking_session_search_query_connection_threshold_excluded_bit))
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [connection-threshold EXCLUDED]");
    }
    else
    {
        generate_event(_event_message, "networking:logic:matchmaking_seeker: [connection-threshold %d]", query->connection_threshold_ms);
    }

    {
        char const * weighted_property_names[k_hopper_query_weight_count] =
        {
            "average_party_mu",
            "min_party_skill",
            "max_party_skill",
            "average_party_skill",
            "social_motivation",
            "social_tone",
            "social_chattiness",
            "social_teamwork",
            "locality_x",
            "locality_y",
            "locality_z",
            "language",
            "average_grade",
            "dlc_1",
            "dlc_2",
            "dlc_3",
            "has_guests",
        };

        for (long property_index = 0; property_index < NUMBEROF(weighted_property_names); property_index++)
        {
            s_matchmaking_session_weighted_property const * weighted_property = &query->weighted_properties.properties[property_index];
            if (weighted_property->valid)
            {
                generate_event(_event_message, "networking:logic:matchmaking_seeker: [weighted-%s %f weight->%f]", weighted_property_names[property_index], weighted_property->value, weighted_property->weight);
            }
        }
    }
}

void c_matchmaking_seeker::update_online_session_search_initiate(void)
{
    bool initiate_search = false;
    bool repeat_current_search = false;
    assert_tag_debug_untracked_jul_11_2011(1171, !m_flags.test(_matchmaking_seeker_online_search_in_progress_bit));
    if (m_current_query_index == NONE)
    {
        initiate_search = true;
    }
    else if (m_flags.test(_matchmaking_seeker_online_search_failed_bit))
    {
        if (network_time_since(m_session_searches[m_current_query_index].status.last_failure_time) > get_network_configuration().sub_050C_group.sub_052C.m_u32_0530)
        {
            initiate_search = true;
            repeat_current_search = true;
        }
    }
    else if (network_time_since(m_current_search_completed_time) > get_network_configuration().sub_050C_group.sub_052C.m_u32_052C)
    {
        initiate_search = true;
    }

    if (initiate_search && !repeat_current_search)
    {
        update_session_search_stage_for_query(&initiate_search, &repeat_current_search);
    }

    if (initiate_search)
    {
        m_total_session_searches++;
        m_flags.set(_matchmaking_seeker_online_search_failed_bit, false);
        network_session_tracker_clear();
        m_total_sessions_contacted_count += m_current_sessions_contacted_count;
        m_current_sessions_contacted_count = 0;
        if (repeat_current_search)
        {
            m_session_searches[m_current_query_index].status.retry_count++;
        }
        else
        {
            build_new_session_search_query();
            if (network_globals.m_matchmaking_hopper_id_adjustment != 0)
            {
                m_session_searches[m_current_query_index].query.hopper_identifier |= (version_get_build_number() << 16) | network_globals.m_matchmaking_hopper_id_adjustment;
            }
        }
        dump_session_query("local", m_current_query_index, m_total_session_searches, &m_session_searches[m_current_query_index].query);
        network_session_tracker_clear_unsuitable_session_cache_below_latency(current_search_get_latency_threshold());
        if (!online_session_search_initiate(&m_session_searches[m_current_query_index].online_query))
        {
            mark_current_session_search_query_failed();
            generate_event(_event_warning, "networking:logic:matchmaking_seeker: failed to initiate query [%d]", m_current_query_index);
        }
        else
        {
            m_session_searches[m_current_query_index].status.start_timestamp = network_time_get();
            m_session_searches[m_current_query_index].status.stage = m_session_searches[m_current_query_index].query.stage;
            m_flags.set(_matchmaking_seeker_online_search_in_progress_bit, true);
        }
    }
}

void c_matchmaking_seeker::cleanup_online_session_search(void)
{
    assert_tag_debug_untracked_jul_11_2011(1269, m_flags.test(_matchmaking_seeker_online_search_in_progress_bit));
    m_flags.set(_matchmaking_seeker_online_search_in_progress_bit, false);
}

void c_matchmaking_seeker::mark_current_session_search_query_failed(void)
{
    assert_tag_debug_untracked_jul_11_2011(1279, m_flags.test(_matchmaking_seeker_online_search_in_progress_bit));
    m_total_session_search_failures++;
    m_session_searches[m_current_query_index].status.failure_count++;
    m_session_searches[m_current_query_index].status.last_failure_time = network_time_get();
    generate_event(
        _event_warning,
        "networking:logic:matchmaking_seeker: %d session search failed in %d ms [total failure count %d]",
        m_current_query_index,
        network_time_difference_msec(m_session_searches[m_current_query_index].status.start_timestamp, m_session_searches[m_current_query_index].status.last_failure_time),
        m_total_session_search_failures);
    m_flags.set(_matchmaking_seeker_online_search_failed_bit, true);
}

void c_matchmaking_seeker::build_new_session_search_query(void)
{
    assert_tag_debug_untracked_jul_11_2011(1302, !m_flags.test(_matchmaking_seeker_no_more_queries_available_for_current_stage_bit));
    assert_tag_debug_untracked_jul_11_2011(1305, m_current_query_index == NONE || m_current_query_index >= 0);
    m_current_query_index++;
    assert_tag_debug_untracked_jul_11_2011(1307, m_current_search_stage_query_index == NONE || m_current_search_stage_query_index >= 0);
    m_current_search_stage_query_index++;

    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    s_matchmaking_session_search * current_search = &m_session_searches[m_current_query_index];
    bool no_more_queries_available = false;
    t_session_search_query_builder_flags builder_flags;
    builder_flags.set(_session_search_query_builder_synchronous_networking_bit, hopper_configuration->get_games_use_syncronous_networking());
    s_matchmaking_search_party_preferences party_preferences;
    memset(&party_preferences, 0, sizeof(party_preferences));
    party_preferences.search_stage = m_search_stage;
    party_preferences.search_stage_query_index = m_current_search_stage_query_index;
    network_build_session_search_query(builder_flags, &party_preferences, m_game_mode, m_game_type, &m_session_properties, &current_search->query, &current_search->online_query, &no_more_queries_available);
    m_flags.set(_matchmaking_seeker_no_more_queries_available_for_current_stage_bit, no_more_queries_available);
}

void c_matchmaking_seeker::update_session_search_stage_for_query(bool * initiate_search_out, bool * repeat_current_search_out)
{
    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    switch (m_search_stage)
    {
    case _matchmaking_search_stage_best:
        if (network_time_since(m_search_stage_start_time) > hopper_configuration->unknown130 * 1000)
        {
            set_search_stage(_matchmaking_search_stage_acceptible);
        }
        break;
    }

    bool initiate_search = true;
    bool repeat_current_search = false;
    switch (m_search_stage)
    {
    case _matchmaking_search_stage_best:
        if (m_flags.test(_matchmaking_seeker_no_more_queries_available_for_current_stage_bit))
        {
            repeat_current_search = true;
        }
        break;
    case _matchmaking_search_stage_acceptible:
        if (m_flags.test(_matchmaking_seeker_no_more_queries_available_for_current_stage_bit))
        {
            if (network_time_since(m_session_searches[m_current_query_index].status.start_timestamp) < get_network_configuration().sub_050C_group.sub_052C.m_u32_0534)
            {
                initiate_search = false;
            }
            else
            {
                repeat_current_search = true;
            }
        }
        break;
    }
    *initiate_search_out = initiate_search;
    *repeat_current_search_out = repeat_current_search;
}

void c_matchmaking_seeker::set_search_stage(e_matchmaking_search_stage search_stage)
{
    generate_event(_event_message, "networking:networking:logic:matchmaking_seeker: setting search stage to '%s'", k_search_stage_descriptions[search_stage]);
    m_search_stage = search_stage;
    m_current_search_stage_query_index = NONE;
    m_flags.set(_matchmaking_seeker_no_more_queries_available_for_current_stage_bit, false);
    m_search_stage_start_time = network_time_get();
}

bool c_matchmaking_seeker::session_joinable_for_current_search_latency(s_suitable_matchmaking_session const * session)
{
    bool session_joinable = true;
    long latency_threshold = current_search_get_latency_threshold();
    if (latency_threshold != NONE && session->tracked_session_data.qos_result.ping_msec_median > latency_threshold)
    {
        session_joinable = false;
    }
    return session_joinable;
}

long c_matchmaking_seeker::current_search_get_latency_threshold(void)
{
    long latency_threshold = NONE;
    s_matchmaking_session_search_query const * search_query = &m_session_searches[m_current_query_index].query;
    if (!search_query->query_flags.test(_matchmaking_session_search_query_connection_threshold_excluded_bit))
    {
        latency_threshold = m_session_searches[m_current_query_index].query.connection_threshold_ms;
    }
    return latency_threshold;
}
