#ifndef __LIFE_CYCLE_STATE_HANDLER_H__
#define __LIFE_CYCLE_STATE_HANDLER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_state_handler.h"

/* ---------- constants */

enum e_life_cycle_state_handler_flags
{
    _life_cycle_state_handler_requires_squad_session_bit = 0,
    _life_cycle_state_handler_requires_group_session_bit = 1,
    _life_cycle_state_handler_allows_group_session_bit = 2,
    _life_cycle_state_handler_group_session_disconnect_leaves_squad_bit = 3,
    _life_cycle_state_handler_group_session_disconnect_recreates_group_bit = 4,
    _life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit = 5,
    k_life_cycle_state_handler_flags_count = 6
};

enum e_life_cycle_state_transition_type
{
    _life_cycle_state_transition_unhandled = 0,
    _life_cycle_state_transition_unchanged = 1,
    _life_cycle_state_transition_change_requested = 2,
    k_life_cycle_state_transition_type_count = 3
};

/* ---------- definitions */

class c_life_cycle_state_manager;

typedef c_flags<e_life_cycle_state_handler_flags, unsigned char, k_life_cycle_state_handler_flags_count> c_life_cycle_state_handler_flags;

class c_life_cycle_state_handler
{
public:
    void dispose(void);

    virtual void update(void) = 0;
    virtual e_life_cycle_state_transition_type update_for_state_transition(long a1) = 0;
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void) = 0;
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

    t_network_session_parameter_mask get_required_squad_session_parameter_mask(void) const;
    t_network_session_parameter_mask get_required_posse_session_parameter_mask(void) const;
    t_network_session_parameter_mask get_required_group_session_parameter_mask(void) const;
    unsigned long get_enter_time(void) const;
    bool test_flag(e_life_cycle_state_handler_flags flag) const;
    e_life_cycle_state get_state(void) const;

    void set_status_string(char const * status_string)
    {
        m_status_string.set(status_string);
    }
    char const * get_status_string(void) const
    {
        return m_status_string.get_string();
    }

protected:
    void initialize(
        c_life_cycle_state_manager * manager,
        e_life_cycle_state state,
        c_life_cycle_state_handler_flags const * flags,
        t_network_session_parameter_mask required_squad_session_parameter_mask,
        t_network_session_parameter_mask required_posse_session_parameter_mask,
        t_network_session_parameter_mask required_group_session_parameter_mask);
    c_life_cycle_state_manager * get_manager(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(84, m_manager!=NULL);
        return m_manager;
    }

    e_life_cycle_state m_state;
    unsigned long m_enter_time;
    c_static_string<32> m_status_string;

private:
    c_life_cycle_state_manager * m_manager;
    c_life_cycle_state_handler_flags m_handler_flags;
    t_network_session_parameter_mask m_required_squad_session_parameter_mask;
    t_network_session_parameter_mask m_required_posse_session_parameter_mask;
    t_network_session_parameter_mask m_required_group_session_parameter_mask;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __LIFE_CYCLE_STATE_HANDLER_H__

