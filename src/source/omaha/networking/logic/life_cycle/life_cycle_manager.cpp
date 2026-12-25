/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_manager.cpp"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_manager::initialize(
    c_network_channel_manager * channel_manager,
    c_network_session_manager * session_manager,
    c_network_session * squad_session,
    c_network_session * posse_session,
    c_network_session * group_session,
    c_network_session * target_session)
{
    m_handlers.set_all(NULL);
    m_current_state = _life_cycle_state_none;
    m_current_state_token = 0;
    m_channel_manager = channel_manager;
    m_session_manager = session_manager;
    m_squad_session = squad_session;
    m_posse_session = posse_session;
    m_group_session = group_session;
    m_target_session = target_session;
    m_pending_state_change = false;
    m_pending_state = _life_cycle_state_none;
    m_pending_state_token = 0;
    m_squad_messaging_data.initialize();
    m_posse_messaging_data.initialize();
    m_last_election_toast_time = 0;
    m_pause_state_enabled = false;
    m_pause_state = _life_cycle_state_none;
}

void c_life_cycle_state_manager::s_session_messaging_data::initialize(void)
{
    session_identifier_valid = false;
    memset(&session_identifier, 0, sizeof(session_identifier));
    current_cookie = NONE;
}

void c_life_cycle_state_manager::dispose(void)
{
}

void c_life_cycle_state_manager::update(void)
{
    update_messaging();
    if (m_matchmaking_quality.needs_submission_to_webstats())
    {
        m_matchmaking_quality.submit_to_webstats();
    }
    if (m_pending_state_change)
    {
        m_pending_state_change = false;
        set_current_state(
            m_pending_state,
            m_pending_state_token,
            m_pending_state_change_entry_data_size,
            m_pending_state_change_entry_data_size > 0 ? m_pending_state_change_entry_data : NULL);
    }
    if (!m_pending_state_change)
    {
        verify_session_states();
    }
    if (!m_pending_state_change)
    {
        update_abort_matchmaking();
    }
    if (!m_pending_state_change && current_state_ready_for_state_transition_or_query())
    {
        bool should_update = true;
        c_life_cycle_state_handler * current_state_handler = get_current_state_handler();
        if (m_pause_state_enabled && current_state_handler->get_state() == m_pause_state)
        {
            should_update = false;
        }
        if (should_update)
        {
            e_life_cycle_state_transition_type transition_type = current_state_handler->update_for_state_transition(m_current_state_token);
            switch (transition_type)
            {
            case _life_cycle_state_transition_unhandled:
                {
                    e_life_cycle_state current_squad_state = c_life_cycle_helpers::session_get_life_cycle_state(m_squad_session);
                    e_life_cycle_state current_posse_state = c_life_cycle_helpers::session_get_life_cycle_state(m_posse_session);
                    e_life_cycle_state current_group_state = c_life_cycle_helpers::session_get_life_cycle_state(m_group_session);
                    generate_event(_event_message, "networking:lifecycle: current state '%s' can't update [%s/%s/%s], transitioning to none",
                        current_state_handler->get_state_string(),
                        current_state_handler->test_flag(_life_cycle_state_handler_requires_squad_session_bit) ? network_life_cycle_get_state_description(current_squad_state) : "UNREQUIRED",
                        current_state_handler->test_flag(_life_cycle_state_handler_requires_posse_session_bit) ? network_life_cycle_get_state_description(current_posse_state) : "UNREQUIRED",
                        current_state_handler->test_flag(_life_cycle_state_handler_requires_group_session_bit) ? network_life_cycle_get_state_description(current_group_state) : "UNREQUIRED");
                    set_current_state(_life_cycle_state_none, m_current_state_token, 0, NULL);
                }
                break;

            case _life_cycle_state_transition_change_requested:
                assert_tag_debug_untracked_jul_11_2011(144, m_pending_state_change);
                break;

            case _life_cycle_state_transition_unchanged:
                if (current_state_prepare_for_update())
                {
                    verify_session_hierarchy();
                    current_state_handler->set_status_string("");
                    current_state_handler->update();
                }
                break;

            default:
                halt_tag_debug_untracked_jul_11_2011(165, "unreachable");
                break;
            }
        }
    }
}

void c_life_cycle_state_manager::terminate(void)
{
    set_current_state(_life_cycle_state_none, m_current_state_token, 0, NULL);
}

