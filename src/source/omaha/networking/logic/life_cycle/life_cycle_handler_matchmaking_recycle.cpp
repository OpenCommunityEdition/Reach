#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_matchmaking_recycle.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_recycle.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\main\main_game.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\logic_matchmaking_desirability.h"
#include "omaha\networking\logic\logic_matchmaking_query_builder.h"
#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_session_search_xenon.h"
#include "omaha\networking\session\network_managed_session.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_qos.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"

#include <limits.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_matchmaking_recycle::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_required_session_parameter_mask = k_base_squad_matchmaking_session_parameter_mask;
    t_network_session_parameter_mask posse_required_session_parameter_mask = k_base_posse_matchmaking_session_parameter_mask;
    t_network_session_parameter_mask group_required_session_parameter_mask(0ULL);
    c_flags<e_life_cycle_state_handler_flags, unsigned char, k_life_cycle_state_handler_flags_count> state_handler_flags;
    state_handler_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_allows_group_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_matchmaking_recycle,
        &state_handler_flags,
        squad_required_session_parameter_mask,
        posse_required_session_parameter_mask,
        group_required_session_parameter_mask);
    m_bad_nat_toast_time = static_cast<unsigned long>(NONE);
}

void c_life_cycle_state_handler_matchmaking_recycle::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_matchmaking_recycle::get_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * posse_session = manager->get_posse_session();
    c_network_session_parameters const * posse_session_parameters = posse_session->get_session_parameters();
    assert_tag_debug_untracked_jul_11_2011(74, progress_out);
    if (posse_session_parameters->m_parameters.matchmaking_search_preference.get_allowed() &&
        posse_session_parameters->m_parameters.matchmaking_progress_search_criteria.get_allowed() &&
        posse_session_parameters->m_parameters.matchmaking_hopper_list.get_allowed() &&
        posse_session_parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        t_matchmaking_preference_flags const * search_preference = posse_session_parameters->m_parameters.matchmaking_search_preference.get();
        s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria = posse_session_parameters->m_parameters.matchmaking_progress_search_criteria.get();
        progress_out->progress_type = _life_cycle_matchmaking_progress_searching_for_match;
        progress_out->searching.search_preference = *search_preference;
        progress_out->searching.search_criteria = *search_criteria;
        memset(&progress_out->searching.search_stage, 0, 52);
        c_network_session_membership const * posse_membership = posse_session->get_session_membership();
        s_network_session_matchmaking_hopper_list const * hopper_list = posse_session_parameters->m_parameters.matchmaking_hopper_list.get();
        s_network_session_matchmaking_hopper const * hopper = posse_session_parameters->m_parameters.matchmaking_hopper.get();
        for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
        {
            if (hopper_list->entries[hopper_index].identifier == hopper->identifier)
            {
                utf8_string_to_wchar_string(hopper_list->entries[hopper_index].name, progress_out->common.hopper_name, 32, NULL);
                break;
            }
        }
        progress_out->common.hopper_is_ranked = false;
        progress_out->common.hopper_is_team = hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit);
        progress_out->common.current_group_player_count = 0;
        progress_out->common.current_squad_player_count = posse_membership->get_player_count();
    }
}

