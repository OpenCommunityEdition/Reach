#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_component_search.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_component_search.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_matchmaking_desirability.h"
#include "omaha\networking\logic\logic_matchmaking_query_builder.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_life_cycle_component_search::c_life_cycle_component_search(void)
{
    clear_state();
}

void c_life_cycle_component_search::start_search(c_matchmaking_quality * matchmaking_quality)
{
    assert_tag_debug_untracked_jul_11_2011(28, matchmaking_quality);
    m_flags.set(_life_cycle_component_search_searching_desired_bit, true);
    m_matchmaking_quality = matchmaking_quality;
}

void c_life_cycle_component_search::stop_search(void)
{
    if (m_flags.test(_life_cycle_component_search_searching_bit))
    {
        generate_event(_event_message, "networking:logic:life-cycle:life_cycle_component_search: stopping search");
        m_seeker.search_end();
    }

    if (m_flags.test(_life_cycle_component_search_joining_remote_session_bit))
    {
        generate_event(_event_message, "networking:logic:life-cycle:life_cycle_component_search: stopping a search while we were in the process of joining");
        network_join_clear_join_result();
    }

    if (m_flags.test(_life_cycle_component_search_waiting_for_leave_to_finish_bit))
    {
        generate_event(_event_message, "networking:logic:life-cycle:life_cycle_component_search: stopping a search while we were in the process of waiting for the leave to finish");
    }

    clear_state();
    m_flags.set(_life_cycle_component_search_searching_bit, false);
    m_flags.set(_life_cycle_component_search_searching_desired_bit, false);
}

