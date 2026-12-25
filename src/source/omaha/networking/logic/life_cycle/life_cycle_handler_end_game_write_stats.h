#pragma once
#ifndef __LIFE_CYCLE_HANDLER_END_GAME_WRITE_STATS_H__
#define __LIFE_CYCLE_HANDLER_END_GAME_WRITE_STATS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_end_game_write_stats_flags
{
    _end_game_write_stats_session_start_initiated_bit = 0,
    _end_game_write_stats_session_start_completed_bit = 1,
    _end_game_write_stats_session_end_initiated_bit = 2,
    _end_game_write_stats_session_end_completed_bit = 3,
    _end_game_write_stats_data_mine_upload_initiated_bit = 4,
    _end_game_write_stats_data_mine_upload_completed_bit = 5,
    _end_game_write_stats_webstats_submitted_bit = 6,
    _end_game_write_stats_bypassed_bit = 9,
    _end_game_write_stats_completed_bit = 10,
    k_end_game_write_stats_flags_count = 11
};

/* ---------- definitions */

class c_life_cycle_state_handler_end_game_write_stats :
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
        return "end-game-write-stats";
    }

private:
    void stats_write_mark_complete(void);
    void update_session_start(void);
    void update_session_end(void);
    void update_submit_webstats(void);
    void update_data_mine_upload(void);

    unsigned long m_end_game_write_stats_start_time; // 0x50
    c_flags<e_end_game_write_stats_flags, unsigned short, k_end_game_write_stats_flags_count> m_flags; // 0x54
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_END_GAME_WRITE_STATS_H__