void c_life_cycle_state_manager::request_state_change(e_life_cycle_state state, long state_token, long entry_data_size, void const * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(191, entry_data_size<=k_maximum_state_change_entry_data_size);
    assert_tag_debug_untracked_jul_11_2011(192, state != m_current_state || state_token != m_current_state_token);
    assert_tag_debug_untracked_jul_11_2011(193, VALID_INDEX(state_token, k_life_cycle_max_state_token));
    m_pending_state_change = true;
    m_pending_state = state;
    m_pending_state_token = state_token;
    m_pending_state_change_entry_data_size = entry_data_size;
    memset(m_pending_state_change_entry_data, 0, sizeof(m_pending_state_change_entry_data));
    if (m_pending_state_change_entry_data_size > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(204, entry_data!=NULL);
        memcpy(m_pending_state_change_entry_data, entry_data, m_pending_state_change_entry_data_size);
    }
}

void c_life_cycle_state_manager::set_current_state(e_life_cycle_state state, long state_token, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(217, (entry_data_size==0&&entry_data==NULL)||(entry_data_size>0&&entry_data!=NULL));

    if (m_current_state != state || m_current_state_token != state_token)
    {
        assert_tag_debug_untracked_jul_11_2011(225, state>=0&&state<k_life_cycle_state_count);
        c_life_cycle_state_handler * from_handler = m_handlers[get_current_state()];
        c_life_cycle_state_handler * to_handler = m_handlers[state];
        assert_tag_debug_untracked_jul_11_2011(230, from_handler!=NULL);
        assert_tag_debug_untracked_jul_11_2011(231, to_handler!=NULL);
        from_handler->exit(to_handler);
        m_current_state = state;
        m_current_state_token = state_token;
        to_handler->enter(from_handler, entry_data_size, entry_data);
    }
}

void c_life_cycle_state_manager::swap_squad_sessions(void)
{
    assert_tag_debug_untracked_jul_11_2011(245, m_target_session->session_type() == _network_session_type_squad);
    generate_event(_event_message, "networking:logic:life-cycle: swapping target and squad");
    c_network_session * previous_squad_session = m_squad_session;
    m_squad_session = m_target_session;
    m_target_session = previous_squad_session;
}

void c_life_cycle_state_manager::swap_target_and_posse_sessions(void)
{
    assert_tag_debug_untracked_jul_11_2011(259, m_target_session->session_type() == _network_session_type_group);
    generate_event(_event_message, "networking:logic:life-cycle: swapping target and posse");
    c_network_session * previous_posse_session = m_posse_session;
    m_posse_session = m_target_session;
    m_target_session = previous_posse_session;
}

void c_life_cycle_state_manager::swap_target_and_group_sessions(void)
{
    assert_tag_debug_untracked_jul_11_2011(273, m_target_session->session_type() == _network_session_type_group);
    generate_event(_event_message, "networking:logic:life-cycle: swapping target and group");
    c_network_session * previous_group_session = m_group_session;
    m_group_session = m_target_session;
    m_target_session = previous_group_session;
}

char const * c_life_cycle_state_manager::get_status_string(void) const
{
    return get_current_state_handler()->get_status_string();
}

c_life_cycle_state_handler * c_life_cycle_state_manager::get_current_state_handler(void) const
{
    assert_tag_debug_untracked_jul_11_2011(293, m_handlers[get_current_state()]!=NULL);
    return m_handlers[get_current_state()];
}

void c_life_cycle_state_manager::register_state_handler(e_life_cycle_state state, c_life_cycle_state_handler * handler)
{
    assert_tag_debug_untracked_jul_11_2011(302, m_handlers[state]==NULL);
    m_handlers[state] = handler;
}

void c_life_cycle_state_manager::deregister_state_handler(e_life_cycle_state state, c_life_cycle_state_handler const * handler)
{
    assert_tag_debug_untracked_jul_11_2011(312, m_handlers[state]==handler);
    m_handlers[state] = NULL;
}

