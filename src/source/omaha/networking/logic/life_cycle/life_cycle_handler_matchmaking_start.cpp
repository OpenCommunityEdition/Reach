#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_matchmaking_start.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_start.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_managed_session.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\sound\game_sound.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_matchmaking_start::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_required_session_parameter_mask = k_base_squad_matchmaking_session_parameter_mask;
    t_network_session_parameter_mask posse_required_session_parameter_mask(0ULL);
    t_network_session_parameter_mask group_required_session_parameter_mask(0ULL);
    c_flags<e_life_cycle_state_handler_flags, unsigned char, k_life_cycle_state_handler_flags_count> state_handler_flags;
    state_handler_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_allows_posse_session_bit, true);
    state_handler_flags.set(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_matchmaking_start,
        &state_handler_flags,
        squad_required_session_parameter_mask,
        posse_required_session_parameter_mask,
        group_required_session_parameter_mask);
}

void c_life_cycle_state_handler_matchmaking_start::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_matchmaking_start::get_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * squad_session = manager->get_squad_session();
    c_network_session_parameters const * squad_session_parameters = squad_session->get_session_parameters();
    assert_tag_debug_untracked_jul_11_2011(67, progress_out);
    if (squad_session_parameters->m_parameters.matchmaking_search_preference.get_allowed() &&
        squad_session_parameters->m_parameters.matchmaking_progress_search_criteria.get_allowed() &&
        squad_session_parameters->m_parameters.matchmaking_hopper_list.get_allowed() &&
        squad_session_parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        t_matchmaking_preference_flags const * search_preference = squad_session_parameters->m_parameters.matchmaking_search_preference.get();
        s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria = squad_session_parameters->m_parameters.matchmaking_progress_search_criteria.get();
        progress_out->progress_type = _life_cycle_matchmaking_progress_searching_for_match;
        progress_out->searching.search_preference = *search_preference;
        progress_out->searching.search_criteria = *search_criteria;
        memset(&progress_out->searching.search_stage, 0, 52);
        c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();
        s_network_session_matchmaking_hopper_list const * hopper_list = squad_session_parameters->m_parameters.matchmaking_hopper_list.get();
        s_network_session_matchmaking_hopper const * hopper = squad_session_parameters->m_parameters.matchmaking_hopper.get();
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
        progress_out->common.current_squad_player_count = squad_session_membership->get_player_count();
    }
}

