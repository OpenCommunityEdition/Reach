#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_matchmaking_select_host.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_select_host.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_handler_start_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_matchmaking_select_host::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_required_session_parameter_mask = 0;
    t_network_session_parameter_mask posse_required_session_parameter_mask = 0;
    t_network_session_parameter_mask group_required_session_parameter_mask = k_base_group_matchmaking_session_parameter_mask |
        t_network_session_parameter_mask::make_flag(_network_session_parameter_8) |
        t_network_session_parameter_mask::make_flag(_network_session_parameter_7);
    c_life_cycle_state_handler_flags state_handler_flags;

    state_handler_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_group_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_matchmaking_select_host,
        &state_handler_flags,
        squad_required_session_parameter_mask,
        posse_required_session_parameter_mask,
        group_required_session_parameter_mask);
}

void c_life_cycle_state_handler_matchmaking_select_host::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_matchmaking_select_host::get_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    c_life_cycle_helpers::get_matchmaking_progress_for_setting_up_match(get_manager()->get_posse_session(), get_manager()->get_group_session(), progress_out);
}

void c_life_cycle_state_handler_matchmaking_select_host::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();

    if (group_session->is_host())
    {
        c_life_cycle_helpers::close_advertised_session(group_session, true);
        update_progress();

        if (multiplayer_game_hoppers_get_current_hopper_configuration() == NULL)
        {
            generate_event(_event_error, "networking:logic:life_cycle:matchmaking_select_host: became host without valid hopper!");
            c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_select_host_no_potential_hosts);
        }
        else if (!group_session->has_potential_hosts_for_matchmaking(
                !multiplayer_game_hoppers_get_current_hopper_configuration()->get_games_use_syncronous_networking(),
                multiplayer_game_hoppers_get_current_hopper_configuration()->require_hosts_on_multiple_teams()) &&
            !c_life_cycle_helpers::all_players_in_group_are_in_single_posse(group_session))
        {
            generate_event(_event_error, "networking:logic:life_cycle:matchmaking_select_host: failed potential host check, disbanding");
            c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_select_host_no_potential_hosts);
        }
        else
        {
            if (!m_flags.test(_matchmaking_select_host_done_picking_bit))
            {
                bool should_check_host = true;
                bool done_picking_host = true;

                if (network_globals.m_matchmaking_skip_host_migration)
                {
                    should_check_host = false;
                }

                if (should_check_host)
                {
                    bool attempted_delegation = *group_session_parameters->m_parameters.matchmaking_host_selected.get();
                    done_picking_host = c_life_cycle_state_handler_start_game::check_host(group_session, true, &attempted_delegation);
                    group_session_parameters->m_parameters.matchmaking_host_selected.set(&attempted_delegation);
                }

                if (done_picking_host)
                {
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_select_host: done picking host, and he is us!");
                    group_session->host_assume_leadership();
                    m_flags.set(_matchmaking_select_host_done_picking_bit, true);
                }
            }

            if (m_flags.test(_matchmaking_select_host_done_picking_bit))
            {
                network_bandwidth_notify_local_machine_selected_as_matchmaking_game_host();

                if (group_session_membership->all_peers_established())
                {
                    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_host_selection_complete_bit, true);

                    if (group_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_host_selection_complete_bit))
                    {
                        c_network_session_parameters * session_parameters = group_session->get_session_parameters();
                        session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_prepare_map);
                    }
                }
            }
        }
    }
    else if (group_session_membership->peer_property_flag_test(_peer_property_flag_test_host, _network_session_peer_properties_status_match_host_selection_complete_bit))
    {
        network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_host_selection_complete_bit, true);
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_select_host::update_for_state_transition(long state_token)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;

    switch (c_life_cycle_helpers::session_get_life_cycle_state(group_session))
    {
    case _life_cycle_state_matchmaking_select_host:
        switch (c_life_cycle_helpers::session_get_life_cycle_mode(group_session))
        {
        case _life_cycle_mode_active:
            result = _life_cycle_state_transition_unchanged;
            break;
        case _life_cycle_mode_disbanding:
            {
                c_network_session * posse_session = manager->get_posse_session();
                if (posse_session->is_host())
                {
                    c_life_cycle_helpers::return_session_to_matchmaking_recycle(posse_session, c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(group_session));
                }
                result = _life_cycle_state_transition_unchanged;
            }
            break;
        }
        break;
    case _life_cycle_state_matchmaking_prepare_map:
        manager->request_state_change(_life_cycle_state_matchmaking_prepare_map, c_life_cycle_helpers::session_get_life_cycle_state_token(group_session), 0, NULL);
        result = _life_cycle_state_transition_change_requested;
        break;
    }

    if (result == _life_cycle_state_transition_unchanged)
    {
        result = c_life_cycle_helpers::update_sleeping_posse_for_state_transition(get_manager());
    }

    if (result == _life_cycle_state_transition_unchanged)
    {
        result = c_life_cycle_helpers::update_sleeping_squad_for_state_transition(get_manager());
    }

    return result;
}

void c_life_cycle_state_handler_matchmaking_select_host::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(241, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(242, entry_data == NULL);

    c_life_cycle_state_handler::enter(from, 0, NULL);

    m_select_host_start_time = network_time_get();
    m_flags.clear();
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void c_life_cycle_state_handler_matchmaking_select_host::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    c_life_cycle_state_handler::exit(to);

    if (posse_session->is_host())
    {
        c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
        if (to->get_state() != _life_cycle_state_matchmaking_prepare_map)
        {
            matchmaking_quality->set_aborted(c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(manager->get_group_session()));
            matchmaking_quality->submit_to_webstats();
        }
    }
}

void c_life_cycle_state_handler_matchmaking_select_host::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_select_host: became host without required session parameters, restarting matchmaking");

    if (session_type == _life_cycle_session_type_group)
    {
        c_life_cycle_helpers::disband_session(get_manager()->get_group_session(), _life_cycle_disbanding_reason_missing_session_parameters);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(293, "unexpected session type in handle_missing_required_session_parameter");
    }
}

/* ---------- private code */

void c_life_cycle_state_handler_matchmaking_select_host::update_progress(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_replicated_life_cycle_matchmaking_progress replicated_progress;

    assert_tag_debug_untracked_jul_11_2011(309, group_session->is_host());

    memset(&replicated_progress, 0, sizeof(replicated_progress));
    replicated_progress.progress_type = _life_cycle_matchmaking_progress_setting_up_match;
    group_session_parameters->m_parameters.matchmaking_progress.set(&replicated_progress);
}