void c_life_cycle_state_handler_matchmaking_recycle::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session_membership const * posse_membership = posse_session->get_session_membership();
    c_life_cycle_helpers::matchmaking_update_required_files_for_hopper(posse_session);
    if (!m_flags.test(_matchmaking_recycle_left_initial_group_bit))
    {
        bool leave_initial_group = true;
        c_network_session * squad_session = manager->get_squad_session();
        if (squad_session->is_host())
        {
            s_network_active_roster_incoming_join_session_data incoming_join_data;
            if (network_active_roster_incoming_join_in_progress(&incoming_join_data))
            {
                generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle: squad host has pending join!, going back to pre-game");
                c_life_cycle_helpers::session_host_abort_matchmaking(squad_session);
                leave_initial_group = false;
            }
        }
        if (leave_initial_group)
        {
            c_network_session * group_session = manager->get_group_session();
            set_status_string("leaving group");
            if (network_time_since(get_enter_time()) > get_network_configuration().sub_0470_group.sub_0494.m_u32_04AC)
            {
                generate_event(_event_warning, "networking:logic:life-cycle:matchmaking_start: we have been waiting too long for the group leave to finish, forcing a disconnect");
                group_session->force_disconnect();
            }
            if (group_session->disconnected())
            {
                network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_ready_to_recycle_bit, true);
                m_flags.set(_matchmaking_recycle_left_initial_group_bit, true);
            }
            else if (!group_session->leaving_session())
            {
                generate_event(_event_warning, "networking:logic:life-cycle:matchmaking_recycle:we should already be leaving the group by now, and we are not? leaving again!");
                group_session->leave_session_and_disconnect();
            }
        }
    }
    if (posse_membership->peer_property_flag_test(_peer_property_flag_test_host, _network_session_peer_properties_status_match_request_sync_bit))
    {
        network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_acknowledge_sync_bit, true);
    }
    else
    {
        network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_acknowledge_sync_bit, false);
        network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_request_sync_bit, false);
    }
    if (posse_session->is_host() && posse_membership->all_peers_established())
    {
        if (!c_life_cycle_helpers::session_composition_valid_for_current_hopper(posse_session, _life_cycle_session_type_posse))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle:posse session composition invalid");
            c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_composition_invalid);
        }
        else if (posse_membership->peer_property_flag_test(_peer_property_flag_test_host, _network_session_peer_properties_status_match_request_sync_bit))
        {
            if (posse_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_acknowledge_sync_bit))
            {
                generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle: done waiting for posse session sync");
                network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_request_sync_bit, false);
            }
            else
            {
                if (!m_flags.test(_matchmaking_recycle_waiting_for_sync_bit))
                {
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle: started waiting for posse session sync");
                    m_waiting_for_sync_start_time = network_time_get();
                    m_flags.set(_matchmaking_recycle_waiting_for_sync_bit, true);
                }
                if (network_time_since(m_waiting_for_sync_start_time) > get_network_configuration().sub_0470_group.sub_0494.m_u32_04B0)
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: hit giveup timer waiting for sync");
                    c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_recycle_waiting_for_sync);
                }
            }
        }
        else if (posse_membership->peer_property_flag_test_any_peer(_network_session_peer_properties_status_match_idle_controller_bit))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: posse leader has idle controller");
            c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_recycle_idle_controller);
        }
        else
        {
            if (!m_flags.test(_matchmaking_recycle_search_criteria_updated_bit))
            {
                if (!posse_allowed_to_start_matchmaking(false))
                {
                    set_status_string("waiting to for posse to start");
                    if (!m_flags.test(_matchmaking_recycle_waiting_for_posse_start_bit))
                    {
                        m_flags.set(_matchmaking_recycle_waiting_for_posse_start_bit, true);
                        m_waiting_for_posse_start_time = network_time_get();
                    }
                    if (network_time_since(m_waiting_for_posse_start_time) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04A0)
                    {
                        posse_allowed_to_start_matchmaking(true);
                        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: posse can't start matchmaking");
                        c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_recycle_cant_start_matchmaking);
                    }
                }
                else
                {
                    c_life_cycle_helpers::update_matchmaking_search_criteria(posse_session, _life_cycle_session_type_posse, NULL, k_life_cycle_session_type_none, false);
                    m_flags.set(_matchmaking_recycle_search_criteria_updated_bit, true);
                }
            }
            if (!m_flags.test(_matchmaking_recycle_posse_ready_bit))
            {
                update_posse_ready();
            }
            if (m_flags.test(_matchmaking_recycle_search_criteria_updated_bit) && m_flags.test(_matchmaking_recycle_posse_ready_bit))
            {
                update_group_creation();
            }
        }
    }
    else
    {
        set_status_string("waiting");
    }
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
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

