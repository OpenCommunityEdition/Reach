#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_matchmaking_assemble_team.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_assemble_team.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "baselib\system_time_xenon.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

enum
{
    k_force_disband_gather_time_seconds = 15
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_matchmaking_assemble_team::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_required_session_parameter_mask = k_base_squad_matchmaking_session_parameter_mask;
    t_network_session_parameter_mask posse_required_session_parameter_mask = k_base_posse_matchmaking_session_parameter_mask;
    t_network_session_parameter_mask group_required_session_parameter_mask = k_base_group_matchmaking_session_parameter_mask;
    c_life_cycle_state_handler_flags state_handler_flags;

    state_handler_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_group_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_matchmaking_assemble_team,
        &state_handler_flags,
        squad_required_session_parameter_mask,
        posse_required_session_parameter_mask,
        group_required_session_parameter_mask);
}

void c_life_cycle_state_handler_matchmaking_assemble_team::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_matchmaking_assemble_team::get_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();
    c_network_session const * posse_session = manager->get_posse_session();
    c_network_session_parameters const * posse_session_parameters = posse_session->get_session_parameters();
    c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();

    assert_tag_debug_untracked_jul_11_2011(65, progress_out);

    if (posse_session_parameters->m_parameters.matchmaking_search_preference.get_allowed() &&
        posse_session_parameters->m_parameters.matchmaking_progress_search_criteria.get_allowed() &&
        group_session_parameters->m_parameters.matchmaking_progress.get_allowed() &&
        group_session_parameters->m_parameters.matchmaking_hopper_list.get_allowed() &&
        group_session_parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        s_replicated_life_cycle_matchmaking_progress const * progress = group_session_parameters->m_parameters.matchmaking_progress.get();
        if (progress->progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            t_matchmaking_preference_flags const * search_preference = posse_session_parameters->m_parameters.matchmaking_search_preference.get();
            s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria = posse_session_parameters->m_parameters.matchmaking_progress_search_criteria.get();

            progress_out->progress_type = _life_cycle_matchmaking_progress_assembling_match;
            progress_out->assembling.assembling_match = progress->assembling_match;
            progress_out->assembling.search_criteria = *search_criteria;
            progress_out->assembling.search_preference = *search_preference;

            c_network_session_membership const * group_session_membership = group_session->get_session_membership();
            c_network_session_membership const * posse_session_membership = posse_session->get_session_membership();
            s_network_session_matchmaking_hopper_list const * hopper_list = group_session_parameters->m_parameters.matchmaking_hopper_list.get();
            s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();

            for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
            {
                if (hopper_list->entries[hopper_index].identifier == hopper->identifier)
                {
                    utf8_string_to_wchar_string(hopper_list->entries[hopper_index].name, progress_out->common.hopper_name, NUMBEROF(progress_out->common.hopper_name), NULL);
                    break;
                }
            }

            progress_out->common.hopper_is_ranked = false;
            progress_out->common.hopper_is_team = hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit);
            progress_out->common.current_squad_player_count = posse_session_membership->get_player_count();
            progress_out->common.current_group_player_count = group_session_membership->get_established_player_count();
        }
    }
}

bool c_life_cycle_state_handler_matchmaking_assemble_team::get_search_party_properties(s_matchmaking_search_party_properties * search_party_properties_out)
{
    bool success = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();

    success = c_life_cycle_helpers::get_search_party_properties(group_session, &m_search, search_party_properties_out);
    return success;
}

bool c_life_cycle_state_handler_matchmaking_assemble_team::get_gather_party_properties(s_matchmaking_gather_party_properties * gather_party_properties_out)
{
    bool success = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * group_session = manager->get_group_session();

    success = c_life_cycle_helpers::get_gather_party_properties(group_session, &m_search, &m_gather, gather_party_properties_out);
    return success;
}

bool c_life_cycle_state_handler_matchmaking_assemble_team::is_gathering(void) const
{
    bool gathering = c_life_cycle_helpers::is_gathering(&m_gather);
    return gathering;
}