void c_life_cycle_state_manager::verify_session_states(void)
{
    c_network_session * squad_session = get_squad_session();
    c_network_session * posse_session = get_posse_session();
    c_network_session * group_session = get_group_session();
    c_life_cycle_state_handler * current_state = get_current_state_handler();
    assert_tag_debug_untracked_jul_11_2011(326, !m_pending_state_change);

    if (current_state->test_flag(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit) && !online_is_connected_to_live())
    {
        bool leave_and_disconnect = false;
        generate_event(_event_warning, "networking:logic:life-cycle: lost connection to live in state '%s', going to leaving", current_state->get_state_string());
        request_state_change(_life_cycle_state_leaving, m_current_state_token, 1, &leave_and_disconnect);
    }

    if (current_state->test_flag(_life_cycle_state_handler_requires_squad_session_bit))
    {
        if (squad_session->leaving_session())
        {
            bool leave_to_disconnect = false;
            generate_event(_event_message, "networking:logic:life-cycle: in state %s which requires a squad, but squad is leaving, going to leaving", current_state->get_state_string());
            request_state_change(_life_cycle_state_leaving, m_current_state_token, 1, &leave_to_disconnect);
        }
        else if (squad_session->disconnected())
        {
            generate_event(_event_critical, "networking:logic:life-cycle: in state %s which requires a squad, but squad is disconencted, going to state none", current_state->get_state_string());
            request_state_change(_life_cycle_state_none, m_current_state_token, 0, NULL);
        }
        else if (network_life_cycle_in_matchmaking())
        {
            network_squad_session_set_closed_status(_network_session_closed_matchmaking);
        }
    }

    if (current_state->test_flag(_life_cycle_state_handler_requires_posse_session_bit))
    {
        if (posse_session->disconnected())
        {
            generate_event(_event_critical, "networking:logic:life_cycle: in state '%s' disconnected from posse session in life-cycle state requiring posse", current_state->get_state_string());
            request_state_change(_life_cycle_state_none, m_current_state_token, 0, NULL);
        }
    }
    else if (!current_state->test_flag(_life_cycle_state_handler_allows_posse_session_bit))
    {
        if (!posse_session->disconnected() && !posse_session->leaving_session())
        {
            generate_event(_event_message, "networking:logic:life-cycle: in state %s which does not allow a posse, leaving", current_state->get_state_string());
            posse_session->leave_session_and_disconnect();
        }
    }

    if (current_state->test_flag(_life_cycle_state_handler_requires_group_session_bit))
    {
        if (group_session->disconnected())
        {
            generate_event(_event_critical, "networking:logic:life_cycle: in state '%s' disconnected from group session in life-cycle state requiring group", current_state->get_state_string());
            request_state_change(_life_cycle_state_none, m_current_state_token, 0, NULL);
        }
    }
    else if (!current_state->test_flag(_life_cycle_state_handler_allows_group_session_bit))
    {
        if (!group_session->disconnected() && !group_session->leaving_session())
        {
            generate_event(_event_message, "networking:logic:life-cycle: in state %s which does not allow a group, leaving", current_state->get_state_string());
            group_session->leave_session_and_disconnect();
        }
    }
}

