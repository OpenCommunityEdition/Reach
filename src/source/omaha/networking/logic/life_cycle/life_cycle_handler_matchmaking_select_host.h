#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_SELECT_HOST_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_SELECT_HOST_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"
#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

enum e_matchmaking_select_host_flags
{
    _matchmaking_select_host_flag_0 = 0,
    _matchmaking_select_host_done_picking_bit = 1,
    k_matchmaking_select_host_flags_count = 2
};

/* ---------- definitions */

class c_life_cycle_state_handler_matchmaking_select_host :
    public c_life_cycle_state_handler
{
public:
    c_life_cycle_state_handler_matchmaking_select_host(void);
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress_out);

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void);
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    void update_progress(void);

    c_flags<e_matchmaking_select_host_flags, unsigned char, k_matchmaking_select_host_flags_count> m_flags; // 0x050
    unsigned long m_select_host_start_time; // 0x054
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_SELECT_HOST_H__

