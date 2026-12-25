#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_joining.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_joining.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_joining::initialize(c_life_cycle_state_manager * manager)
{
    c_life_cycle_state_handler_flags state_handler_flags;
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_joining,
        &state_handler_flags,
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL));
}

void c_life_cycle_state_handler_joining::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_joining::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session const * target_squad_session = manager->get_target_session();
    if (!m_flags.test(_joining_can_exit_bit))
    {
        bool can_exit = true;
        if (squad_session->leaving_session())
        {
            can_exit = false;
        }
        else if (!squad_session->disconnected())
        {
            generate_event(_event_warning, "networking:logic:life-cycle:joining: squad no longer leaving, but did not disconnect? exiting joining");
        }
        else if (target_squad_session->disconnected())
        {
            generate_event(_event_warning, "networking:logic:life-cycle:joining: target has become disconnected, and we are squad-less, recreating with game mode [%d]", m_failure_game_mode);
            network_life_cycle_create_local_squad(squad_session->session_class());
            user_interface_networking_enter_pregame_location(m_failure_game_mode);
            assert_tag_debug_untracked_jul_11_2011(74, !squad_session->disconnected());
        }
        else
        {
            generate_event(_event_message, "networking:logic:life-cycle:joining: swapping to the target session");
            squad_session->force_disconnect();
            manager->swap_squad_sessions();
        }
        if (can_exit)
        {
            m_flags.set(_joining_can_exit_bit, true);
        }
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_joining::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unchanged;
    if (m_flags.test(_joining_can_exit_bit))
    {
        c_life_cycle_state_manager * manager = get_manager();
        c_network_session const * squad_session = manager->get_squad_session();
        generate_event(_event_message, "networking:logic:life-cycle:joining: exiting joining, moving to pre-game [squad state %d]", c_life_cycle_helpers::session_get_life_cycle_state(squad_session));
        manager->request_state_change(_life_cycle_state_pre_game, c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session), 0, NULL);
        result = _life_cycle_state_transition_change_requested;
    }
    return result;
}

void c_life_cycle_state_handler_joining::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    c_network_session const * target_squad_session = manager->get_target_session();
    assert_tag_debug_untracked_jul_11_2011(126, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(127, entry_data==NULL);
    assert_tag_debug_untracked_jul_11_2011(128, target_squad_session->session_type() == _network_session_type_squad);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    m_flags.clear();
    m_failure_game_mode = _gui_game_mode_custom_games_lobby;
    network_join_set_join_queue_mode(_network_join_closed_to_all_joins);
    if (!squad_session->disconnected() && !squad_session->leaving_session())
    {
        generate_event(_event_warning, "networking:logic:life-cycle:joining: entered leaving with a non-disconnected/non-leaving squad, leaving and disconnecting");
        squad_session->leave_session_and_disconnect();
    }
    if (!squad_session->disconnected() && squad_session->get_session_parameters()->m_parameters.ui_game_mode.get_allowed())
    {
        m_failure_game_mode = *squad_session->get_session_parameters()->m_parameters.ui_game_mode.get();
    }
    else
    {
        m_failure_game_mode = _gui_game_mode_custom_games_lobby;
    }
    user_interface_networking_clear_last_game_started();
}

void c_life_cycle_state_handler_joining::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
}

/* ---------- private code */
