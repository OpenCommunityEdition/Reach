#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_ARBITRATION_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_ARBITRATION_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"

/* ---------- constants */

enum e_matchmaking_arbitration_flags
{
    k_matchmaking_arbitration_flags_count = 21
};

/* ---------- definitions */

class c_life_cycle_state_handler_matchmaking_arbitration :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress_out);
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> get_matchmaking_composition_build_flags(void);

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from_handler, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to_handler);
    virtual char const * get_state_string(void)
    {
        return "matchmaking-arbitration";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    c_flags<e_matchmaking_arbitration_flags, unsigned long, k_matchmaking_arbitration_flags_count> m_flags;
    unsigned char m_pad_54[0x1E8 - 0x54];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_ARBITRATION_H__