void c_life_cycle_state_handler_matchmaking_start::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();
    c_life_cycle_helpers::matchmaking_update_required_files_for_hopper(squad_session);
    if (!m_flags.test(_matchmaking_start_left_initial_posse_bit))
    {
        c_network_session * posse_session = manager->get_posse_session();
        set_status_string("leaving posse");
        if (network_time_since(get_enter_time()) > get_network_configuration().sub_0470_group.sub_0494.m_u32_049C)
        {
            generate_event(_event_warning, "networking:logic:life-cycle:matchmaking_start: we have been waiting too long for the posse leave to finish, forcing a disconnect");
            posse_session->force_disconnect();
        }
        if (posse_session->disconnected())
        {
            network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_ready_to_start_bit, true);
            m_flags.set(_matchmaking_start_left_initial_posse_bit, true);
        }
        else if (!posse_session->leaving_session())
        {
            generate_event(_event_warning, "networking:logic:life-cycle:matchmaking_start: we should already be leaving the posse by now, and we are not? leaving again!");
            posse_session->leave_session_and_disconnect();
        }
    }
    update_posse_start();
    if (squad_session->is_host() && squad_session_membership->all_peers_established())
    {
        if (!c_life_cycle_helpers::session_composition_valid_for_current_hopper(squad_session, _life_cycle_session_type_squad))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: squad session composition invalid, going back to pre-game");
            return_squad_to_pre_game(_network_session_parameter_session_messaging_matchmaking_start_failed);
        }
        else if (squad_session_membership->peer_property_flag_test_any_peer(_network_session_peer_properties_status_match_idle_controller_bit))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: squad leader has idle controller, going back to pre-game");
            return_squad_to_pre_game(_network_session_parameter_session_messaging_idle_controller);
        }
        else
        {
            if (!m_flags.test(_matchmaking_start_search_criteria_updated_bit))
            {
                if (!squad_allowed_to_start_matchmaking(false))
                {
                    set_status_string("waiting to for squad to start");
                    if (!m_flags.test(_matchmaking_start_waiting_for_squad_start_bit))
                    {
                        m_flags.set(_matchmaking_start_waiting_for_squad_start_bit, true);
                        m_waiting_for_squad_start_time = network_time_get();
                    }
                    if (network_time_since(m_waiting_for_squad_start_time) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04A0)
                    {
                        squad_allowed_to_start_matchmaking(true);
                        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: squad can't start matchmaking, going back to pre-game");
                        return_squad_to_pre_game(_network_session_parameter_session_messaging_matchmaking_start_failed);
                    }
                }
                else
                {
                    c_life_cycle_helpers::update_matchmaking_search_criteria(squad_session, _life_cycle_session_type_squad, NULL, k_life_cycle_session_type_none, false);
                    m_flags.set(_matchmaking_start_search_criteria_updated_bit, true);
                }
            }
            if (!m_flags.test(_matchmaking_start_squad_ready_bit))
            {
                update_squad_ready();
            }
            if (m_flags.test(_matchmaking_start_search_criteria_updated_bit) && m_flags.test(_matchmaking_start_squad_ready_bit))
            {
                update_posse_creation();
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

e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_start::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    if (c_life_cycle_helpers::session_get_life_cycle_state(squad_session) == _life_cycle_state_matchmaking_start)
    {
        switch (c_life_cycle_helpers::session_get_life_cycle_mode(squad_session))
        {
        case _life_cycle_mode_active:
            result = _life_cycle_state_transition_unchanged;
            break;
        case _life_cycle_mode_sleeping:
        {
            c_network_session * posse_session = get_manager()->get_posse_session();
            e_life_cycle_state posse_life_cycle_state = c_life_cycle_helpers::session_get_life_cycle_state(posse_session);
            switch (posse_life_cycle_state)
            {
            case _life_cycle_state_none:
                result = _life_cycle_state_transition_unchanged;
                break;
            case _life_cycle_state_matchmaking_recycle:
                manager->request_state_change(_life_cycle_state_matchmaking_recycle, c_life_cycle_helpers::session_get_life_cycle_state_token(posse_session), 0, NULL);
                result = _life_cycle_state_transition_change_requested;
                break;
            default:
                generate_event(_event_error, "networking:logic:life_cycle:matchmaking_start: squad is sleeping, but posse is in bad state [%d]", posse_life_cycle_state);
                break;
            }
            break;
        }
        }
    }
    if (result == _life_cycle_state_transition_unchanged)
    {
        result = c_life_cycle_helpers::update_for_state_token_changes(manager, state_token, squad_session, _life_cycle_state_matchmaking_start, 0, NULL);
    }
    return result;
}

void c_life_cycle_state_handler_matchmaking_start::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    assert_tag_debug_untracked_jul_11_2011(293, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(294, entry_data==NULL);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    m_flags.clear();
    m_waiting_for_squad_start_time = 0;
    m_posse_creation_start_time = 0;
    m_waiting_for_squad_peers_start_time = 0;
    if (squad_session->is_host())
    {
        c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
        squad_session_parameters->clear_parameters_with_mask(
            t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_34) |
            t_network_session_parameter_mask_no_init::make_flag(_network_session_parameter_35));
        m_flags.set(_matchmaking_start_entered_as_host_bit, true);
    }
    {
        c_network_session * posse_session = manager->get_posse_session();
        posse_session->leave_session_and_disconnect();
    }
    {
        c_network_session * group_session = manager->get_group_session();
        group_session->leave_session_and_disconnect();
    }
    {
        c_network_session * target_session = manager->get_target_session();
        target_session->force_disconnect();
    }
    network_session_interface_clear_peer_status_flags();
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        network_banhammer_set_controller_repeated_play_coefficient(controller_index, NONE);
    }
    network_join_set_join_queue_mode(_network_join_queue_closed_while_in_match);
}