e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_recycle::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    if (c_life_cycle_helpers::session_get_life_cycle_state(posse_session) == _life_cycle_state_matchmaking_recycle)
    {
        switch (c_life_cycle_helpers::session_get_life_cycle_mode(posse_session))
        {
        case _life_cycle_mode_active:
            result = _life_cycle_state_transition_unchanged;
            break;
        case _life_cycle_mode_sleeping:
        {
            c_network_session * group_session = get_manager()->get_group_session();
            e_life_cycle_state group_state = c_life_cycle_helpers::session_get_life_cycle_state(group_session);
            switch (group_state)
            {
            case _life_cycle_state_none:
                result = _life_cycle_state_transition_unchanged;
                break;
            case _life_cycle_state_matchmaking_find_and_assemble_team:
            case _life_cycle_state_matchmaking_assemble_team:
            case _life_cycle_state_matchmaking_find_and_assemble_match:
            case _life_cycle_state_matchmaking_assemble_match:
            case _life_cycle_state_matchmaking_arbitration:
                manager->request_state_change(group_state, c_life_cycle_helpers::session_get_life_cycle_state_token(group_session), 0, NULL);
                result = _life_cycle_state_transition_change_requested;
                break;
            default:
                generate_event(_event_error, "networking:logic:life_cycle:matchmaking_recycle: posse is sleeping, but group is in bad state [%d]", group_state);
                break;
            }
            break;
        }
        case _life_cycle_mode_disbanding:
        {
            c_network_session * squad_session = manager->get_squad_session();
            if (squad_session->is_host())
            {
                c_life_cycle_helpers::return_session_to_matchmaking_start(squad_session, c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(posse_session));
            }
            result = _life_cycle_state_transition_unchanged;
            break;
        }
        }
    }
    if (result == _life_cycle_state_transition_unchanged)
    {
        result = c_life_cycle_helpers::update_sleeping_squad_for_state_transition(get_manager());
    }
    if (result == _life_cycle_state_transition_unchanged)
    {
        result = c_life_cycle_helpers::update_for_state_token_changes(manager, state_token, posse_session, _life_cycle_state_matchmaking_recycle, 0, NULL);
    }
    return result;
}