void c_life_cycle_state_handler_matchmaking_assemble_team::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();

    {
        c_network_session * posse_session = manager->get_posse_session();
        if (posse_session->is_host())
        {
            if (m_search.searching() && m_search.is_waiting_for_join_to_complete())
            {
                // the search component is still joining a session, leave the posse alone until the join completes
            }
            else if (!continue_updating_posse())
            {
                generate_event(_event_warning, "networking:logic:life_cycle:assemble_team: we can no longer contine to update posse, returning ");
                c_life_cycle_helpers::return_session_to_matchmaking_recycle(posse_session, _life_cycle_disbanding_reason_cant_update_posse);
            }
            else
            {
                update_posse();
            }
        }
    }

    {
        c_network_session * group_session = manager->get_group_session();
        if (group_session->is_host())
        {
            if (m_search.searching() && m_search.is_waiting_for_join_to_complete())
            {
                // the search component is still joining a session, leave the group alone until the join completes
            }
            else if (!continue_updating_group())
            {
                generate_event(_event_warning, "networking:logic:life_cycle:assemble_team: we can no longer contine to assemble, disbanding");
                c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_cant_update_group);
            }
            else
            {
                update_group();
            }
        }
        else
        {
            set_status_string("waiting");
            m_gather.stop_gather(group_session);
            m_search.stop_search();
        }

        network_session_interface_set_matchmaking_team_nonce(group_session->get_session_membership()->get_party_nonce());
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_assemble_team::update_for_state_transition(long state_token)
{
    c_life_cycle_state_manager * manager = get_manager();
    e_life_cycle_state_transition_type transition_type = _life_cycle_state_transition_unhandled;
    c_network_session * life_cycle_session = manager->get_group_session();
    e_life_cycle_state session_state = c_life_cycle_helpers::session_get_life_cycle_state(life_cycle_session);

    switch (session_state)
    {
    case _life_cycle_state_matchmaking_assemble_team:
        switch (c_life_cycle_helpers::session_get_life_cycle_mode(life_cycle_session))
        {
        case _life_cycle_mode_active:
            transition_type = _life_cycle_state_transition_unchanged;
            break;
        case _life_cycle_mode_disbanding:
            {
                c_network_session * posse_session = manager->get_posse_session();
                if (posse_session->is_host())
                {
                    c_life_cycle_helpers::return_session_to_matchmaking_recycle(posse_session, c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(life_cycle_session));
                }
                transition_type = _life_cycle_state_transition_unchanged;
            }
            break;
        }
        break;
    case _life_cycle_state_matchmaking_find_and_assemble_team:
    case _life_cycle_state_matchmaking_assemble_match:
    case _life_cycle_state_matchmaking_arbitration:
        manager->request_state_change(session_state, c_life_cycle_helpers::session_get_life_cycle_state_token(life_cycle_session), 0, NULL);
        transition_type = _life_cycle_state_transition_change_requested;
        break;
    }

    if (transition_type == _life_cycle_state_transition_unchanged)
    {
        transition_type = c_life_cycle_helpers::update_sleeping_posse_for_state_transition(get_manager());
    }

    if (transition_type == _life_cycle_state_transition_unchanged)
    {
        transition_type = c_life_cycle_helpers::update_sleeping_squad_for_state_transition(get_manager());
    }

    return transition_type;
}

void c_life_cycle_state_handler_matchmaking_assemble_team::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    assert_tag_debug_untracked_jul_11_2011(299, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(300, entry_data == NULL);

    c_life_cycle_state_handler::enter(from, 0, NULL);

    m_flags.clear();
    m_qos_listener_data.initialize();
    m_established_player_count_time = network_time_get();
    m_established_player_count = group_session->get_session_membership()->get_established_player_count();

    if (group_session->is_host())
    {
        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
        group_session_parameters->clear_parameter(_network_session_parameter_36);
        m_gather.start_gather(build_gather_start_flags());
    }

    m_search.stop_search();
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void c_life_cycle_state_handler_matchmaking_assemble_team::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session * group_session = manager->get_group_session();

    c_life_cycle_state_handler::exit(to);
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);

    if (posse_session->is_host() && to->get_state() != _life_cycle_state_matchmaking_assemble_match)
    {
        c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
        matchmaking_quality->set_aborted(c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(manager->get_group_session()));
        matchmaking_quality->submit_to_webstats();
    }

    m_gather.stop_gather(group_session);
    m_search.stop_search();
}

