#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_matchmaking_arbitration.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_arbitration.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_lsp_statistics.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\network_arbitration.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_managed_session.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport_security.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_arbitration_failsafe_stage_descriptions[] =
{
    "none",
    "waiting-for-clients-to-arbitrate",
    "waiting-for-repeated-play",
    "waiting-for-session-start",
    "waiting-for-stats-write",
    "waiting-for-start-match"
};

/* ---------- public code */

void c_life_cycle_state_handler_matchmaking_arbitration::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_parameters(0ULL);
    t_network_session_parameter_mask posse_parameters(0ULL);
    t_network_session_parameter_mask group_parameters = k_base_group_matchmaking_session_parameter_mask;
    c_life_cycle_state_handler_flags parent_flags;

    parent_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_requires_group_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_matchmaking_arbitration,
        &parent_flags,
        squad_parameters,
        posse_parameters,
        group_parameters);
}

void c_life_cycle_state_handler_matchmaking_arbitration::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_matchmaking_arbitration::get_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    c_life_cycle_helpers::get_matchmaking_progress_for_setting_up_match(
        get_manager()->get_posse_session(),
        get_manager()->get_group_session(),
        progress_out);
}

t_network_session_matchmaking_composition_build_flags c_life_cycle_state_handler_matchmaking_arbitration::get_matchmaking_composition_build_flags(void)
{
    t_network_session_matchmaking_composition_build_flags flags;
    flags.clear();
    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    if (hopper_configuration->is_team_matching_enabled())
    {
        flags.set(_network_session_matchmaking_composition_build_player_team_indices_bit, true);
    }
    return flags;
}