void c_life_cycle_state_handler_matchmaking_recycle::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    assert_tag_debug_untracked_jul_11_2011(401, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(402, entry_data==NULL);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    m_flags.clear();
    m_waiting_for_posse_start_time = 0;
    m_waiting_for_sync_start_time = 0;
    m_group_creation_start_time = 0;
    m_waiting_for_posse_peers_start_time = 0;
    m_group_creation_peer_flags.clear();
    if (posse_session->is_host())
    {
        c_network_session_parameters * session_parameters = posse_session->get_session_parameters();
        if (!session_parameters->m_parameters.matchmaking_search_preference.get_allowed())
        {
            t_matchmaking_preference_flags search_preference;
            search_preference.clear();
            generate_event(_event_message, "networking:logic:life-cycle:matchmaking_recycle:no matchmaking search preference specified, using default");
            session_parameters->m_parameters.matchmaking_search_preference.set(&search_preference);
        }
        session_parameters->clear_parameters_with_mask(
            t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_34) |
            t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_35));
        m_flags.set(_matchmaking_recycle_entered_as_host_bit, true);
    }
    {
        c_network_session * squad_session = manager->get_squad_session();
        long managed_session_index = squad_session->managed_session_index();
        c_flags_no_init<e_managed_session_status_flags, unsigned short, k_managed_session_status_flags_count> status = managed_session_get_status(managed_session_index);
        if (status.test(_managed_session_game_started_bit))
        {
            generate_event(_event_warning, "networking:logic:life-cycle:matchmaking_recycle: squad xsession %d was started but not ended, ending now", managed_session_index);
            managed_session_game_end(managed_session_index);
        }
    }
    {
        c_network_session * group_session = manager->get_group_session();
        group_session->leave_session_and_disconnect();
    }
    {
        c_network_session * target_session = manager->get_target_session();
        target_session->force_disconnect();
    }
    {
        c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
        bool new_search = false;
        if (from->get_state() == _life_cycle_state_matchmaking_start || from->get_state() == _life_cycle_state_post_match)
        {
            new_search = true;
        }
        matchmaking_quality->initialize(new_search);
    }
    {
        bool request_sync = false;
        if (posse_session->is_host() &&
            from->get_state() == _life_cycle_state_matchmaking_recycle &&
            network_session_interface_test_peer_status_flag(_network_session_peer_properties_status_match_request_sync_bit))
        {
            generate_event(_event_message, "networking:logic:life-cycle:matchmaking_recycle: entering recycle as a host with a pending sync");
            request_sync = true;
        }
        network_session_interface_clear_peer_status_flags();
        if (request_sync)
        {
            network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_request_sync_bit, true);
        }
    }
    network_session_interface_clear_matchmaking_team_nonce();
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        network_banhammer_set_controller_repeated_play_coefficient(controller_index, NONE);
    }
    {
        e_online_nat_type nat_type;
        s_transport_qos_result service_qos;
        long bandwidth;
        bool nat_is_open = false;
        if (network_session_interface_get_live_connection_info(&service_qos, &nat_type, &bandwidth))
        {
            nat_is_open = nat_type == _online_nat_type_open;
        }
        if ((m_bad_nat_toast_time == NONE || network_time_since(m_bad_nat_toast_time) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04DC * 1000) && !nat_is_open)
        {
            user_interface_error_manager_get()->post_toast(_string_id_toast_matchmaking_bad_nat);
            m_bad_nat_toast_time = network_time_get();
        }
        if (main_game_loaded_map())
        {
            c_game_tag_defense_push_scope tag_defense_scope(false);
            if (nat_is_open)
            {
                for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
                {
                    challenge_handle_progress_flag(controller_index, _challenge_progress_flag_enter_matchmaking_with_open_nat);
                }
            }
            for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
            {
                e_output_user_index user_index = controller_get(controller_index)->get_output_user_index();
                if (user_index != k_output_user_none)
                {
                    s_player_configuration player_configuration;
                    if (network_session_interface_get_local_user_properties(user_index, NULL, &player_configuration, NULL) &&
                        player_configuration.client.bungienet_user_flags.test(_bungienet_user_registered_bit))
                    {
                        challenge_handle_progress_flag_warn_on_failure(controller_index, _challenge_progress_flag_enter_matchmaking_with_linked_bungie_net_account);
                    }
                }
            }
        }
    }
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
}

void c_life_cycle_state_handler_matchmaking_recycle::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_ready_to_recycle_bit, false);
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_acknowledge_sync_bit, false);
}

void c_life_cycle_state_handler_matchmaking_recycle::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    if (session_type == _life_cycle_session_type_squad)
    {
        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: squad host does not have required session parameters, aborting matchmaking");
        c_life_cycle_helpers::session_host_abort_matchmaking(get_manager()->get_squad_session());
    }
    else if (session_type == _life_cycle_session_type_posse)
    {
        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: posse host does not have required session parameters");
        c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_missing_session_parameters);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(628, "unexpected session type handle_missing_required_session_parameter");
    }
}

/* ---------- private code */

