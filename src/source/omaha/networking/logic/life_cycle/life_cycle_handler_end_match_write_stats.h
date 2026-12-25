#pragma once
#ifndef __LIFE_CYCLE_HANDLER_END_MATCH_WRITE_STATS_H__
#define __LIFE_CYCLE_HANDLER_END_MATCH_WRITE_STATS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_end_match_write_stats_flags
{
    _end_match_write_stats_write_initiated_bit = 0,
    _end_match_write_stats_write_completed_bit = 1,
    _end_match_write_stats_write_blocked_bit = 2,
    _end_match_write_stats_arena_upload_initiated_bit = 3,
    _end_match_write_stats_arena_upload_completed_bit = 4,
    _end_match_write_stats_end_session_initiated_bit = 5,
    _end_match_write_stats_end_session_completed_bit = 6,
    _end_match_write_stats_data_mine_upload_initiated_bit = 7,
    _end_match_write_stats_data_mine_upload_completed_bit = 8,
    _end_match_write_stats_webstats_submitted_bit = 9,
    _end_match_write_stats_initiated_bit = 10,
    _end_match_write_stats_suppressed_bit = 11,
    _end_match_write_stats_completed_bit = 12,
    k_end_match_write_stats_flags_count = 13
};

/* ---------- definitions */

class c_game_results;

class c_life_cycle_state_handler_end_match_write_stats :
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
        return "end-match-write-stats";
    }

private:
    void update_write_stats(void);
    void update_arena_stats_submission(void);
    void update_session_end(void);
    bool game_results_ready_for_stats_write(void);
    void stats_write_mark_complete(void);
    void update_submit_webstats(void);
    void update_data_mine_upload(void);
    void write_waypoint_stats(c_game_results const * game_results);

    c_flags<e_end_match_write_stats_flags, unsigned short, k_end_match_write_stats_flags_count> m_flags; // 0x50
    unsigned long m_end_match_write_stats_start_time; // 0x54
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_END_MATCH_WRITE_STATS_H__