void c_life_cycle_state_handler_matchmaking_arbitration::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    bool keep_going = true;

    if (!m_flags.test(_matchmaking_arbitration_checked_arbitration_enabled_bit))
    {
        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
        if (group_session_parameters->m_parameters.matchmaking_hopper.get_allowed())
        {
            m_flags.set(
                _matchmaking_arbitration_arbitration_enabled_bit,
                group_session_parameters->m_parameters.matchmaking_hopper.get()->flags.test(_network_session_matchmaking_hopper_arbitrated_bit));
            generate_event(
                _event_message,
                "networking:logic:life_cycle:arbitration: arbitration %s",
                m_flags.test(_matchmaking_arbitration_arbitration_enabled_bit) ? "ENABLED" : "DISABLED");
            m_flags.set(_matchmaking_arbitration_checked_arbitration_enabled_bit, true);
        }
    }

    if (group_session->is_host())
    {
        e_life_cycle_disbanding_reason disband_reason = _life_cycle_disbanding_reason_none;
        c_life_cycle_helpers::close_advertised_session(group_session, true);
        update_progress();

        if (!m_flags.test(_matchmaking_arbitration_entered_as_host_bit))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:arbitration: looks like original host bailed in the middle of arbitration, disbanding");
            disband_reason = _life_cycle_disbanding_reason_arbitration_initial_host_left;
        }
        else if (!m_flags.test(_matchmaking_arbitration_waiting_for_clients_to_arbitrate_bit) &&
            network_time_since(get_enter_time()) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04C8 * 1000)
        {
            generate_event(_event_warning, "networking:logic:life_cycle:arbitration: exceeded the arbitration establishment and conectivity giveup timer, disbanding");
            disband_reason = _life_cycle_disbanding_reason_arbitration_exceeded_establishment_and_connectivity_time;
        }
        else if (m_flags.test(_matchmaking_arbitration_waiting_for_clients_to_arbitrate_bit) &&
            network_time_since(m_failsafe_start_time) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04CC * 1000)
        {
            generate_event(_event_warning, "networking:logic:life_cycle:arbitration: exceeded the arbitration failsafe timer, disbanding");
            disband_reason = _life_cycle_disbanding_reason_arbitration_hit_failsafe_timer;
        }
        else if (!group_session_membership->all_peers_established())
        {
            set_status_string("waiting for peer establishment");
            generate_event(_event_message, "networking:logic:life_cycle:arbitration: waiting for peer establishment");
            keep_going = false;
        }
        else if (!group_session_membership->all_peers_have_connectivity_information())
        {
            set_status_string("waiting for peer connectivity");
            generate_event(
                _event_message,
                "networking:logic:life_cycle:arbitration: waiting for peer connectivity %s",
                group_session_membership->get_peer_connectivity_information_valid_mask().to_string().get_string());
            keep_going = false;
        }
        else if (!c_life_cycle_helpers::session_composition_valid_for_current_hopper(group_session, _life_cycle_session_type_group))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:arbitration: group session composition has become invalid, disbanding");
            disband_reason = _life_cycle_disbanding_reason_arbitration_group_became_invalid;
        }
        else if (!c_life_cycle_helpers::pick_teams(group_session, _life_cycle_session_type_group, false))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:arbitration: teams have become invalid during arbitration, disbanding");
            disband_reason = _life_cycle_disbanding_reason_arbitration_teams_became_invalid;
        }

        if (disband_reason != _life_cycle_disbanding_reason_none)
        {
            c_life_cycle_helpers::disband_session(group_session, disband_reason);
            keep_going = false;
        }
    }

    if (keep_going)
    {
        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();

        if (!m_flags.test(_matchmaking_arbitration_complete_bit) && !group_session->is_host())
        {
            update_arbitration();
        }

        if (!m_flags.test(_matchmaking_arbitration_complete_as_host_bit) && group_session->is_host())
        {
            if (!m_flags.test(_matchmaking_arbitration_waiting_for_clients_to_arbitrate_bit))
            {
                generate_event(_event_message, "networking:logic:life_cycle:arbitration: started waiting for clients to arbitrate");
                advance_failsafe_stage(_arbitration_failsafe_stage_waiting_for_clients_to_arbitrate);
                m_flags.set(_matchmaking_arbitration_waiting_for_clients_to_arbitrate_bit, true);
            }

            if (group_session_membership->peer_property_flag_test_any_peer(_network_session_peer_properties_status_match_arbitration_failed_bit))
            {
                generate_event(_event_warning, "networking:logic:life_cycle:arbitration: a peer failed arbitration, disbanding");
                c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_arbitration_peer_failed_arbitration);
            }
            else if (group_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers_but_host, _network_session_peer_properties_status_match_arbitration_succeeded_bit))
            {
                update_arbitration();
            }
        }

        if (m_flags.test(_matchmaking_arbitration_complete_as_host_bit) && group_session->is_host())
        {
            if (m_flags.test(_matchmaking_arbitration_failed_bit))
            {
                generate_event(_event_warning, "networking:logic:life_cycle:arbitration: host failed arbitration, disbanding");
                c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_arbitration_host_failed_arbitration);
            }
            else if (!m_flags.test(_matchmaking_arbitration_set_teams_bit))
            {
                if (!session_membership_matches_arbitration_registration_results())
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:arbitration: failed to resolve arbitration results with session membership, disbanding");
                    c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_arbitration_failed_to_resolve_results);
                }
                else if (!c_life_cycle_helpers::pick_teams(group_session, _life_cycle_session_type_group, true))
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:arbitration: failed to pick teams (for reals!), disbanding");
                    c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_arbitration_failed_to_pick_teams);
                }
                else if (!group_session->has_potential_hosts_for_matchmaking(
                    !multiplayer_game_hoppers_get_current_hopper_configuration()->get_games_use_syncronous_networking(),
                    multiplayer_game_hoppers_get_current_hopper_configuration()->require_hosts_on_multiple_teams()) &&
                    !c_life_cycle_helpers::all_players_in_group_are_in_single_posse(group_session))
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:arbitration: failed to find a potential host or hosts");
                    m_flags.set(_matchmaking_arbitration_failed_not_enough_hosts_bit, true);
                    c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_arbitration_no_potential_hosts);
                }
                else
                {
                    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_teams_selected_bit, true);
                    m_flags.set(_matchmaking_arbitration_set_teams_bit, true);
                }
            }
            else if (!m_flags.test(_matchmaking_arbitration_set_initial_participants_bit) &&
                group_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_repeated_play_set_bit))
            {
                bool repeated_play_coefficient_set_for_all_players = true;

                for (long player_index = group_session_membership->get_first_player();
                    player_index != NONE;
                    player_index = group_session_membership->get_next_player(player_index))
                {
                    s_network_session_player const * group_player = group_session_membership->get_player(player_index);
                    if (group_player->player_data.client.repeated_play_coefficient == k_network_matchmaking_repeated_play_coefficient_none)
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:arbitration: waiting for player %d repeated play coefficient, can't proceed", player_index);
                        repeated_play_coefficient_set_for_all_players = false;
                    }
                }

                if (repeated_play_coefficient_set_for_all_players)
                {
                    c_hopper_configuration const * hopper = multiplayer_game_hoppers_get_current_hopper_configuration();
                    c_flags<e_initial_participants_setup_flags, unsigned char, k_initial_participants_setup_flags_count> setup_flags;
                    setup_flags.clear();
                    setup_flags.set(_initial_participants_setup_matchmaking_bit, true);
                    setup_flags.set(_initial_participants_setup_modify_skill_update_weight_with_game_quality_bit, hopper->should_modify_skill_update_weight_with_game_quality());
                    if (!c_life_cycle_helpers::setup_initial_participants(group_session, setup_flags))
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:arbitration: setup_initial_participants failed, disbanding");
                        c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_arbitration_failed_to_set_initial_participants);
                    }
                    else
                    {
                        m_flags.set(_matchmaking_arbitration_set_initial_participants_bit, true);
                    }
                }
            }
        }

        if (!m_flags.test(_matchmaking_arbitration_repeated_play_set_bit) &&
            group_session_membership->peer_property_flag_test(_peer_property_flag_test_host, _network_session_peer_properties_status_match_teams_selected_bit))
        {
            if (!ready_to_update_repeated_play())
            {
                set_status_string("waiting for repeated play");
                if (!m_flags.test(_matchmaking_arbitration_waiting_for_repeated_play_ready_bit))
                {
                    generate_event(_event_warning, "networking:logic:life-cycle:arbitration: waiting for being able to update repeated play");
                    m_flags.set(_matchmaking_arbitration_waiting_for_repeated_play_ready_bit, true);
                }
            }
            else
            {
                update_repeated_play();
            }
        }

        if (group_session_parameters->m_parameters.initial_participants.get_allowed())
        {
            assert_tag_debug_untracked_jul_11_2011(340, m_flags.test(_matchmaking_arbitration_repeated_play_set_bit));
            update_start_match();
        }

        if (m_flags.test(_matchmaking_arbitration_start_match_session_completed_bit))
        {
            update_initial_stats_write();
        }

        if (group_session->is_host() && ready_to_start())
        {
            group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_select_host);
        }
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_arbitration::update_for_state_transition(long state_token)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;

    switch (c_life_cycle_helpers::session_get_life_cycle_state(group_session))
    {
    case _life_cycle_state_matchmaking_arbitration:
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
                    c_life_cycle_helpers::return_session_to_matchmaking_recycle(
                        posse_session,
                        c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(group_session));
                }
                result = _life_cycle_state_transition_unchanged;
            }
            break;
        }
        break;
    case _life_cycle_state_matchmaking_prepare_map:
        generate_event(_event_warning, "networking:logic:life_cycle:arbitration: group session mode is set to choosing game, moving to select host");
    case _life_cycle_state_matchmaking_select_host:
        manager->request_state_change(
            _life_cycle_state_matchmaking_select_host,
            c_life_cycle_helpers::session_get_life_cycle_state_token(group_session),
            0,
            NULL);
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