void c_life_cycle_state_manager::verify_session_hierarchy(void)
{
    c_network_session * squad_session = get_squad_session();
    c_network_session * posse_session = get_posse_session();
    c_network_session * group_session = get_group_session();
    c_life_cycle_state_handler * current_state = get_current_state_handler();
    assert_tag_debug_untracked_jul_11_2011(453, !m_pending_state_change);

    if (!network_join_is_any_join_in_progress()
        && !network_join_is_leaving_or_will_leave_group()
        && !network_join_is_leaving_or_will_leave_posse())
    {
        bool squad_can_verify = current_state->test_flag(_life_cycle_state_handler_requires_squad_session_bit)
            && squad_session->established()
            && !squad_session->leaving_session()
            && squad_session->get_session_membership()->all_peers_established();
        bool posse_can_verify = current_state->test_flag(_life_cycle_state_handler_requires_posse_session_bit)
            && posse_session->established()
            && !posse_session->leaving_session()
            && posse_session->get_session_membership()->all_peers_established();
        bool group_can_verify = current_state->test_flag(_life_cycle_state_handler_requires_group_session_bit)
            && group_session->established()
            && !group_session->leaving_session()
            && group_session->get_session_membership()->all_peers_established();

        if (posse_session->is_host() && posse_can_verify && group_can_verify)
        {
            c_network_session_membership const * posse_membership = posse_session->get_session_membership();
            c_network_session_membership const * group_membership = group_session->get_session_membership();
            for (long player_index = posse_membership->get_first_player(); player_index != NONE; player_index = posse_membership->get_next_player(player_index))
            {
                s_player_identifier const * player_id = posse_membership->get_player_identifier(player_index);
                if (group_membership->get_player_from_identifier(player_id) == NONE)
                {
                    long peer_index = posse_membership->get_player(player_index)->peer_index;
                    generate_event(_event_error, "networking:logic:life-cycle: posse player %d [peer %d] not in group, kicking", player_index, peer_index);
                    posse_session->host_boot_machine(peer_index, _network_session_boot_reason_6);
                }
            }
        }

        if (squad_session->is_host() && squad_can_verify && posse_can_verify)
        {
            c_network_session_membership const * squad_membership = squad_session->get_session_membership();
            c_network_session_membership const * posse_membership = posse_session->get_session_membership();
            for (long player_index = squad_membership->get_first_player(); player_index != NONE; player_index = squad_membership->get_next_player(player_index))
            {
                s_player_identifier const * player_id = squad_membership->get_player_identifier(player_index);
                if (posse_membership->get_player_from_identifier(player_id) == NONE)
                {
                    long peer_index = squad_membership->get_player(player_index)->peer_index;
                    generate_event(_event_error, "networking:logic:life-cycle: squad player %d [peer %d] not in posse, kicking", player_index, peer_index);
                    squad_session->host_boot_machine(peer_index, _network_session_boot_reason_6);
                }
            }
        }
    }
}

void c_life_cycle_state_manager::update_abort_matchmaking(void)
{
    e_life_cycle_state current_state = get_current_state();
    bool check_abort_matchmaking = false;
    assert_tag_debug_untracked_jul_11_2011(525, !m_pending_state_change);

    switch (current_state)
    {
    case _life_cycle_state_pre_game:
    case _life_cycle_state_matchmaking_start:
    case _life_cycle_state_matchmaking_recycle:
    case _life_cycle_state_matchmaking_find_and_assemble_team:
    case _life_cycle_state_matchmaking_assemble_team:
    case _life_cycle_state_matchmaking_find_and_assemble_match:
    case _life_cycle_state_matchmaking_assemble_match:
    case _life_cycle_state_post_match:
        check_abort_matchmaking = true;
        break;
    }

    if (check_abort_matchmaking)
    {
        c_network_session * squad_session = get_squad_session();
        if (!squad_session->disconnected() && squad_session->is_host())
        {
            c_network_session_parameters * squad_session_parameters = squad_session->get_session_parameters();
            bool abort_matchmaking = false;
            if (squad_session_parameters->m_parameters.matchmaking_abort_requested.get_allowed())
            {
                abort_matchmaking = *squad_session_parameters->m_parameters.matchmaking_abort_requested.get();
            }
            if (abort_matchmaking)
            {
                generate_event(_event_message, "networking:logic:life_cycle: matchmaking abort requested, taking us back to idle");
                {
                    bool request_abort = false;
                    squad_session_parameters->m_parameters.matchmaking_abort_requested.set(&request_abort);
                }
                squad_session_parameters->m_parameters.countdown_timer.set(false, 0, _network_game_countdown_delayed_reason_none, NULL);
                squad_session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_pre_game);
            }
        }
    }
}

void c_life_cycle_state_manager::update_messaging(void)
{
    if (game_in_progress() && game_is_ui_shell())
    {
        c_network_session * squad_session = get_squad_session();
        if (squad_session->established())
        {
            update_session_messaging(squad_session, &m_squad_messaging_data);
        }
        c_network_session * posse_session = get_posse_session();
        if (posse_session->established())
        {
            update_session_messaging(posse_session, &m_posse_messaging_data);
        }
    }
    if (current_life_cycle_state_should_check_group_session_for_election_messaging())
    {
        c_network_session const * group_session = get_group_session();
        if (group_session->current_local_state() == _network_session_state_election)
        {
            long const k_election_toast_interval_msec = 10000;
            if (network_time_since(m_last_election_toast_time) >= k_election_toast_interval_msec)
            {
                user_interface_error_manager_get()->post_toast(_string_id_toast_matchmaking_problem_migration);
                m_last_election_toast_time = network_time_get();
            }
        }
    }
}