void c_life_cycle_state_handler_matchmaking_assemble_team::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_assemble_team: became host without required session parameters");

    if (session_type == _life_cycle_session_type_squad)
    {
        c_life_cycle_helpers::session_host_abort_matchmaking(get_manager()->get_squad_session());
    }
    else if (session_type == _life_cycle_session_type_posse)
    {
        c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_missing_session_parameters);
    }
    else if (session_type == _life_cycle_session_type_group)
    {
        c_life_cycle_helpers::disband_session(get_manager()->get_group_session(), _life_cycle_disbanding_reason_missing_session_parameters);
    }
}

/* ---------- private code */

void c_life_cycle_state_handler_matchmaking_assemble_team::update_progress(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    c_life_cycle_helpers::update_gather_progress(group_session, get_enter_time(), group_session, &m_qos_listener_data);
}

void c_life_cycle_state_handler_matchmaking_assemble_team::update_group(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    assert_tag_debug_untracked_jul_11_2011(405, group_session->is_host());

    update_progress();
    update_role();

    if (ready_to_start())
    {
        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();

        generate_event(_event_message, "networking:logic:life_cycle:matchmaking_assemble_team: ready to start, moving to assemble match");
        network_join_leave_group_session_and_swap_if_necessary(_join_destination_target);
        assert_tag_debug_untracked_jul_11_2011(422, network_join_is_leaving_or_will_leave_group());
        group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_assemble_match);
    }
    else
    {
        update_searching();
        update_gathering();
    }
}

void c_life_cycle_state_handler_matchmaking_assemble_team::update_posse(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session * group_session = manager->get_group_session();

    c_life_cycle_helpers::update_matchmaking_search_criteria(posse_session, _life_cycle_session_type_posse, group_session, _life_cycle_session_type_group, true);
}

void c_life_cycle_state_handler_matchmaking_assemble_team::update_role(void)
{
    c_life_cycle_helpers::update_role_for_assemble(
        get_manager()->get_group_session(),
        &m_established_player_count,
        &m_established_player_count_time,
        &m_search,
        &m_gather,
        get_manager()->get_matchmaking_quality(),
        build_gather_start_flags());

    c_static_string<32> status_string;
    if (m_search.searching())
    {
        status_string.append_print("searching");
    }

    if (m_gather.gathering())
    {
        if (m_search.searching())
        {
            status_string.append_print("+");
        }
        status_string.append_print("gathering");
    }

    set_status_string(status_string.get_string());
}

void c_life_cycle_state_handler_matchmaking_assemble_team::update_searching(void)
{
    t_life_cycle_component_search_update_flags update_flags;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    update_flags.set(_life_cycle_component_search_update_expect_local_machine_in_search_results_bit, m_gather.gathering());
    m_search.update(update_flags, group_session, _life_cycle_session_type_group);
}

void c_life_cycle_state_handler_matchmaking_assemble_team::update_gathering(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    m_gather.update(group_session);
}

bool c_life_cycle_state_handler_matchmaking_assemble_team::continue_updating_posse(void)
{
    bool continue_updating = true;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    if (continue_updating && !c_life_cycle_helpers::session_state_valid_for_current_hopper(posse_session))
    {
        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_assemble_team: can't continue updating posse, invalid session state");
        continue_updating = false;
    }

    if (continue_updating)
    {
        c_network_session_membership const * posse_membership = posse_session->get_session_membership();
        if (posse_membership->all_peers_established() &&
            !c_life_cycle_helpers::session_composition_valid_for_current_hopper(posse_session, _life_cycle_session_type_posse))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_assemble_team: can't continue updating posse, invalid matchmaking composition");
            continue_updating = false;
        }
    }

    return continue_updating;
}