void c_life_cycle_state_handler_matchmaking_arbitration::enter(c_life_cycle_state_handler * from_handler, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(428, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(429, entry_data==NULL);
    c_life_cycle_state_handler::enter(from_handler, 0, NULL);

    m_flags.clear();
    memset(&m_arbitration_registration_results, 0, sizeof(m_arbitration_registration_results));
    m_failsafe_start_time = network_time_get();
    m_failsafe_stage = _arbitration_failsafe_stage_none;

    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    if (group_session->is_host())
    {
        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
        group_session_parameters->clear_parameter(_network_session_parameter_7);
        m_flags.set(_matchmaking_arbitration_entered_as_host_bit, true);

        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        bool all_peers_established = group_session_membership->all_peers_established();
        bool all_peers_connected = group_session_membership->all_peers_have_connectivity_information();
        generate_event(
            _event_message,
            "networking:logic:life_cycle:arbitration: entering arbitration established-%s connectivity-%s",
            all_peers_established ? "YES" : "NO",
            all_peers_connected ? "YES" : "NO");
    }

    assert_tag_debug_untracked_jul_11_2011(468, !network_session_interface_test_peer_status_flag(_network_session_peer_properties_status_match_arbitration_succeeded_bit));
    assert_tag_debug_untracked_jul_11_2011(469, !network_session_interface_test_peer_status_flag(_network_session_peer_properties_status_match_arbitration_failed_bit));
    assert_tag_debug_untracked_jul_11_2011(470, !network_session_interface_test_peer_status_flag(_network_session_peer_properties_status_match_started_bit));
    assert_tag_debug_untracked_jul_11_2011(471, !network_session_interface_test_peer_status_flag(_network_session_peer_properties_status_match_teams_selected_bit));
    assert_tag_debug_untracked_jul_11_2011(472, !network_session_interface_test_peer_status_flag(_network_session_peer_properties_status_match_repeated_play_set_bit));

    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
}

void c_life_cycle_state_handler_matchmaking_arbitration::exit(c_life_cycle_state_handler * to_handler)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    c_life_cycle_state_handler::exit(to_handler);
    game_lsp_capture_machine_session_info(manager->get_group_session());

    if (posse_session->is_host() && to_handler->get_state() != _life_cycle_state_matchmaking_select_host)
    {
        c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
        matchmaking_quality->set_aborted(c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(manager->get_group_session()));
        matchmaking_quality->submit_to_webstats();
    }
}