bool c_life_cycle_state_handler_matchmaking_recycle::posse_allowed_to_start_matchmaking(bool log_failure)
{
    bool can_start = true;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * posse_session = manager->get_posse_session();
    c_network_session_parameters const * posse_session_parameters = posse_session->get_session_parameters();
    c_network_session_membership const * posse_membership = posse_session->get_session_membership();
    s_network_session_matchmaking_hopper_list const * hopper_list = posse_session_parameters->m_parameters.matchmaking_hopper_list.get();
    s_network_session_matchmaking_hopper const * hopper = posse_session_parameters->m_parameters.matchmaking_hopper.get();
    if (hopper_list->hopper_load_status != _network_files_load_complete)
    {
        if (log_failure)
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle:hopper list not fully loaded, can't start matchmaking");
        }
        can_start = false;
    }
    else
    {
        c_flags<long, unsigned long, 16> player_mask;
        e_session_game_start_error start_error = multiplayer_game_is_playable(hopper->identifier, true, true, posse_membership, &player_mask);
        if (start_error != _session_game_start_error_none)
        {
            if (log_failure)
            {
                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle:multiplayer game is not playable, can't start matchmaking [error 0x%08X/player mask 0x%08X]", start_error, player_mask);
            }
            can_start = false;
        }
    }
    return can_start;
}

void c_life_cycle_state_handler_matchmaking_recycle::update_posse_ready(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session_membership const * posse_membership = posse_session->get_session_membership();
    assert_tag_debug_untracked_jul_11_2011(687, posse_session->is_host());
    set_status_string("posse ready");
    if (posse_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_ready_to_recycle_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(696, m_flags.test(_matchmaking_recycle_left_initial_group_bit));
        m_flags.set(_matchmaking_recycle_posse_ready_bit, true);
    }
}