void c_life_cycle_state_handler_matchmaking_start::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_ready_to_start_bit, false);
}

void c_life_cycle_state_handler_matchmaking_start::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    assert_tag_debug_untracked_jul_11_2011(368, session_type == _life_cycle_session_type_squad);
    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: became squad host without required session parameters, aborting matchmaking");
    c_life_cycle_helpers::session_host_abort_matchmaking(get_manager()->get_squad_session());
}

/* ---------- private code */

bool c_life_cycle_state_handler_matchmaking_start::squad_allowed_to_start_matchmaking(bool log_failure)
{
    bool can_start = true;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session const * squad_session = manager->get_squad_session();
    c_network_session_parameters const * squad_session_parameters = squad_session->get_session_parameters();
    c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();
    s_network_session_matchmaking_hopper_list const * hopper_list = squad_session_parameters->m_parameters.matchmaking_hopper_list.get();
    s_network_session_matchmaking_hopper const * hopper = squad_session_parameters->m_parameters.matchmaking_hopper.get();
    if (hopper_list->hopper_load_status != _network_files_load_complete)
    {
        if (log_failure)
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: hopper list not fully loaded, can't start matchmaking");
        }
        can_start = false;
    }
    else
    {
        c_flags<long, unsigned long, 16> player_mask;
        e_session_game_start_error start_error = multiplayer_game_is_playable(hopper->identifier, true, true, squad_session_membership, &player_mask);
        if (start_error != _session_game_start_error_none)
        {
            if (log_failure)
            {
                generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: multiplayer game is not playable, can't start matchmaking [error 0x%08X/player mask 0x%08X]", start_error, player_mask);
            }
            can_start = false;
        }
    }
    return can_start;
}

void c_life_cycle_state_handler_matchmaking_start::update_squad_ready(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();
    assert_tag_debug_untracked_jul_11_2011(430, squad_session->is_host());
    set_status_string("squad ready");
    if (squad_session_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_ready_to_start_bit))
    {
        m_flags.set(_matchmaking_start_squad_ready_bit, true);
    }
}