void c_life_cycle_state_handler_matchmaking_arbitration::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_arbitration: became host without required session parameters, restarting matchmaking");
    if (session_type == _life_cycle_session_type_group)
    {
        c_life_cycle_helpers::disband_session(get_manager()->get_group_session(), _life_cycle_disbanding_reason_arbitration_missing_session_parameters);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(519, "unexpected session type in handle_missing_required_session_parameter");
    }
}

/* ---------- private code */

void c_life_cycle_state_handler_matchmaking_arbitration::update_progress(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_replicated_life_cycle_matchmaking_progress replicated_progress;

    assert_tag_debug_untracked_jul_11_2011(535, group_session->is_host());

    memset(&replicated_progress, 0, sizeof(replicated_progress));
    replicated_progress.progress_type = _life_cycle_matchmaking_progress_setting_up_match;

    group_session_parameters->m_parameters.matchmaking_progress.set(&replicated_progress);
}

void c_life_cycle_state_handler_matchmaking_arbitration::update_arbitration(void)
{
    if (!m_flags.test(_matchmaking_arbitration_arbitration_enabled_bit))
    {
        mark_arbitration_complete();
        return;
    }

    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    long group_managed_session_index = group_session->managed_session_index();

    assert_tag_debug_untracked_jul_11_2011(561, !m_flags.test(_matchmaking_arbitration_complete_bit));
    set_status_string("arbitrating");

    if (!m_flags.test(_matchmaking_arbitration_initiated_bit))
    {
        e_network_arbitration_status arbitration_status = network_arbitration_get_status();
        if (arbitration_status == _network_arbitration_status_registration_in_progress)
        {
            if (!m_flags.test(_matchmaking_arbitration_blocked_bit))
            {
                generate_event(_event_warning, "networking:logic:life_cycle:arbitration: arbitration blocked, can't initiate");
                m_flags.set(_matchmaking_arbitration_blocked_bit, true);
            }
        }
        else
        {
            c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
            unsigned __int64 nonce = 0;
            nonce = *group_session_parameters->m_parameters.matchmaking_arbitration_nonce.get();

            if (m_flags.test(_matchmaking_arbitration_blocked_bit))
            {
                generate_event(_event_warning, "networking:logic:life_cycle:arbitration: arbitration unblocked, starting...");
                m_flags.set(_matchmaking_arbitration_blocked_bit, false);
            }

            if (!network_arbitration_initiate(group_managed_session_index, nonce))
            {
                generate_event(_event_error, "networking:logic:life_cycle:arbitration: failed to initiate arbitration for managed session 0x%08X", group_managed_session_index);
                mark_arbitration_failed();
            }

            m_flags.set(_matchmaking_arbitration_initiated_bit, true);
        }
    }

    if (m_flags.test(_matchmaking_arbitration_initiated_bit) && !m_flags.test(_matchmaking_arbitration_failed_bit))
    {
        e_network_arbitration_status arbitration_status = network_arbitration_get_status();
        switch (arbitration_status)
        {
        case _network_arbitration_status_registration_in_progress:
            break;

        case _network_arbitration_status_registered:
            if (!network_arbitration_get_results(group_managed_session_index, &m_arbitration_registration_results))
            {
                generate_event(_event_error, "networking:logic:life_cycle:arbitration: failed to get arbitration results for managed session 0x%08X", group_managed_session_index);
                mark_arbitration_failed();
            }
            else
            {
                generate_event(_event_message, "networking:logic:life_cycle:arbitration: arbitration completed successfully");
                mark_arbitration_complete();
            }
            break;

        case _network_arbitration_status_registration_failed:
            generate_event(_event_error, "networking:logic:life_cycle:arbitration: arbitration failed for managed session 0x%08X", group_managed_session_index);
            mark_arbitration_failed();
            break;

        case _network_arbitration_status_none:
            generate_event(_event_error, "networking:logic:life_cycle:arbitration: found arbitration in bad state for managed session 0x%08X", group_managed_session_index);
            mark_arbitration_failed();
            break;

        default:
            break;
        }
    }
}

