#pragma once
#ifndef __LIFE_CYCLE_COMPONENT_SEARCH_H__
#define __LIFE_CYCLE_COMPONENT_SEARCH_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\logic_matchmaking_seeker.h"
#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

enum e_life_cycle_component_search_update_flags
{
    _life_cycle_component_search_update_expect_local_machine_in_search_results_bit = 0,
    k_life_cycle_component_search_update_flags_count = 1
};

enum e_life_cycle_component_search_flags
{
    _life_cycle_component_search_searching_desired_bit = 0,
    _life_cycle_component_search_searching_bit = 1,
    _life_cycle_component_search_in_desperation_bit = 2,
    _life_cycle_component_search_permitted_to_join_remote_sessions_bit = 3,
    _life_cycle_component_search_joining_remote_session_bit = 4,
    _life_cycle_component_search_waiting_for_leave_to_finish_bit = 5,
    k_life_cycle_component_search_flags_count = 6
};

/* ---------- definitions */

class c_matchmaking_quality;
class c_network_session;

typedef c_flags<e_life_cycle_component_search_update_flags, unsigned char, k_life_cycle_component_search_update_flags_count> t_life_cycle_component_search_update_flags;

class c_life_cycle_component_search
{
public:
    c_life_cycle_component_search(void);
    void start_search(c_matchmaking_quality * matchmaking_quality);
    void stop_search(void);
    void update(
        t_life_cycle_component_search_update_flags update_flags,
        c_network_session * session,
        e_life_cycle_session_type session_type);
    bool searching(void) const;
    bool searching_or_searching_desired(void) const;
    bool searching_in_desperation(void) const;
    unsigned long get_desperation_start_time(void) const;
    unsigned long get_initial_search_start_time(void) const;
    e_matchmaking_search_stage get_session_search_stage(void) const;
    long get_session_search_query_index(void) const;
    c_matchmaking_seeker const * get_seeker(void) const;
    bool is_waiting_for_join_to_complete(void) const;
    void get_search_query_progress(e_matchmaking_search_query_state * query_states_out, s_replicated_life_cycle_matchmaking_query_result * query_results_out, long maximum_query_count) const;

private:
    void clear_state(void);
    void set_matchmaking_quality_join_data(void);

    c_matchmaking_seeker m_seeker; // 0x0
    s_suitable_matchmaking_session m_current_session_join_attempt; // 0x6FF8
    unsigned long m_desperation_start_time; // 0x82E8
    c_flags<e_life_cycle_component_search_flags, unsigned char, k_life_cycle_component_search_flags_count> m_flags; // 0x82EC
    c_matchmaking_quality * m_matchmaking_quality; // 0x82F0
}; // 0x82F4

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_COMPONENT_SEARCH_H__