void c_life_cycle_state_handler_matchmaking_recycle::update_group_creation(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    bool should_continue = true;
    set_status_string("group creation");
    if (!m_flags.test(_matchmaking_recycle_entered_as_host_bit))
    {
        restart_recycle();
        should_continue = false;
    }
    if (should_continue)
    {
        c_network_session * posse_session = manager->get_posse_session();
        if (!m_flags.test(_matchmaking_recycle_group_creation_started_bit))
        {
            network_join_clear_join_result();
            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle: creating group session");
            create_group_session();
            m_flags.set(_matchmaking_recycle_group_creation_started_bit, true);
            m_group_creation_start_time = network_time_get();
        }
        if (m_flags.test(_matchmaking_recycle_group_creation_started_bit))
        {
            if (!m_flags.test(_matchmaking_recycle_group_created_bit))
            {
                e_life_cycle_join_result join_result = network_join_get_join_result();
                bool failed = false;
                if (join_result == _life_cycle_join_result_in_progress)
                {
                    if (network_time_since(m_group_creation_start_time) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04B0)
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: group session creation is taking to long! aborting");
                        failed = true;
                    }
                }
                else
                {
                    bool join_succeeded = join_result == _life_cycle_join_result_none;
                    if (posse_session->get_session_membership()->get_peer_valid_flags() != m_group_creation_peer_flags)
                    {
                        generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle: group session failed, but it looks like our posse changed, try again!");
                        restart_recycle();
                    }
                    else if (join_succeeded)
                    {
                        generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle: group session created, and posse has joined");
                        m_flags.set(_matchmaking_recycle_group_created_bit, true);
                    }
                    else
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: failed to create group session [result %d], aborting", join_result);
                        failed = true;
                    }
                    network_join_clear_join_result();
                }
                if (failed)
                {
                    c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_recycle_failed_to_create_group);
                }
            }
            if (m_flags.test(_matchmaking_recycle_group_created_bit))
            {
                c_network_session * group_session = manager->get_group_session();
                c_network_session_parameters * posse_session_parameters = posse_session->get_session_parameters();
                if (!group_session->established())
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: group has become unestablished after creation");
                    c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_recycle_group_became_unestablished);
                }
                else
                {
                    c_network_session_membership const * group_membership = group_session->get_session_membership();
                    if (!group_membership->all_peers_established())
                    {
                        set_status_string("waiting for group establishment");
                    }
                    else if (!c_life_cycle_helpers::session_peers_established_in_session(posse_session, group_session))
                    {
                        if (!m_flags.test(_matchmaking_recycle_waiting_for_posse_peers_bit))
                        {
                            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: posse peers failed to join group session");
                            m_waiting_for_posse_peers_start_time = network_time_get();
                            m_flags.set(_matchmaking_recycle_waiting_for_posse_peers_bit, true);
                        }
                        if (network_time_since(m_waiting_for_posse_peers_start_time) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04B4)
                        {
                            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: posse peers failed to join group session");
                            c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_recycle_peers_failed_to_join_group);
                        }
                    }
                    else
                    {
                        finish_group_session_creation();
                        if (!c_life_cycle_helpers::session_composition_valid_for_current_hopper(group_session, _life_cycle_session_type_group))
                        {
                            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_recycle: group session has invalid session composition, aborting");
                            c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_composition_invalid);
                        }
                        else
                        {
                            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle: posse has joined group, posse is going to sleep");
                            assert_tag_debug_untracked_jul_11_2011(863, c_life_cycle_helpers::session_get_life_cycle_state(posse_session) == _life_cycle_state_matchmaking_recycle);
                            posse_session_parameters->m_parameters.life_cycle.set_mode(_life_cycle_mode_sleeping);
                            set_matchmaking_quality_posse_data();
                            {
                                c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
                                if (hopper_configuration->is_team_matching_enabled())
                                {
                                    group_session->get_session_parameters()->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_find_and_assemble_team);
                                }
                                else
                                {
                                    group_session->get_session_parameters()->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_find_and_assemble_match);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void c_life_cycle_state_handler_matchmaking_recycle::create_group_session(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session_parameters * posse_session_parameters = posse_session->get_session_parameters();
    bool success = true;
    if (!posse_session_parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        generate_event(_event_error, "networking:logic:life_cycle:matchmaking_recycle:failed to get hopper from posse for group, aborting");
        success = false;
    }
    if (!posse_session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
    {
        generate_event(_event_error, "networking:logic:life_cycle:matchmaking_recycle:failed to get hopper list from posse for group, aborting");
        success = false;
    }
    if (!success)
    {
        generate_event(_event_error, "networking:logic:life_cycle:matchmaking_recycle:group creation preconditions not met, can't create group");
        c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_recycle_failed_to_create_group_preconditions);
    }
    else
    {
        m_group_creation_peer_flags = posse_session->get_session_membership()->get_peer_valid_flags();
        network_join_local_posse_to_local_group();
    }
}

void c_life_cycle_state_handler_matchmaking_recycle::finish_group_session_creation(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session * group_session = manager->get_group_session();
    c_network_session_parameters * posse_session_parameters = posse_session->get_session_parameters();
    c_network_session_parameters * group_session_parameters = group_session->get_session_parameters();
    c_hopper_configuration const * current_hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    if (current_hopper_configuration->is_team_matching_enabled())
    {
        group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_find_and_assemble_team);
    }
    else
    {
        group_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_find_and_assemble_match);
    }
    group_session_parameters->m_parameters.ui_game_mode.set(_gui_game_mode_matchmaking_lobby);
    {
        s_network_session_matchmaking_hopper hopper = *posse_session_parameters->m_parameters.matchmaking_hopper.get();
        c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
        hopper.jackpot = hopper_configuration->roll_jackpot();
        hopper.jackpot_seconds = hopper_configuration->get_jackpot_minimum_time_seconds();
        if (network_globals.m_matchmaking_jackpot_override > 0)
        {
            hopper.jackpot = network_globals.m_matchmaking_jackpot_override;
        }
        hopper.jackpot = PIN(hopper.jackpot, 0, LONG_MAX);
        group_session_parameters->m_parameters.matchmaking_hopper.set(&hopper);
    }
    {
        s_network_session_matchmaking_hopper_list const * hopper_list = posse_session_parameters->m_parameters.matchmaking_hopper_list.get();
        group_session_parameters->m_parameters.matchmaking_hopper_list.set(hopper_list);
    }
    {
        t_matchmaking_preference_flags const * search_preference = posse_session_parameters->m_parameters.matchmaking_search_preference.get();
        group_session_parameters->m_parameters.matchmaking_search_preference.set(search_preference);
    }
    {
        c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
        e_network_game_simulation_protocol simulation_protocol = hopper_configuration->get_games_use_syncronous_networking() ? _network_game_simulation_protocol_synchronous : _network_game_simulation_protocol_distributed;
        group_session_parameters->m_parameters.simulation_protocol.set(&simulation_protocol);
    }
    {
        c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
        group_session_parameters->m_parameters.session_size.set_max_player_count(hopper_configuration->get_maximum_player_count());
    }
    {
        unsigned __int64 game_instance = 0;
        transport_secure_random(sizeof(game_instance), reinterpret_cast<unsigned char *>(&game_instance));
        group_session_parameters->m_parameters.game_instance.set(&game_instance);
    }
    {
        bool parameter_value = false;
        group_session_parameters->m_parameters.matchmaking_host_selected.set(&parameter_value);
    }
    {
        unsigned long random_seed = generate_random_seed();
        group_session_parameters->m_parameters.random_seed.set(&random_seed);
    }
    {
        bool end_game = false;
        group_session_parameters->m_parameters.end_game.set(&end_game);
    }
    {
        unsigned __int64 arbitration_nonce;
        long managed_session_index = group_session->managed_session_index();
        bool nonce_query_success = managed_session_get_nonce(managed_session_index, &arbitration_nonce);
        assert_tag_debug_untracked_jul_11_2011(1049, nonce_query_success);
        group_session_parameters->m_parameters.matchmaking_arbitration_nonce.set(&arbitration_nonce);
    }
    c_life_cycle_helpers::close_advertised_session(group_session, false);
    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle:created group session");
}