bool c_life_cycle_state_handler_matchmaking_arbitration::session_membership_matches_arbitration_registration_results(void)
{
    bool membership_match = true;
    if (!m_flags.test(_matchmaking_arbitration_arbitration_enabled_bit))
    {
        // without arbitration there are no registration results to compare against
    }
    else
    {
        c_life_cycle_state_manager * manager = get_manager();
        c_network_session * group_session = manager->get_group_session();
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        c_hopper_configuration const * hopper = multiplayer_game_hoppers_get_current_hopper_configuration();

        assert_tag_debug_untracked_jul_11_2011(657, hopper->is_arbitrated());

        if (!hopper->are_guests_allowed() && group_session_membership->get_player_count() != m_arbitration_registration_results.registrant_count)
        {
            generate_event(
                _event_warning,
                "networking:logic:life_cycle:arbitration: group membership not equal to registrant count [%d != %d]",
                group_session_membership->get_player_count(),
                m_arbitration_registration_results.registrant_count);
            membership_match = false;
        }
        else
        {
            c_big_flags<k_network_maximum_players_per_session> players_not_found_in_registration_flags;

            assert_tag_debug_untracked_jul_11_2011(672, m_flags.test(_matchmaking_arbitration_complete_bit));
            assert_tag_debug_untracked_jul_11_2011(673, !m_flags.test(_matchmaking_arbitration_failed_bit));

            generate_event(_event_message, "networking:logic:life_cycle:arbitration: verifying registrant list against membership, list is as follows:");

            for (long registrant_index = 0; registrant_index < m_arbitration_registration_results.registrant_count; registrant_index++)
            {
                s_arbitration_registrant const * registrant = &m_arbitration_registration_results.registrants[registrant_index];
                generate_event(
                    _event_message,
                    "networking:logic:life_cycle:arbitration: registrant %d machine %I64x xuid %I64x trust %d",
                    registrant_index,
                    registrant->machine_id,
                    registrant->xuid,
                    registrant->trustworthiness);
            }

            for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
            {
                if (group_session_membership->is_player_valid(player_index))
                {
                    s_network_session_player const * player = group_session_membership->get_player(player_index);
                    if (hopper->are_guests_allowed() && online_xuid_is_guest_account(player->player_data.client.player_xuid))
                    {
                        generate_event(
                            _event_message,
                            "networking:logic:life_cycle:arbitration: player %d/'%S' is a guest, so not checking arbitration result",
                            player_index,
                            player->player_data.host.name);
                    }
                    else
                    {
                        s_network_session_peer const * peer = group_session_membership->get_peer(player->peer_index);
                        unsigned __int64 peer_machine_id = 0;
                        bool match_found = false;

                        if (!transport_secure_address_get_secure_machine_id(&peer->secure_address, &peer_machine_id))
                        {
                            generate_event(
                                _event_error,
                                "networking:logic:life_cycle:arbitration: failed to get machine id for player %d / peer ",
                                player_index,
                                player->peer_index);
                        }
                        else
                        {
                            for (long registrant_index = 0; registrant_index < m_arbitration_registration_results.registrant_count; registrant_index++)
                            {
                                s_arbitration_registrant const * registrant = &m_arbitration_registration_results.registrants[registrant_index];
                                if (registrant->machine_id == peer_machine_id && registrant->xuid == player->player_data.client.player_xuid)
                                {
                                    match_found = true;
                                    break;
                                }
                            }
                        }

                        if (!match_found)
                        {
                            players_not_found_in_registration_flags.set(player_index, true);
                        }
                    }
                }
            }

            if (!players_not_found_in_registration_flags.is_clear())
            {
                generate_event(
                    _event_warning,
                    "networking:logic:life_cycle:matchmaking_arbitration: players were not found in arbitration results [0x%08X]",
                    *players_not_found_in_registration_flags.get_bits_direct());
                membership_match = false;
            }
        }
    }

    return membership_match;
}

void c_life_cycle_state_handler_matchmaking_arbitration::mark_arbitration_complete(void)
{
    assert_tag_debug_untracked_jul_11_2011(753, !m_flags.test(_matchmaking_arbitration_complete_bit));
    assert_tag_debug_untracked_jul_11_2011(754, !m_flags.test(_matchmaking_arbitration_complete_as_host_bit));
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_arbitration_succeeded_bit, true);
    m_flags.set(_matchmaking_arbitration_complete_bit, true);

    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    if (group_session->is_host())
    {
        m_flags.set(_matchmaking_arbitration_complete_as_host_bit, true);
    }
}