inline unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void c_life_cycle_state_manager::update_session_messaging(c_network_session * session, s_session_messaging_data * messaging_data)
{
    s_transport_secure_identifier current_session_id;
    if (session->get_session_id(&current_session_id))
    {
        messaging_data->session_identifier = current_session_id;
        messaging_data->session_identifier_valid = true;
    }
    if (messaging_data->session_identifier_valid)
    {
        c_network_session_parameters * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.session_messaging.get_allowed())
        {
            s_network_session_parameter_session_messaging const * messaging = session_parameters->m_parameters.session_messaging.get();
            c_network_session_membership const * session_membership = session->get_session_membership();
            long lowest_local_player_sequence_number = 0x100000;
            long local_peer_index = session_membership->local_peer_index();
            for (long player_index = session_membership->get_first_player(); player_index != NONE; player_index = session_membership->get_next_player(player_index))
            {
                s_network_session_player const * player = session_membership->get_player(player_index);
                if (player->peer_index == local_peer_index)
                {
                    lowest_local_player_sequence_number = lowest_local_player_sequence_number > player->player_sequence_number ? player->player_sequence_number : lowest_local_player_sequence_number;
                }
            }
            if (messaging->display_cookie != messaging_data->current_cookie && lowest_local_player_sequence_number < messaging->player_sequence_number)
            {
                switch (messaging->type)
                {
                case _network_session_parameter_session_messaging_idle_controller:
                    user_interface_error_manager_get()->post_error(_string_id_party_leader_idle_controller, k_any_controller, false);
                    break;

                case _network_session_parameter_session_messaging_search_timed_out:
                    user_interface_error_manager_get()->post_error(_string_id_matchmaking_search_timed_out, k_any_controller, false);
                    break;

                case _network_session_parameter_session_messaging_matchmaking_start_failed:
                    user_interface_error_manager_get()->post_error(_string_id_matchmaking_aborted_networking_difficulties, k_any_controller, false);
                    break;

                case _network_session_parameter_session_messaging_restarting_search_match_quality:
                    user_interface_error_manager_get()->post_toast(_string_id_toast_restarting_search_match_quality);
                    break;

                case _network_session_parameter_session_messaging_restarting_search:
                    user_interface_error_manager_get()->post_toast(_string_id_toast_restarting_search);
                    break;

                case _network_session_parameter_session_messaging_active_roster_incoming_queued_join:
                    user_interface_error_manager_get()->post_toast(_string_id_toast_active_roster_incoming_queued_join);
                    break;

                case _network_session_parameter_session_messaging_active_roster_incoming_join_cancelled:
                    user_interface_error_manager_get()->post_toast(_string_id_toast_active_roster_incoming_join_cancelled);
                    break;

                case _network_session_parameter_session_messaging_active_roster_incoming_join_failed_privacy:
                    user_interface_error_manager_get()->post_toast(_string_id_toast_active_roster_incoming_join_failed_privacy);
                    break;

                case _network_session_parameter_session_messaging_active_roster_incoming_join_failed:
                    user_interface_error_manager_get()->post_toast(_string_id_toast_active_roster_incoming_join_failed);
                    break;

                case _network_session_parameter_session_messaging_active_roster_queued_join_failed:
                    user_interface_error_manager_get()->post_toast(_string_id_toast_active_roster_queued_join_failed);
                    break;

                default:
                    generate_event(_event_error, "networking:logic:life-cycle: matchmaking message type %d unknown, can't post error", messaging->type);
                    break;
                }
            }
            messaging_data->current_cookie = messaging->display_cookie;
        }
        else
        {
            messaging_data->current_cookie = NONE;
        }
    }
}

bool c_life_cycle_state_manager::current_life_cycle_state_should_check_group_session_for_election_messaging(void) const
{
    bool check_for_messaging = false;
    switch (get_current_state())
    {
    case _life_cycle_state_matchmaking_find_and_assemble_team:
    case _life_cycle_state_matchmaking_assemble_team:
    case _life_cycle_state_matchmaking_find_and_assemble_match:
    case _life_cycle_state_matchmaking_assemble_match:
    case _life_cycle_state_matchmaking_arbitration:
    case _life_cycle_state_matchmaking_select_host:
    case _life_cycle_state_matchmaking_prepare_map:
    case _life_cycle_state_post_match:
        check_for_messaging = true;
        break;
    }
    return check_for_messaging;
}

