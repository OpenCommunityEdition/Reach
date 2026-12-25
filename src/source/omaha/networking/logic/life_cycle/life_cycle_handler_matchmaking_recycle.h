#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_RECYCLE_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_RECYCLE_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_matchmaking_recycle_flags
{
    _matchmaking_recycle_entered_as_host_bit = 0,
    _matchmaking_recycle_waiting_for_sync_bit = 1,
    _matchmaking_recycle_left_initial_group_bit = 2,
    _matchmaking_recycle_posse_ready_bit = 3,
    _matchmaking_recycle_search_criteria_updated_bit = 4,
    _matchmaking_recycle_waiting_for_posse_start_bit = 5,
    _matchmaking_recycle_group_creation_started_bit = 6,
    _matchmaking_recycle_group_created_bit = 7,
    _matchmaking_recycle_waiting_for_posse_peers_bit = 8,
    k_matchmaking_recycle_flags_count = 9
};

/* ---------- definitions */

struct s_life_cycle_matchmaking_progress;

class c_life_cycle_state_handler_matchmaking_recycle :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void get_progress(s_life_cycle_matchmaking_progress * progress_out);

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void)
    {
        return "matchmaking-recycle";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    bool posse_allowed_to_start_matchmaking(bool log_failure);
    void update_posse_ready(void);
    void update_group_creation(void);
    void create_group_session(void);
    void finish_group_session_creation(void);
    void set_matchmaking_quality_posse_data(void);
    void restart_recycle(void);

    c_flags<e_matchmaking_recycle_flags, unsigned short, k_matchmaking_recycle_flags_count> m_flags; // 0x50
    unsigned long m_waiting_for_posse_start_time; // 0x54
    unsigned long m_waiting_for_sync_start_time; // 0x58
    unsigned long m_group_creation_start_time; // 0x5C
    unsigned long m_waiting_for_posse_peers_start_time; // 0x60
    unsigned long m_bad_nat_toast_time; // 0x64
    c_flags<long, unsigned long, 16> m_group_creation_peer_flags; // 0x68
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_RECYCLE_H__