void c_life_cycle_state_handler_matchmaking_arbitration::mark_arbitration_failed(void)
{
    assert_tag_debug_untracked_jul_11_2011(776, !m_flags.test(_matchmaking_arbitration_failed_bit));
    mark_arbitration_complete();
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_arbitration_failed_bit, true);
    m_flags.set(_matchmaking_arbitration_failed_bit, true);
}

void c_life_cycle_state_handler_matchmaking_arbitration::update_start_match(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    long managed_session_index = group_session->managed_session_index();

    set_status_string("starting the session");

    if (!m_flags.test(_matchmaking_arbitration_start_match_session_initiated_bit))
    {
        generate_event(_event_message, "networking:logic:life_cycle:start_match_session: starting group session 0x%08X", managed_session_index);
        managed_session_game_start(managed_session_index);

        {
            c_network_session * squad_session = manager->get_squad_session();
            long squad_managed_session_index = squad_session->managed_session_index();
            generate_event(_event_message, "networking:logic:life_cycle:start_match_session: starting squad session 0x%08X", squad_managed_session_index);
            managed_session_game_start(squad_managed_session_index);
        }

        m_flags.set(_matchmaking_arbitration_start_match_session_initiated_bit, true);
    }

    if (!m_flags.test(_matchmaking_arbitration_start_match_session_completed_bit) && !m_flags.test(_matchmaking_arbitration_start_match_session_failed_bit))
    {
        c_flags_no_init<e_managed_session_status_flags, unsigned short, k_managed_session_status_flags_count> session_status_flags = managed_session_get_status(managed_session_index);
        if (session_status_flags.test(_managed_session_game_start_in_progress_bit))
        {
            // still starting, check again next update
        }
        else if (session_status_flags.test(_managed_session_game_started_bit))
        {
            start_match_mark_complete();
        }
        else if (session_status_flags.test(_managed_session_game_start_failed_bit))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:start_match_session: failed to start session");
            start_match_mark_failed();
        }
    }

    if (group_session->is_host())
    {
        if (group_session_membership->peer_property_flag_test_any_peer(_network_session_peer_properties_status_match_start_failed_bit))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:arbitration: a peer failed to start the match, disbanding");
            c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_arbitration_peer_failed_to_start_match);
        }
    }
}

void c_life_cycle_state_handler_matchmaking_arbitration::update_initial_stats_write(void)
{
    if (!m_flags.test(_matchmaking_arbitration_arbitration_enabled_bit))
    {
        if (!m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_completed_bit))
        {
            initial_stats_write_mark_complete();
        }
        return;
    }

    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    long managed_session_index = group_session->managed_session_index();

    set_status_string("writing initial stats");

    if (!m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_initiated_bit))
    {
        e_network_leaderboard_write_status write_status = network_leaderboard_get_write_status();
        if (write_status == _network_leaderboard_write_in_progress)
        {
            if (!m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_blocked_bit))
            {
                generate_event(_event_warning, "networking:logic:life_cycle:start_match_session: initial stats write is blocked, we must wait...");
                m_flags.set(_matchmaking_arbitration_start_match_initial_stats_write_blocked_bit, true);
            }
        }
        else
        {
            c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
            game_machine_options const * machine_options = NULL;
            game_player_options const * player_options = NULL;
            s_network_session_matchmaking_hopper const * hopper = NULL;

            assert_tag_debug_untracked_jul_11_2011(891, group_session_parameters->m_parameters.initial_participants.get_allowed());
            assert_tag_debug_untracked_jul_11_2011(892, group_session_parameters->m_parameters.matchmaking_hopper.get_allowed());

            if (m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_blocked_bit))
            {
                generate_event(_event_warning, "networking:logic:life_cycle:start_match_session: initial stats write unblocked, good to go...");
                m_flags.set(_matchmaking_arbitration_start_match_initial_stats_write_blocked_bit, false);
            }

            hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();
            group_session_parameters->m_parameters.initial_participants.get(&machine_options, &player_options);

            generate_event(_event_message, "networking:logic:life_cycle:start_match_session: starting initial stats write for session 0x%08X", managed_session_index);

            network_leaderboard_write_initial_stats(
                managed_session_index,
                hopper->identifier,
                hopper->flags.test(_network_session_matchmaking_hopper_ranked_bit),
                !hopper->flags.test(_network_session_matchmaking_hopper_ffa_scoring_for_leaderboard_writes_bit),
                hopper->draw_probability,
                hopper->beta,
                hopper->tau,
                player_options);

            m_flags.set(_matchmaking_arbitration_start_match_initial_stats_write_initiated_bit, true);
        }
    }

    if (m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_initiated_bit) && !m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_completed_bit))
    {
        e_network_leaderboard_write_status write_status = network_leaderboard_get_write_status();
        if (write_status == _network_leaderboard_write_in_progress)
        {
            // still writing, check again next update
        }
        else if (write_status == _network_leaderboard_write_completed)
        {
            initial_stats_write_mark_complete();
        }
        else if (write_status == _network_leaderboard_write_none)
        {
            generate_event(_event_warning, "networking:logic:life_cycle:start_match_session: failed to write initial stats");
            initial_stats_write_mark_failed();
        }
    }

    if (group_session->is_host())
    {
        if (group_session_membership->peer_property_flag_test_any_peer(_network_session_peer_properties_status_match_initial_stats_write_failed_bit))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:arbitration: a peer failed to write initial stats, disbanding");
            c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_arbitration_failed_to_write_initial_stats);
        }
    }
}

