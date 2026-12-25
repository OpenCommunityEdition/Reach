#pragma once
#ifndef __LIFE_CYCLE_HANDLER_IN_MATCH_H__
#define __LIFE_CYCLE_HANDLER_IN_MATCH_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_life_cycle_state_handler_in_match_flags
{
    _life_cycle_state_handler_in_match_map_load_pending_bit = 0,
    k_life_cycle_state_handler_in_match_flags_count = 1
};

/* ---------- definitions */

class c_life_cycle_state_handler_in_match :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    bool is_map_load_pending(void) const
    {
        return m_flags.test(_life_cycle_state_handler_in_match_map_load_pending_bit);
    }

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from_handler, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to_handler);
    virtual char const * get_state_string(void)
    {
        return "in-match";
    }

private:
    bool group_has_required_session_parameters(void);

    c_flags<e_life_cycle_state_handler_in_match_flags, unsigned char, k_life_cycle_state_handler_in_match_flags_count> m_flags; // 0x50
    unsigned __int64 m_match_game_instance; // 0x58
    bool m_handled_simulation_abort; // 0x60
    bool m_handled_sign_out; // 0x61
    unsigned long m_game_termination_timestamp; // 0x64
    unsigned long m_simulation_aborted_timestamp; // 0x68
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_IN_MATCH_H__