bool c_life_cycle_state_manager::current_state_ready_for_state_transition_or_query(void) const
{
    bool ready = true;
    c_life_cycle_state_handler * current_state = get_current_state_handler();
    if (current_state->test_flag(_life_cycle_state_handler_requires_squad_session_bit))
    {
        c_network_session * squad_session = get_squad_session();
        c_network_session_parameters const * squad_session_parameters = squad_session->get_session_parameters();
        ready = ready && squad_session->established();
        ready = ready && squad_session_parameters->m_parameters.life_cycle.get_allowed();
    }
    if (current_state->test_flag(_life_cycle_state_handler_requires_posse_session_bit))
    {
        c_network_session * posse_session = get_posse_session();
        c_network_session_parameters const * posse_session_parameters = posse_session->get_session_parameters();
        ready = ready && posse_session->established();
        ready = ready && posse_session_parameters->m_parameters.life_cycle.get_allowed();
    }
    if (current_state->test_flag(_life_cycle_state_handler_requires_group_session_bit))
    {
        c_network_session * group_session = get_group_session();
        c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();
        ready = ready && group_session->established();
        ready = ready && group_session_parameters->m_parameters.life_cycle.get_allowed();
    }
    return ready;
}

bool c_life_cycle_state_manager::current_state_prepare_for_update(void) const
{
    bool ready = current_state_ready_for_state_transition_or_query();
    if (ready)
    {
        c_life_cycle_state_handler * current_state = get_current_state_handler();
        if (current_state->test_flag(_life_cycle_state_handler_requires_squad_session_bit))
        {
            c_network_session * squad_session = get_squad_session();
            c_network_session_parameters const * squad_session_parameters = squad_session->get_session_parameters();
            t_network_session_parameter_mask required_parameter_mask = current_state->get_required_squad_session_parameter_mask();
            if (!squad_session_parameters->parameters_valid(required_parameter_mask))
            {
                if (squad_session->is_host())
                {
                    current_state->handle_missing_required_session_parameter(_life_cycle_session_type_squad);
                }
                ready = false;
            }
        }
        if (current_state->test_flag(_life_cycle_state_handler_requires_posse_session_bit))
        {
            c_network_session * posse_session = get_posse_session();
            c_network_session_parameters const * posse_session_parameters = posse_session->get_session_parameters();
            t_network_session_parameter_mask required_parameter_mask = current_state->get_required_posse_session_parameter_mask();
            if (!posse_session_parameters->parameters_valid(required_parameter_mask))
            {
                if (posse_session->is_host())
                {
                    current_state->handle_missing_required_session_parameter(_life_cycle_session_type_posse);
                }
                ready = false;
            }
        }
        if (current_state->test_flag(_life_cycle_state_handler_requires_group_session_bit))
        {
            c_network_session * group_session = get_group_session();
            c_network_session_parameters const * group_session_parameters = group_session->get_session_parameters();
            t_network_session_parameter_mask required_parameter_mask = current_state->get_required_group_session_parameter_mask();
            if (!group_session_parameters->parameters_valid(required_parameter_mask))
            {
                if (group_session->is_host())
                {
                    current_state->handle_missing_required_session_parameter(_life_cycle_session_type_group);
                }
                ready = false;
            }
        }
    }
    return ready;
}

void c_life_cycle_state_manager::disband_and_reestablish_xbox_live_session(c_network_session * session)
{
    if (session->disconnected())
    {
        generate_event(_event_message, "networking:logic:life-cycle: not disbanding and reestablishing %s session, disconnected", session->get_id_string());
    }
    else if (session->session_class() != _network_session_class_xbox_live)
    {
        generate_event(_event_message, "networking:logic:life-cycle: not disbanding and reestablishing %s session, not an xbox live session", session->get_id_string());
    }
    else
    {
        session->disband_and_reestablish_as_host(_disband_and_reestablish_policy_0);
    }
}

void c_life_cycle_state_manager::set_pause_state(char const * state_string, bool enabled)
{
    bool found = false;
    long state_index = 0;
    for (; state_index < k_life_cycle_state_count; state_index++)
    {
        if (strncmp(m_handlers[state_index]->get_state_string(), state_string, strlen(state_string)) == 0)
        {
            generate_event(_event_warning, "networking:logic:life-cycle: set pause state for '%s' %s", state_string, enabled ? "ENABLED" : "DISABLED");
            m_pause_state_enabled = enabled;
            m_pause_state = m_handlers[state_index]->get_state();
            found = true;
            break;
        }
    }
    if (!found)
    {
        generate_event(_event_warning, "networking:logic:life-cycle: failed to set set pause state for '%s'", state_string);
    }
}