bool c_life_cycle_state_handler_matchmaking_arbitration::ready_to_start(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    bool ready = false;
    bool arbitration_ready = false;
    bool initial_partipants_ready = false;
    bool match_start_ready = false;
    bool initial_stats_written = false;

    assert_tag_debug_untracked_jul_11_2011(965, group_session->is_host());

    if (m_flags.test(_matchmaking_arbitration_complete_as_host_bit) && !m_flags.test(_matchmaking_arbitration_failed_bit))
    {
        advance_failsafe_stage(_arbitration_failsafe_stage_waiting_for_repeated_play);
        arbitration_ready = true;
    }

    if (m_flags.test(_matchmaking_arbitration_set_initial_participants_bit))
    {
        c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
        if (group_session_parameters->parameter_transmitted_to_peers(_network_session_parameter_7))
        {
            advance_failsafe_stage(_arbitration_failsafe_stage_waiting_for_session_start);
            initial_partipants_ready = true;
        }
    }

    if (m_flags.test(_matchmaking_arbitration_start_match_session_completed_bit) && !m_flags.test(_matchmaking_arbitration_start_match_session_failed_bit))
    {
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        if (group_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_started_bit))
        {
            advance_failsafe_stage(_arbitration_failsafe_stage_waiting_for_stats_write);
            match_start_ready = true;
        }
    }

    if (m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_completed_bit) && !m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_failed_bit))
    {
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();
        if (group_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_initial_stats_written_bit))
        {
            advance_failsafe_stage(_arbitration_failsafe_stage_waiting_for_start_match);
            initial_stats_written = true;
        }
    }

    ready = arbitration_ready && initial_partipants_ready && match_start_ready && initial_stats_written;
    return ready;
}

void c_life_cycle_state_handler_matchmaking_arbitration::start_match_mark_complete(void)
{
    assert_tag_debug_untracked_jul_11_2011(1022, !m_flags.test(_matchmaking_arbitration_start_match_session_completed_bit));
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_started_bit, true);
    m_flags.set(_matchmaking_arbitration_start_match_session_completed_bit, true);
}

void c_life_cycle_state_handler_matchmaking_arbitration::start_match_mark_failed(void)
{
    assert_tag_debug_untracked_jul_11_2011(1033, !m_flags.test(_matchmaking_arbitration_start_match_session_failed_bit));
    start_match_mark_complete();
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_start_failed_bit, true);
    m_flags.set(_matchmaking_arbitration_start_match_session_failed_bit, true);
}

void c_life_cycle_state_handler_matchmaking_arbitration::initial_stats_write_mark_complete(void)
{
    assert_tag_debug_untracked_jul_11_2011(1045, !m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_completed_bit));
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_initial_stats_written_bit, true);
    m_flags.set(_matchmaking_arbitration_start_match_initial_stats_write_completed_bit, true);
}

void c_life_cycle_state_handler_matchmaking_arbitration::initial_stats_write_mark_failed(void)
{
    assert_tag_debug_untracked_jul_11_2011(1056, !m_flags.test(_matchmaking_arbitration_start_match_initial_stats_write_failed_bit));
    start_match_mark_complete();
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_initial_stats_write_failed_bit, true);
    m_flags.set(_matchmaking_arbitration_start_match_initial_stats_write_failed_bit, true);
}