void c_life_cycle_component_search::update(
    c_flags<e_life_cycle_component_search_update_flags, unsigned char, k_life_cycle_component_search_update_flags_count> update_flags,
    c_network_session * session,
    e_life_cycle_session_type session_type)
{
    c_network_session_membership const * membership = session->get_session_membership();

    if (session->is_peer_joining_this_session())
    {
        // a peer is still joining, so our composition is about to change: don't search yet
    }
    else if (!membership->all_peers_established())
    {
        // not everyone in the session is established, so the composition can't be built yet
    }
    else if (network_join_number_of_joins_in_queue() > 0)
    {
        // queued joins have to be processed before we look for another session
    }
    else
    {
        if (!m_flags.test(_life_cycle_component_search_searching_bit) && m_flags.test(_life_cycle_component_search_searching_desired_bit))
        {
            t_network_session_matchmaking_composition_build_flags composition_build_flags = network_life_cycle_get_matchmaking_composition_build_flags();
            s_network_session_matchmaking_composition current_composition;
            e_network_session_matchmaking_composition_build_result composition_build_result = network_session_build_matchmaking_composition(composition_build_flags, session, session_type, &current_composition);
            assert_tag_debug_untracked_jul_11_2011(111, composition_build_result == _network_session_matchmaking_composition_build_result_success);

            generate_event(_event_message, "networking:logic:life-cycle:life_cycle_component_search: initiating search");
            m_seeker.search_begin(&current_composition.session_properties, m_matchmaking_quality);
            m_flags.set(_life_cycle_component_search_searching_bit, true);
        }

        if (m_flags.test(_life_cycle_component_search_searching_bit))
        {
            t_network_session_matchmaking_composition_build_flags composition_build_flags = network_life_cycle_get_matchmaking_composition_build_flags();
            s_network_session_matchmaking_composition current_composition;
            e_network_session_matchmaking_composition_build_result composition_build_result = network_session_build_matchmaking_composition(composition_build_flags, session, session_type, &current_composition);
            assert_tag_debug_untracked_jul_11_2011(133, composition_build_result == _network_session_matchmaking_composition_build_result_success);

            if (memcmp(m_seeker.get_current_session_properties(), &current_composition.session_properties, sizeof(s_matchmaking_session_properties)) != 0)
            {
                m_seeker.set_session_properties(&current_composition.session_properties);
            }
            m_seeker.set_local_machine_expected_in_search_results(update_flags.test(_life_cycle_component_search_update_expect_local_machine_in_search_results_bit));
            m_seeker.update();

            {
                long time_since_search_start = network_time_since(m_seeker.get_current_search_start_time());
                bool current_search_round_stale = time_since_search_start >= get_network_configuration().sub_0470_group.sub_04E4.m_u32_04EC;

                if (current_search_round_stale &&
                    !m_flags.test(_life_cycle_component_search_joining_remote_session_bit) &&
                    !m_flags.test(_life_cycle_component_search_waiting_for_leave_to_finish_bit))
                {
                    generate_event(_event_message, "networking:logic:life_cycle:life_cycle_component_search: stale timer hit, clearing and moving to next search round");
                    m_seeker.dump_active_sessions_to_log();
                    m_seeker.search_clear_outstanding_and_move_on();
                }

                {
                    bool has_search_results = m_seeker.current_search_get_tracked_session_count() > 0;
                    bool qoses_outstanding = m_seeker.current_search_has_pending_or_outstanding_qoses();
                    bool enough_sessions_joinable = m_seeker.get_current_sessions_joinable_count() >= get_network_configuration().sub_0470_group.sub_04E4.m_u32_04E4;
                    bool search_time_threshold_reached = time_since_search_start >= get_network_configuration().sub_0470_group.sub_04E4.m_u32_04E8;
                    bool joins_allowed = has_search_results && (!qoses_outstanding || enough_sessions_joinable || search_time_threshold_reached);

                    if (network_globals.m_matchmaking_force_no_joining)
                    {
                        joins_allowed = false;
                    }

                    if (m_flags.test(_life_cycle_component_search_joining_remote_session_bit) ||
                        m_flags.test(_life_cycle_component_search_waiting_for_leave_to_finish_bit))
                    {
                        joins_allowed = false;
                    }

                    if (m_flags.test(_life_cycle_component_search_permitted_to_join_remote_sessions_bit) != joins_allowed)
                    {
                        generate_event(
                            _event_message,
                            "networking:logic:life_cycle:life_cycle_component_search: join policy changing [%s] [results %s qos %s joinable %s time %s]",
                            joins_allowed ? "ALLOWED" : "RESTRICTED",
                            has_search_results ? "YES" : "NO",
                            !qoses_outstanding ? "YES" : "NO",
                            enough_sessions_joinable ? "YES" : "NO",
                            search_time_threshold_reached ? "YES" : "NO");
                    }
                    m_flags.set(_life_cycle_component_search_permitted_to_join_remote_sessions_bit, joins_allowed);
                }
            }

            if (m_seeker.is_session_search_in_desperation() && !m_flags.test(_life_cycle_component_search_in_desperation_bit))
            {
                m_desperation_start_time = network_time_get();
                generate_event(_event_message, "networking:logic:life_cycle:life_cycle_component_search: search has hit desperation, setting timer");
                m_flags.set(_life_cycle_component_search_in_desperation_bit, true);
            }

            if (m_flags.test(_life_cycle_component_search_permitted_to_join_remote_sessions_bit) &&
                m_seeker.get_session_to_join(&m_current_session_join_attempt))
            {
                s_group_session_join_request_payload join_payload;
                memset(&join_payload, 0, sizeof(join_payload));

                if (!network_life_cycle_get_matchmaking_search_party_properties(&join_payload.search_party_properties))
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:life_cycle_component_search: failed to get search party properties, can't join");
                    m_seeker.notify_session_join_failed(&m_current_session_join_attempt, _life_cycle_join_result_generic_error);
                }
                else
                {
                    unsigned __int64 session_id = *reinterpret_cast<unsigned __int64 const *>(&m_current_session_join_attempt.tracked_session_data.description.id);

                    generate_event(
                        _event_message,
                        "networking:logic:life_cycle:life_cycle_component_search: found suitable session %s [initial_session_score %f/desirability %f/ping %d/%I64d] attempting join",
                        m_current_session_join_attempt.tracked_session_data.name,
                        m_current_session_join_attempt.tracked_session_data.initial_session_score,
                        m_current_session_join_attempt.tracked_session_data.desirability,
                        m_current_session_join_attempt.tracked_session_data.qos_result.ping_msec_median,
                        session_id);
                    network_matchmaking_search_party_properties_set_connection_latency(
                        true,
                        m_current_session_join_attempt.tracked_session_data.qos_result.ping_msec_median,
                        &join_payload.search_party_properties);
                    m_seeker.dump_active_sessions_to_log();
                    set_matchmaking_quality_join_data();
                    network_join_group_to_remote_group(
                        &m_current_session_join_attempt.tracked_session_data.description.id,
                        reinterpret_cast<s_transport_secure_key const *>(m_current_session_join_attempt.tracked_session_data.description.key),
                        &m_current_session_join_attempt.tracked_session_data.description.host_address,
                        &join_payload);
                    m_flags.set(_life_cycle_component_search_joining_remote_session_bit, true);
                }
            }
        }
    }

    if (m_flags.test(_life_cycle_component_search_joining_remote_session_bit))
    {
        e_life_cycle_join_result join_result = network_join_get_join_result();
        assert_tag_debug_untracked_jul_11_2011(295, m_flags.test(_life_cycle_component_search_searching_bit));
        assert_tag_debug_untracked_jul_11_2011(298, !m_flags.test(_life_cycle_component_search_waiting_for_leave_to_finish_bit));

        if (join_result == _life_cycle_join_result_in_progress)
        {
            // the join hasn't finished, so there is no result to act on yet
        }
        else
        {
            bool join_succeeded = join_result == _life_cycle_join_result_none;
            if (!join_succeeded)
            {
                generate_event(
                    _event_message,
                    "networking:logic:life_cycle:life_cycle_component_search: join attempt to %s failed [%d]",
                    m_current_session_join_attempt.tracked_session_data.name,
                    join_result);
                m_seeker.notify_session_join_failed(&m_current_session_join_attempt, join_result);
            }
            else
            {
                generate_event(
                    _event_message,
                    "networking:logic:life_cycle:life_cycle_component_search: join to %s succeeded",
                    m_current_session_join_attempt.tracked_session_data.name);
                assert_tag_debug_untracked_jul_11_2011(325, !session->is_peer_joining_this_session());
                session->get_session_membership_for_update()->set_slot_counts(0, 0, false);
                network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
                network_join_leave_group_session_and_swap_if_necessary(_join_destination_group);
                assert_tag_debug_untracked_jul_11_2011(335, network_join_is_leaving_or_will_leave_group());
                m_flags.set(_life_cycle_component_search_waiting_for_leave_to_finish_bit, true);
            }

            m_flags.set(_life_cycle_component_search_joining_remote_session_bit, false);
            network_join_clear_join_result();
        }
    }

    if (m_flags.test(_life_cycle_component_search_waiting_for_leave_to_finish_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(352, m_flags.test(_life_cycle_component_search_searching_bit));
        assert_tag_debug_untracked_jul_11_2011(355, !m_flags.test(_life_cycle_component_search_joining_remote_session_bit));

        if (!network_join_is_leaving_or_will_leave_group())
        {
            generate_event(
                _event_message,
                "networking:logic:life_cycle:life_cycle_component_search: leaving group for join to %s complete",
                m_current_session_join_attempt.tracked_session_data.name);
            m_flags.set(_life_cycle_component_search_waiting_for_leave_to_finish_bit, false);
        }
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

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

bool c_life_cycle_component_search::searching(void) const
{
    return m_flags.test(_life_cycle_component_search_searching_bit);
}

bool c_life_cycle_component_search::searching_or_searching_desired(void) const
{
    return searching() || m_flags.test(_life_cycle_component_search_searching_desired_bit);
}

bool c_life_cycle_component_search::searching_in_desperation(void) const
{
    return m_flags.test(_life_cycle_component_search_in_desperation_bit);
}

unsigned long c_life_cycle_component_search::get_desperation_start_time(void) const
{
    return m_desperation_start_time;
}

unsigned long c_life_cycle_component_search::get_initial_search_start_time(void) const
{
    return m_seeker.get_initial_search_start_time();
}

e_matchmaking_search_stage c_life_cycle_component_search::get_session_search_stage(void) const
{
    return m_seeker.get_session_search_stage();
}

long c_life_cycle_component_search::get_session_search_query_index(void) const
{
    return m_seeker.get_session_search_query_index();
}

c_matchmaking_seeker const * c_life_cycle_component_search::get_seeker(void) const
{
    return &m_seeker;
}

bool c_life_cycle_component_search::is_waiting_for_join_to_complete(void) const
{
    return m_flags.test(_life_cycle_component_search_waiting_for_leave_to_finish_bit);
}

void c_life_cycle_component_search::get_search_query_progress(
    e_matchmaking_search_query_state * query_states_out,
    s_replicated_life_cycle_matchmaking_query_result * query_results_out,
    long maximum_query_count) const
{
    long joining_query_index = NONE;

    if (m_flags.test(_life_cycle_component_search_joining_remote_session_bit) ||
        m_flags.test(_life_cycle_component_search_waiting_for_leave_to_finish_bit))
    {
        joining_query_index = m_current_session_join_attempt.tracked_session_data.search_query_index;
    }

    m_seeker.get_search_query_progress(query_states_out, query_results_out, maximum_query_count, joining_query_index);
}

/* ---------- private code */

void c_life_cycle_component_search::clear_state(void)
{
    m_flags.clear();
    memset(&m_current_session_join_attempt, 0, sizeof(m_current_session_join_attempt));
    m_desperation_start_time = 0;
    m_matchmaking_quality = NULL;
}

void c_life_cycle_component_search::set_matchmaking_quality_join_data(void)
{
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();

    if (life_cycle_state == _life_cycle_state_matchmaking_find_and_assemble_team ||
        life_cycle_state == _life_cycle_state_matchmaking_find_and_assemble_match)
    {
        s_online_session_search_parameters search_parameters;
        s_matchmaking_search_party_preferences search_party_preferences;
        memset(&search_party_preferences, 0, sizeof(search_party_preferences));

        network_build_session_search_parameters_from_session_properties_simple(
            &m_current_session_join_attempt.tracked_session_data.status_data.gather_party_properties.session_properties,
            &m_current_session_join_attempt.tracked_session_data.status_data.gather_party_properties.search_party_preferences,
            &search_parameters);

        m_matchmaking_quality->set_joined_group_data(
            &m_current_session_join_attempt.tracked_session_data.status_data.gather_party_properties.session_properties,
            &search_parameters,
            m_current_session_join_attempt.tracked_session_data.qos_result.ping_msec_median,
            m_current_session_join_attempt.tracked_session_data.initial_session_score,
            m_current_session_join_attempt.tracked_session_data.desirability,
            m_seeker.current_search_get_tracked_session_count(),
            m_seeker.get_current_sessions_joinable_count());
    }
}
