#pragma once
#ifndef __LIFE_CYCLE_HANDLER_MATCHMAKING_PREPARE_REMATCH_H__
#define __LIFE_CYCLE_HANDLER_MATCHMAKING_PREPARE_REMATCH_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_end_match_prepare_rematch_flags
{
    _end_match_prepare_rematch_is_rematch_host_bit = 0,
    _end_match_prepare_rematch_join_initiated_bit = 1,
    _end_match_prepare_rematch_host_invalid_bit = 2,
    _end_match_prepare_rematch_join_in_progress_bit = 3,
    _end_match_prepare_rematch_leaving_posse_bit = 4,
    k_end_match_prepare_rematch_flags_count = 5
};

/* ---------- definitions */

typedef c_flags<e_end_match_prepare_rematch_flags, unsigned char, k_end_match_prepare_rematch_flags_count> c_end_match_prepare_rematch_flags;

class c_life_cycle_state_handler_end_match_prepare_rematch :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void)
    {
        return "end-match-prepare-rematch";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    void update_group_host(void);
    void update_posse_host(void);
    long get_player_rematch_team_index(long player_index);
    long get_peer_rematch_team_index(long peer_index);

    c_end_match_prepare_rematch_flags m_flags; // 0x50
    unsigned long m_join_data_request_time; // 0x54
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_MATCHMAKING_PREPARE_REMATCH_H__