void c_life_cycle_state_handler_matchmaking_start::update_posse_creation(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    bool should_continue = true;
    set_status_string("posse creation");
    if (!m_flags.test(_matchmaking_start_entered_as_host_bit))
    {
        c_network_session * squad_session = manager->get_squad_session();
        c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
        generate_event(_event_message, "networking:logic:life_cycle:matchmaking_start: became host after we entered the state..restarting the state");
        squad_session_parameters->m_parameters.life_cycle.increment_state_token();
        should_continue = false;
    }
    if (should_continue)
    {
        c_network_session * squad_session = manager->get_squad_session();
        if (!m_flags.test(_matchmaking_start_posse_creation_started_bit))
        {
            network_join_clear_join_result();
            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_start: creating posse session");
            create_posse_session();
            m_flags.set(_matchmaking_start_posse_creation_started_bit, true);
            m_posse_creation_start_time = network_time_get();
        }
        if (m_flags.test(_matchmaking_start_posse_creation_started_bit))
        {
            if (!m_flags.test(_matchmaking_start_posse_created_bit))
            {
                e_life_cycle_join_result join_result = network_join_get_join_result();
                bool failed = false;
                set_status_string("waiting for posse creation");
                if (join_result == _life_cycle_join_result_in_progress)
                {
                    if (network_time_since(m_posse_creation_start_time) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04A4)
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: posse session creation is taking to long! aborting");
                        failed = true;
                    }
                }
                else
                {
                    bool join_succeeded = join_result == _life_cycle_join_result_none;
                    if (join_succeeded)
                    {
                        generate_event(_event_message, "networking:logic:life_cycle:matchmaking_start: posse session created, and squad has joined");
                        m_flags.set(_matchmaking_start_posse_created_bit, true);
                    }
                    else
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: failed to create posse session [result %d], aborting", join_result);
                        failed = true;
                    }
                    network_join_clear_join_result();
                }
                if (failed)
                {
                    return_squad_to_pre_game(_network_session_parameter_session_messaging_matchmaking_start_failed);
                }
            }
            if (m_flags.test(_matchmaking_start_posse_start_completed_bit))
            {
                c_network_session * posse_session = manager->get_posse_session();
                set_status_string("calling posse start");
                if (posse_session->established())
                {
                    c_network_session_membership const * posse_membership = posse_session->get_session_membership();
                    c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
                    if (!posse_membership->all_peers_established())
                    {
                        set_status_string("waiting for posse establishment");
                    }
                    else if (!c_life_cycle_helpers::session_peers_established_in_session(squad_session, posse_session))
                    {
                        if (!m_flags.test(_matchmaking_start_waiting_for_squad_peers_bit))
                        {
                            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: waiting for squad peers to show up in posse...");
                            m_waiting_for_squad_peers_start_time = network_time_get();
                            m_flags.set(_matchmaking_start_waiting_for_squad_peers_bit, true);
                        }
                        if (network_time_since(m_waiting_for_squad_peers_start_time) >= get_network_configuration().sub_0470_group.sub_0494.m_u32_04A8)
                        {
                            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: squad peers failed to join posse session, aborting");
                            return_squad_to_pre_game(_network_session_parameter_session_messaging_matchmaking_start_failed);
                        }
                    }
                    else if (!posse_membership->peer_property_flag_test(_peer_property_flag_test_all_peers, _network_session_peer_properties_status_match_posse_started_bit))
                    {
                        // still waiting for every peer to start the posse session
                    }
                    else if (posse_membership->peer_property_flag_test_any_peer(_network_session_peer_properties_status_match_posse_start_failed_bit))
                    {
                        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: posse start failed, aborting");
                        return_squad_to_pre_game(_network_session_parameter_session_messaging_matchmaking_start_failed);
                    }
                    else
                    {
                        finish_posse_session_creation();
                        if (!c_life_cycle_helpers::session_composition_valid_for_current_hopper(posse_session, _life_cycle_session_type_posse))
                        {
                            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: posse session has invalid session composition, aborting");
                            return_squad_to_pre_game(_network_session_parameter_session_messaging_matchmaking_start_failed);
                        }
                        else
                        {
                            generate_event(_event_message, "networking:logic:life_cycle:matchmaking_start: squad has joined posse, squad is going to sleep");
                            assert_tag_debug_untracked_jul_11_2011(604, c_life_cycle_helpers::session_get_life_cycle_state(squad_session) == _life_cycle_state_matchmaking_start);
                            squad_session_parameters->m_parameters.life_cycle.set_mode(_life_cycle_mode_sleeping);
                            posse_session->get_session_parameters()->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_recycle);
                        }
                    }
                }
            }
        }
    }
}