void c_life_cycle_state_handler_matchmaking_recycle::set_matchmaking_quality_posse_data(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session_membership const * posse_membership = posse_session->get_session_membership();
    s_network_session_matchmaking_composition composition;
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> build_flags = network_life_cycle_get_matchmaking_composition_build_flags();
    e_network_session_matchmaking_composition_build_result composition_build_result = network_session_build_matchmaking_composition(build_flags, posse_session, _life_cycle_session_type_posse, &composition);
    s_online_session_search_parameters online_parameters;
    s_static_array<s_machine_locality, 16> posse_localities;
    long locality_count = 0;
    assert_tag_debug_untracked_jul_11_2011(1079, posse_session->is_host());
    assert_tag_debug_untracked_jul_11_2011(1080, composition_build_result == _network_session_matchmaking_composition_build_result_success);
    s_matchmaking_search_party_preferences default_preferences;
    memset(&default_preferences, 0, sizeof(default_preferences));
    network_build_session_search_parameters_from_session_properties_simple(&composition.session_properties, &default_preferences, &online_parameters);
    for (long peer_index = posse_membership->get_first_peer(); peer_index != NONE; peer_index = posse_membership->get_next_peer(peer_index))
    {
        s_network_session_peer const * peer = posse_membership->get_peer(peer_index);
        posse_localities[locality_count] = peer->locality;
        locality_count++;
    }
    {
        c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
        matchmaking_quality->set_posse_data(&composition.session_properties, &online_parameters, locality_count, posse_localities.get_elements());
    }
}

void c_life_cycle_state_handler_matchmaking_recycle::restart_recycle(void)
{
    c_network_session * posse_session = get_manager()->get_posse_session();
    c_network_session_parameters * posse_session_parameters = posse_session->get_session_parameters();
    assert_tag_debug_untracked_jul_11_2011(1125, posse_session->is_host());
    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_recycle: restarting recycle");
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_request_sync_bit, true);
    posse_session_parameters->m_parameters.life_cycle.increment_state_token();
    network_join_clear_join_result();
}