bool c_life_cycle_state_handler_matchmaking_assemble_team::continue_updating_group(void)
{
    bool continue_updating = true;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    if (continue_updating)
    {
        c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
        continue_updating = hopper_configuration != NULL;
        if (!continue_updating)
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_assemble_team: can't continue assembling, hopper configuration has become invalid");
        }
    }

    if (continue_updating)
    {
        c_network_session_membership const * group_membership = group_session->get_session_membership();
        if (group_membership->all_peers_established() && !c_life_cycle_helpers::session_has_full_team_for_team_matchmaking(group_session))
        {
            s_network_session_matchmaking_composition composition;
            c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> build_flags = network_life_cycle_get_matchmaking_composition_build_flags();
            e_network_session_matchmaking_composition_build_result result = network_session_build_matchmaking_composition(build_flags, group_session, _life_cycle_session_type_group, &composition);

            if (result == _network_session_matchmaking_composition_build_result_success && composition.parties[_life_cycle_session_type_posse].party_count <= 1)
            {
                continue_updating = false;
            }

            if (!continue_updating)
            {
                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_assemble_team: can't continue assembling, we have one or less posses in the group");
            }
        }
    }

    if (continue_updating)
    {
        c_network_session_membership const * group_membership = group_session->get_session_membership();
        if (group_membership->all_peers_established() &&
            !c_life_cycle_helpers::session_composition_valid_for_current_hopper(group_session, _life_cycle_session_type_group))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_assemble_team: can't continue assembling, invalid matchmaking composition");
            continue_updating = false;
        }
    }

    if (continue_updating && m_gather.gathering())
    {
        c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
        long seconds_in_state = network_time_since(get_enter_time()) / 1000;
        if (seconds_in_state > hopper_configuration->get_gather_give_up_seconds())
        {
            c_network_session_membership const * group_membership = group_session->get_session_membership();
            m_flags.set(_matchmaking_assemble_team_gather_give_up_time_reached_bit, true);

            if (!group_membership->all_peers_established())
            {
                generate_event(_event_message, "networking:logic:life_cycle:matchmaking_assemble_team: can't continue assembling, hit give up timer and we are not full established, bailing");
                continue_updating = false;
            }
            else
            {
                generate_event(_event_message, "networking:logic:life_cycle:matchmaking_assemble_team: can't continue assembling, hit give up timer, (we have no peers to evict), bailing");
                continue_updating = false;
            }
        }
    }

    if (continue_updating)
    {
        c_network_session const * target_session = manager->get_target_session();
        if (!c_life_cycle_helpers::target_session_state_valid_for_search_component(target_session, &m_search))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_assemble_team: can't continue updating group, target and search component are mismatched!");
            continue_updating = false;
        }
    }

    if (continue_updating && network_globals.m_matchmaking_force_disband && m_gather.gathering())
    {
        long seconds_in_state = network_time_since(get_enter_time()) / 1000;
        if (seconds_in_state >= k_force_disband_gather_time_seconds)
        {
            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_assemble_team: force disbanding due to debug command");
            continue_updating = false;
        }
    }

    return continue_updating;
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

bool c_life_cycle_state_handler_matchmaking_assemble_team::ready_to_start(void)
{
    bool is_ready = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_membership = group_session->get_session_membership();

    if (!network_join_is_any_join_in_progress_or_join_queue_active() &&
        !network_join_is_leaving_or_will_leave_group() &&
        group_membership->all_peers_established())
    {
        s_network_session_matchmaking_composition composition;
        c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> build_flags = network_life_cycle_get_matchmaking_composition_build_flags();
        e_network_session_matchmaking_composition_build_result result = network_session_build_matchmaking_composition(build_flags, group_session, _life_cycle_session_type_group, &composition);
        assert_tag_debug_untracked_jul_11_2011(682, result == _network_session_matchmaking_composition_build_result_success);

        if (!is_ready && c_life_cycle_helpers::session_has_full_team_for_team_matchmaking(group_session))
        {
            is_ready = true;
        }

        if (network_globals.m_matchmaking_allow_early_start)
        {
            is_ready = true;
        }

        if (is_ready)
        {
            for (long peer_index = group_membership->get_first_peer(); peer_index != NONE; peer_index = group_membership->get_next_peer(peer_index))
            {
                s_network_session_peer const * peer = group_membership->get_peer(peer_index);
                if (peer->join_nonce != group_membership->get_party_nonce())
                {
                    is_ready = false;
                    break;
                }
            }
        }
    }

    return is_ready;
}

t_life_cycle_component_gather_start_flags c_life_cycle_state_handler_matchmaking_assemble_team::build_gather_start_flags(void)
{
    t_life_cycle_component_gather_start_flags start_flags;

    start_flags.set(_life_cycle_component_gather_start_process_joins_immediately_bit, true);
    start_flags.set(_life_cycle_component_gather_start_team_matchmaking_bit, true);
    return start_flags;
}

c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> c_life_cycle_state_handler_matchmaking_assemble_team::get_matchmaking_composition_build_flags(void)
{
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> build_flags;

    build_flags.clear();
    build_flags.set(_network_session_matchmaking_composition_build_team_matchmaking_bit, true);
    return build_flags;
}
