#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_leaving.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_leaving.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_leaving::initialize(c_life_cycle_state_manager * manager)
{
    c_life_cycle_state_handler_flags state_handler_flags;
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_leaving,
        &state_handler_flags,
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL));
}

void c_life_cycle_state_handler_leaving::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_leaving::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    if (m_leave_and_disconnect)
    {
        if (squad_session->disconnected())
        {
            generate_event(_event_message, "networking:logic:life-cycle:leaving: squad session is disconnected, we can exit");
            m_flags.set(_leaving_ready_for_state_transition_bit, true);
        }
        else if (squad_session->leaving_session())
        {
            // already leaving, wait for the squad session to disconnect
        }
        else
        {
            generate_event(_event_message, "networking:logic:life-cycle:leaving: squad session need to be left to disconnect, leaving");
            squad_session->leave_session_and_disconnect();
        }
    }
    else if (squad_session->disconnected())
    {
        generate_event(_event_warning, "networking:logic:life-cycle:leaving: found ourselves with a disconnected squad, ditching to the main menu");
        m_leave_and_disconnect = true;
    }
    else if (squad_session->leaving_session())
    {
        // already leaving, wait for the squad session to be re-established
    }
    else if (!squad_session->is_host() || squad_session->get_session_membership()->get_peer_count() > 1)
    {
        generate_event(_event_message, "networking:logic:life-cycle:leaving: squad session needs to be left, leaving");
        squad_session->leave_session();
    }
    else
    {
        generate_event(_event_message, "networking:logic:life-cycle:leaving: squad session ready, we can exit");
        squad_session->get_session_parameters()->m_parameters.life_cycle.set_state(_life_cycle_state_pre_game);
        m_flags.set(_leaving_ready_for_state_transition_bit, true);
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_leaving::update_for_state_transition(long state_token)
{
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unchanged;
    if (m_flags.test(_leaving_ready_for_state_transition_bit))
    {
        c_life_cycle_state_manager * manager = get_manager();
        c_network_session const * squad_session = manager->get_squad_session();
        if (m_leave_and_disconnect)
        {
            assert_tag_debug_untracked_jul_11_2011(108, squad_session->disconnected());
            generate_event(_event_message, "networking:logic:life-cycle:leaving: squad is fully disconnected, going to none");
            manager->request_state_change(_life_cycle_state_none, 0, 0, NULL);
            result = _life_cycle_state_transition_change_requested;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(121, squad_session->established());
            assert_tag_debug_untracked_jul_11_2011(122, c_life_cycle_helpers::session_get_life_cycle_state(squad_session) == _life_cycle_state_pre_game);
            manager->request_state_change(_life_cycle_state_pre_game, c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session), 0, NULL);
            result = _life_cycle_state_transition_change_requested;
        }
    }
    return result;
}

void c_life_cycle_state_handler_leaving::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    assert_tag_debug_untracked_jul_11_2011(144, entry_data_size==sizeof(bool));
    assert_tag_debug_untracked_jul_11_2011(145, entry_data!=NULL);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    m_leave_and_disconnect = *static_cast<bool const *>(entry_data);
    m_flags.clear();
    if (!m_leave_and_disconnect)
    {
        if (!squad_session->disconnected() && squad_session->get_session_parameters()->m_parameters.ui_game_mode.get_allowed())
        {
            m_failure_game_mode = *squad_session->get_session_parameters()->m_parameters.ui_game_mode.get();
        }
        else
        {
            m_failure_game_mode = _gui_game_mode_custom_games_lobby;
        }
    }
    network_squad_session_set_closed_status(_network_session_closed_in_game);
    network_join_set_join_queue_mode(_network_join_closed_to_all_joins);
}

void c_life_cycle_state_handler_leaving::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
    if (!main_game_change_in_progress())
    {
        main_menu_launch();
    }
}

bool c_life_cycle_state_handler_leaving::is_leaving_and_disconnecting(void) const
{
    return m_leave_and_disconnect;
}

/* ---------- private code */
