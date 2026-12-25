#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_none.cpp"

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_none.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_none::initialize(c_life_cycle_state_manager * manager)
{
    c_life_cycle_state_handler_flags state_handler_flags;
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_none,
        &state_handler_flags,
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL),
        t_network_session_parameter_mask(0ULL));
}

void c_life_cycle_state_handler_none::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_none::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    if (!squad_session->disconnected() && !squad_session->leaving_session())
    {
        if (squad_session->is_host())
        {
            c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
            session_parameters->m_parameters.life_cycle.set_state(_life_cycle_state_pre_game);
        }
        generate_event(_event_message, "networking:logic:life-cycle:none: state none with a squad, entering pregame");
        manager->request_state_change(
            _life_cycle_state_pre_game,
            c_life_cycle_helpers::session_get_life_cycle_state_token(squad_session),
            0,
            NULL);
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_none::update_for_state_transition(long state_token)
{
    return _life_cycle_state_transition_unchanged;
}

void c_life_cycle_state_handler_none::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(84, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(85, entry_data==NULL);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * squad_session = manager->get_squad_session();
    if (!squad_session->disconnected() && network_join_is_join_to_squad_in_progress())
    {
        generate_event(_event_message, "networking:logic:life-cycle:none: entered none with a valid squad session and a join is in progress, not killing target");
    }
    else
    {
        c_network_session * target_session = manager->get_target_session();
        if (!target_session->disconnected())
        {
            generate_event(_event_message, "networking:logic:life-cycle:none: entered none witha target, and nobody should be using it...die!");
            target_session->force_disconnect();
        }
    }
    network_squad_session_set_closed_status(_network_session_closed_not_closed);
    network_join_set_join_queue_mode(_network_join_closed_to_all_joins);
}

void c_life_cycle_state_handler_none::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_handler::exit(to);
}

/* ---------- private code */

