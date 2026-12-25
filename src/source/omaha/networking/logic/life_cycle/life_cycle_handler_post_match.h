#pragma once
#ifndef __LIFE_CYCLE_HANDLER_POST_MATCH_H__
#define __LIFE_CYCLE_HANDLER_POST_MATCH_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_life_cycle_post_match_flags
{
    _life_cycle_post_match_in_main_menu_bit = 0,
    _life_cycle_post_match_timer_countdown_bit = 1,
    _life_cycle_post_match_refreshed_stats_bit = 2,
    _life_cycle_post_match_ready_for_matchmaking_recycle_bit = 3,
    _life_cycle_post_match_ready_for_next_match_bit = 4,
    _life_cycle_post_match_waiting_for_stats_replication_bit = 5,
    k_life_cycle_post_match_flags_count = 6
};

/* ---------- definitions */

struct s_life_cycle_matchmaking_progress;
struct s_replicated_life_cycle_progress_post_match;

class c_life_cycle_state_handler_post_match :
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
        return "post-match";
    }
    virtual void handle_missing_required_session_parameter(e_life_cycle_session_type session_type);

private:
    void update_group_host(void);
    void update_posse_host(void);
    void get_state_from_progress(s_replicated_life_cycle_progress_post_match * progress_out);
    void update_progress(s_replicated_life_cycle_progress_post_match const * progress_in);
    bool posse_host_ready_for_matchmaking_recycle(void);
    void update_leader_idle_controllers(void);

    c_flags<e_life_cycle_post_match_flags, unsigned short, k_life_cycle_post_match_flags_count> m_flags; // 0x50
    unsigned long m_countdown_seconds_timer; // 0x54
    unsigned long m_waiting_for_stats_replication_timer; // 0x58
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_POST_MATCH_H__