void c_life_cycle_state_manager::display_state_strings(void)
{
    for (long state_index = 0; state_index < k_life_cycle_state_count; state_index++)
    {
        generate_event(_event_warning, "%s", m_handlers[state_index]->get_state_string());
    }
}

void c_life_cycle_state_manager::request_leave_sessions(bool leave_and_disconnect)
{
    generate_event(_event_message, "networking:logic:life-cycle: leave requested to life-cycle manager (disconnect %s)", leave_and_disconnect ? "TRUE" : "FALSE");
    if (get_current_state() == _life_cycle_state_leaving)
    {
        generate_event(_event_message, "networking:logic:life-cycle: we are already leaving, no need to try again");
    }
    else
    {
        request_state_change(_life_cycle_state_leaving, m_current_state_token, sizeof(leave_and_disconnect), &leave_and_disconnect);
    }
}

void c_life_cycle_state_manager::notify_expect_squad_join(void)
{
    c_network_session const * squad_session = get_squad_session();
    assert_tag_debug_untracked_jul_11_2011(949, squad_session->disconnected() || squad_session->leaving_session());
    generate_event(_event_message, "networking:logic:life-cycle: life-cycle manager notified that we should expect a squad join, going to joining");
    if (get_current_state() == _life_cycle_state_joining)
    {
        generate_event(_event_warning, "networking:logic:life-cycle: we are already joining, no need to try again");
    }
    else
    {
        set_current_state(_life_cycle_state_joining, m_current_state_token, 0, NULL);
    }
}

void c_life_cycle_state_manager::notify_lost_connection(e_network_lost_connection_type lost_connection_type)
{
    generate_event(_event_message, "networking:logic:life-cycle: manager notified of connection loss");
    if (get_squad_session() != NULL)
    {
        if (lost_connection_type == _network_lost_connection_ethernet)
        {
            if (get_squad_session()->disconnected())
            {
                generate_event(_event_message, "networking:logic:life-cycle: not disbanding and reestablishing %s squad session, disconnected", get_squad_session()->get_id_string());
            }
            else
            {
                get_squad_session()->disband_and_reestablish_as_host(_disband_and_reestablish_policy_1);
            }
        }
        else
        {
            disband_and_reestablish_xbox_live_session(get_squad_session());
        }
    }
    disband_and_reestablish_xbox_live_session(get_posse_session());
    disband_and_reestablish_xbox_live_session(get_group_session());
    {
        c_life_cycle_state_handler * current_handler = get_current_state_handler();
        if (current_handler->test_flag(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit))
        {
            bool leave_and_disconnect = false;
            generate_event(_event_warning, "networking:logic:life-cycle: notified of connection loss in state '%s', going to leaving right now!", current_handler->get_state_string());
            set_current_state(_life_cycle_state_leaving, m_current_state_token, sizeof(leave_and_disconnect), &leave_and_disconnect);
        }
    }
}

bool c_life_cycle_helpers::is_map_precached(c_network_session const * session, unsigned long * out_peer_not_precached_mask)
{
    bool map_is_precached = true;
    c_network_session_membership const * session_membership = session->get_session_membership();
    unsigned long peer_not_precached_mask = 0;
    for (long peer_index = session_membership->get_first_peer(); peer_index != NONE; peer_index = session_membership->get_next_peer(peer_index))
    {
        switch (session_membership->get_peer(peer_index)->peer_map_status)
        {
        case _network_session_map_status_none:
        case _network_session_map_status_failed:
        case _network_session_map_status_precaching:
            SET_FLAG(peer_not_precached_mask, peer_index, true);
            map_is_precached = false;
            break;

        case _network_session_map_status_precached:
        case _network_session_map_status_loaded:
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(1047, "unreachable");
            break;
        }
    }
    if (out_peer_not_precached_mask != NULL)
    {
        *out_peer_not_precached_mask = peer_not_precached_mask;
    }
    return map_is_precached;
}

/* ---------- private code */
