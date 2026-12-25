#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\networkinglib\\life_cycle_state_handler.cpp"

/* ---------- headers */

#include "networkinglib\life_cycle_state_handler.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler::initialize(
    c_life_cycle_state_manager * manager,
    e_life_cycle_state state,
    c_life_cycle_state_handler_flags const * flags,
    t_network_session_parameter_mask required_squad_session_parameter_mask,
    t_network_session_parameter_mask required_posse_session_parameter_mask,
    t_network_session_parameter_mask required_group_session_parameter_mask)
{
    m_manager = manager;
    m_state = state;
    m_handler_flags = *flags;
    m_required_squad_session_parameter_mask = required_squad_session_parameter_mask;
    m_required_posse_session_parameter_mask = required_posse_session_parameter_mask;
    m_required_group_session_parameter_mask = required_group_session_parameter_mask;
    set_status_string("");
    m_manager->register_state_handler(state, this);
}

void c_life_cycle_state_handler::dispose(void)
{
    m_manager->deregister_state_handler(m_state, this);
    m_manager = 0;
}

void c_life_cycle_state_handler::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    generate_event(_event_message, "networking:logic:life-cycle: entering state %s", get_state_string());
    m_enter_time = network_time_get();
    set_status_string("");

    if (network_life_cycle_in_matchmaking() &&
        network_life_cycle_in_target_session(0) &&
        !network_join_is_leaving_or_will_leave_group() &&
        !network_join_is_join_to_squad_in_progress())
    {
        c_life_cycle_state_manager * manager = get_manager();
        c_network_session * target_session = manager->get_target_session();

        if (!target_session->leaving_session())
        {
            generate_event(_event_error, "networking:logic:life-cycle: entering state '%s' with a target session, this is not expected, leaving and disconnecting", get_state_string());
            target_session->leave_session_and_disconnect();
        }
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

void c_life_cycle_state_handler::exit(c_life_cycle_state_handler * to)
{
    generate_event(_event_message, "networking:logic:life-cycle: exiting state %s", get_state_string());
}

void c_life_cycle_state_handler::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
}

t_network_session_parameter_mask c_life_cycle_state_handler::get_required_squad_session_parameter_mask(void) const
{
    return m_required_squad_session_parameter_mask;
}

t_network_session_parameter_mask c_life_cycle_state_handler::get_required_posse_session_parameter_mask(void) const
{
    return m_required_posse_session_parameter_mask;
}

t_network_session_parameter_mask c_life_cycle_state_handler::get_required_group_session_parameter_mask(void) const
{
    return m_required_group_session_parameter_mask;
}

unsigned long c_life_cycle_state_handler::get_enter_time(void) const
{
    return m_enter_time;
}

bool c_life_cycle_state_handler::test_flag(e_life_cycle_state_handler_flags flag) const
{
    return m_handler_flags.test(flag);
}

e_life_cycle_state c_life_cycle_state_handler::get_state(void) const
{
    return m_state;
}

/* ---------- private code */