void c_life_cycle_state_handler_matchmaking_start::create_posse_session(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
    bool success = true;
    if (!squad_session_parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        generate_event(_event_error, "networking:logic:life_cycle:matchmaking_start: failed to get hopper from squad for posse, aborting");
        success = false;
    }
    if (!squad_session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
    {
        generate_event(_event_error, "networking:logic:life_cycle:matchmaking_start: failed to get hopper list from squad for posse, aborting");
        success = false;
    }
    if (!success)
    {
        generate_event(_event_error, "networking:logic:life_cycle:matchmaking_start: posse creation preconditions not met, can't create posse");
        return_squad_to_pre_game(_network_session_parameter_session_messaging_matchmaking_start_failed);
    }
    else
    {
        network_join_local_squad_to_local_posse();
    }
}

void c_life_cycle_state_handler_matchmaking_start::update_posse_start(void)
{
    if (m_flags.test(_matchmaking_start_left_initial_posse_bit))
    {
        if (!m_flags.test(_matchmaking_start_posse_start_initiated_bit))
        {
            c_life_cycle_state_manager * manager = get_manager();
            c_network_session * squad_session = manager->get_squad_session();
            c_network_session_membership const * squad_session_membership = squad_session->get_session_membership();
            if ((squad_session->is_host() && m_flags.test(_matchmaking_start_posse_created_bit)) ||
                squad_session_membership->peer_property_flag_test(_peer_property_flag_test_host, _network_session_peer_properties_status_match_posse_started_bit))
            {
                c_network_session * posse_session = manager->get_posse_session();
                if (posse_session->established())
                {
                    long posse_managed_session_index = posse_session->managed_session_index();
                    assert_tag_debug_untracked_jul_11_2011(679, posse_managed_session_index != NONE);
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_start: starting posse session [managed session %d]", posse_managed_session_index);
                    managed_session_game_start(posse_managed_session_index);
                    m_flags.set(_matchmaking_start_posse_start_initiated_bit, true);
                }
            }
        }
        else if (!m_flags.test(_matchmaking_start_posse_start_completed_bit) && !m_flags.test(_matchmaking_start_posse_start_failed_bit))
        {
            c_life_cycle_state_manager * manager = get_manager();
            c_network_session * posse_session = manager->get_posse_session();
            if (posse_session->established())
            {
                long managed_session_index = posse_session->managed_session_index();
                c_flags_no_init<e_managed_session_status_flags, unsigned short, k_managed_session_status_flags_count> status = managed_session_get_status(managed_session_index);
                if (status.test(_managed_session_game_start_in_progress_bit))
                {
                    // still waiting for the posse session to start
                }
                else if (status.test(_managed_session_game_started_bit))
                {
                    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_start: posse start complete");
                    posse_start_mark_complete();
                }
                else if (status.test(_managed_session_game_start_failed_bit))
                {
                    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_start: failed to start posse session");
                    posse_start_mark_failed();
                }
            }
        }
    }
}

void c_life_cycle_state_handler_matchmaking_start::posse_start_mark_complete(void)
{
    assert_tag_debug_untracked_jul_11_2011(725, m_flags.test(_matchmaking_start_posse_start_initiated_bit));
    assert_tag_debug_untracked_jul_11_2011(726, !m_flags.test(_matchmaking_start_posse_start_completed_bit));
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_posse_started_bit, true);
    m_flags.set(_matchmaking_start_posse_start_completed_bit, true);
}

void c_life_cycle_state_handler_matchmaking_start::posse_start_mark_failed(void)
{
    assert_tag_debug_untracked_jul_11_2011(737, m_flags.test(_matchmaking_start_posse_start_initiated_bit));
    assert_tag_debug_untracked_jul_11_2011(738, !m_flags.test(_matchmaking_start_posse_start_failed_bit));
    posse_start_mark_complete();
    network_session_interface_set_peer_status_flag(_network_session_peer_properties_status_match_posse_start_failed_bit, true);
    m_flags.set(_matchmaking_start_posse_start_failed_bit, true);
}

void c_life_cycle_state_handler_matchmaking_start::finish_posse_session_creation(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session * posse_session = manager->get_posse_session();
    c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
    c_network_session_parameters * posse_session_parameters = posse_session->get_session_parameters();
    posse_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_recycle);
    {
        s_network_session_matchmaking_hopper const * hopper = squad_session_parameters->m_parameters.matchmaking_hopper.get();
        posse_session_parameters->m_parameters.matchmaking_hopper.set(hopper);
    }
    {
        s_network_session_matchmaking_hopper_list const * hopper_list = squad_session_parameters->m_parameters.matchmaking_hopper_list.get();
        posse_session_parameters->m_parameters.matchmaking_hopper_list.set(hopper_list);
    }
    {
        t_matchmaking_preference_flags const * search_preference = squad_session_parameters->m_parameters.matchmaking_search_preference.get();
        posse_session_parameters->m_parameters.matchmaking_search_preference.set(search_preference);
    }
    {
        c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
        posse_session_parameters->m_parameters.session_size.set_max_player_count(hopper_configuration->get_maximum_player_count());
    }
    generate_event(_event_message, "networking:logic:life_cycle:matchmaking_start: created posse session");
}

void c_life_cycle_state_handler_matchmaking_start::return_squad_to_pre_game(e_network_session_parameter_session_messaging_type messaging_type)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
    assert_tag_debug_untracked_jul_11_2011(799, squad_session->is_host());
    network_session_interface_set_session_messaging(squad_session, messaging_type);
    squad_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_pre_game);
}