bool c_life_cycle_state_handler_matchmaking_arbitration::ready_to_update_repeated_play(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    long local_peer_index = group_session_membership->local_peer_index();
    long local_player_count = 0;
    bool ready = true;

    for (long player_index = group_session_membership->get_first_player();
        player_index != NONE;
        player_index = group_session_membership->get_next_player(player_index))
    {
        s_network_session_player const * group_player = group_session_membership->get_player(player_index);
        if (group_player->peer_index == local_peer_index)
        {
            assert_tag_debug_untracked_jul_11_2011(1082, group_player->controller_index != k_no_controller);
            if (!network_banhammer_controller_is_xuid(group_player->controller_index, group_player->player_data.client.player_xuid))
            {
                ready = false;
                break;
            }
            local_player_count++;
        }
    }

    ready = ready && local_player_count > 0;
    return ready;
}

void c_life_cycle_state_handler_matchmaking_arbitration::update_repeated_play(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    s_network_session_matchmaking_hopper const * hopper = group_session_parameters->m_parameters.matchmaking_hopper.get();
    long local_peer_index = group_session_membership->local_peer_index();
    long local_player_found_count = 0;

    assert_tag_debug_untracked_jul_11_2011(1111, !m_flags.test(_matchmaking_arbitration_repeated_play_set_bit));

    for (long player_index = group_session_membership->get_first_player();
        player_index != NONE;
        player_index = group_session_membership->get_next_player(player_index))
    {
        s_network_session_player const * group_player = group_session_membership->get_player(player_index);
        if (group_player->peer_index == local_peer_index)
        {
            s_static_array<unsigned __int64, k_network_maximum_players_per_session> opponent_xuids;
            e_multiplayer_team local_player_team_index = group_player->player_data.host.team_index;
            long opponent_count = 0;

            assert_tag_debug_untracked_jul_11_2011(1124, group_player->controller_index != k_no_controller);
            assert_tag_debug_untracked_jul_11_2011(1125, network_banhammer_controller_is_xuid(group_player->controller_index, group_player->player_data.client.player_xuid));
            assert_tag_debug_untracked_jul_11_2011(1126, network_banhammer_get_controller_repeated_play_coefficient(group_player->controller_index) == k_network_matchmaking_repeated_play_coefficient_none);

            for (long team_player_index = group_session_membership->get_first_player();
                team_player_index != NONE;
                team_player_index = group_session_membership->get_next_player(team_player_index))
            {
                s_network_session_player const * group_team_player = group_session_membership->get_player(team_player_index);
                if (local_player_team_index != group_team_player->player_data.host.team_index)
                {
                    opponent_xuids[opponent_count] = group_team_player->player_data.client.player_xuid;
                    opponent_count++;
                }
            }

            {
                long skill_adjustment_weight = 0;
                bool allow_experience = false;

                if (opponent_count > 0 && hopper->repeated_opponents_to_consider_for_penalty > 0)
                {
                    network_banhammer_modify_repeated_play_list(
                        group_player->controller_index,
                        hopper->identifier,
                        opponent_xuids.get_elements(),
                        opponent_count);
                    network_banhammer_compute_repeated_play_adjustment_weight(
                        group_player->controller_index,
                        hopper->identifier,
                        hopper->repeated_opponents_to_consider_for_penalty,
                        hopper->repeated_opponents_skill_throttle_start,
                        hopper->repeated_opponents_skill_throttle_stop,
                        opponent_xuids.get_elements(),
                        opponent_count,
                        &skill_adjustment_weight,
                        &allow_experience);
                }
                else
                {
                    if (hopper->repeated_opponents_to_consider_for_penalty > 0)
                    {
                        generate_event(_event_warning, "networking:logic:life-cycle:arbitration: no opponents found, using default update weights");
                    }
                    skill_adjustment_weight = 100;
                    allow_experience = true;
                }

                network_banhammer_set_controller_repeated_play_coefficient(group_player->controller_index, skill_adjustment_weight);
            }

            local_player_found_count++;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(1186, local_player_found_count > 0);
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_repeated_play_set_bit, true);
    m_flags.set(_matchmaking_arbitration_repeated_play_set_bit, true);
}

void c_life_cycle_state_handler_matchmaking_arbitration::advance_failsafe_stage(e_arbitration_failsafe_stage stage)
{
    if (stage > m_failsafe_stage)
    {
        generate_event(
            _event_message,
            "networking:logic:life-cycle:arbitration: failsafe stage advance [%s -> %s] [%d msec]",
            k_arbitration_failsafe_stage_descriptions[m_failsafe_stage],
            k_arbitration_failsafe_stage_descriptions[stage],
            network_time_since(m_failsafe_start_time));
        m_failsafe_stage = stage;
        m_failsafe_start_time = network_time_get();
    }
}
