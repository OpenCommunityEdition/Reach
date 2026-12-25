#pragma once
#ifndef __LOGIC_MATCHMAKING_SEEKER_H__
#define __LOGIC_MATCHMAKING_SEEKER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_matchmaking_desirability.h"
#include "omaha\networking\logic\logic_session_tracker.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\online\online_session_search_xenon.h"

/* ---------- constants */

enum e_matchmaking_seeker_flags
{
    _matchmaking_seeker_search_in_progress_bit = 0,
    _matchmaking_seeker_search_failed_bit = 6,
    _matchmaking_seeker_search_in_desperation_bit = 7,
    k_matchmaking_seeker_flags_count = 8
};

enum e_matchmaking_session_search_query_flags
{
    _matchmaking_session_search_query_big_party_bit = 0,
    _matchmaking_session_search_query_team_matching_bit = 1,
    _matchmaking_session_search_query_average_skill_excluded_bit = 2,
    _matchmaking_session_search_query_average_mu_excluded_bit = 3,
    _matchmaking_session_search_query_language_excluded_bit = 4,
    _matchmaking_session_search_query_locality_excluded_bit = 5,
    _matchmaking_session_search_query_connection_threshold_excluded_bit = 6,
    k_matchmaking_session_search_query_flags_count = 7,
};

enum e_matchmaking_search_query_state
{
    _matchmaking_search_query_state_none = 0,
    k_matchmaking_search_query_state_count
};

/* ---------- definitions */

class c_matchmaking_quality;
struct s_replicated_life_cycle_matchmaking_query_result;

struct s_suitable_matchmaking_session
{
    s_network_session_tracker_session_data tracked_session_data; // 0x0
}; // 0x12F0

struct s_matchmaking_session_search_status
{
    long session_count; // 0x0
    unsigned long start_timestamp; // 0x4
    unsigned char m_pad_08[0x1C - 0x08];
    long tracked_session_count; // 0x1C
    unsigned char m_pad_20[0xBC - 0x20];
}; // 0xBC

typedef c_flags<e_matchmaking_session_search_query_flags, unsigned short, k_matchmaking_session_search_query_flags_count> t_matchmaking_session_search_query_flags;

struct s_matchmaking_session_search_query
{
    e_matchmaking_search_stage stage; // 0x0
    long stage_round; // 0x4
    unsigned short hopper_identifier; // 0x8
    long min_skill_level; // 0xC
    long max_skill_level; // 0x10
    s_static_array<long, 16> party_sizes; // 0x14
    e_online_nat_type nat_type; // 0x54
    long min_average_skill_level; // 0x58
    long max_average_skill_level; // 0x5C
    float average_mu_min; // 0x60
    float average_mu_max; // 0x64
    e_language language; // 0x68
    long connection_threshold_ms; // 0x6C
    s_machine_locality min_locality; // 0x70
    s_machine_locality max_locality; // 0x7C
    s_matchmaking_session_weighted_properties weighted_properties; // 0x88
    t_matchmaking_preference_flags search_preference; // 0x154
    t_matchmaking_session_search_query_flags query_flags; // 0x156
}; // 0x158

struct s_matchmaking_session_search
{
    s_matchmaking_session_search_status status; // 0x0
    s_matchmaking_session_search_query query; // 0xBC
    unsigned char m_pad_214[4];
    s_online_session_search_parameters online_query; // 0x218
}; // 0x6D8

class c_matchmaking_seeker
{
public:
    static void dump_session_query(char const * description, long search_index, long search_count, s_matchmaking_session_search_query const * query);
    void update(void);
    void search_begin(s_matchmaking_session_properties const * session_properties, c_matchmaking_quality * matchmaking_quality);
    void search_end(void);
    void search_clear_outstanding_and_move_on(void);
    void notify_session_join_failed(s_suitable_matchmaking_session const * session, e_life_cycle_join_result join_result);
    bool get_session_to_join(s_suitable_matchmaking_session * session_out);
    void set_session_properties(s_matchmaking_session_properties const * session_properties);
    void set_local_machine_expected_in_search_results(bool expected);
    bool search_in_progress(void) const;
    unsigned long get_initial_search_start_time(void) const;
    unsigned long get_current_search_start_time(void) const;
    e_matchmaking_search_stage get_session_search_stage(void) const;
    long get_session_search_query_index(void) const;
    bool is_session_search_in_desperation(void) const;
    long get_current_sessions_joinable_count(void) const;
    long current_search_get_tracked_session_count(void) const;
    bool current_search_has_pending_or_outstanding_qoses(void) const;
    s_matchmaking_session_properties const * get_current_session_properties(void) const;
    void get_search_query_progress(e_matchmaking_search_query_state * query_states_out, s_replicated_life_cycle_matchmaking_query_result * query_results_out, long maximum_query_count, long joining_query_index) const;
    void dump_active_sessions_to_log(void) const;

private:
    c_flags<e_matchmaking_seeker_flags, unsigned short, k_matchmaking_seeker_flags_count> m_flags; // 0x0
    unsigned char m_pad_0002[0x08 - 0x02];
    long m_current_session_search_index; // 0x8
    long m_session_search_query_index; // 0xC
    e_matchmaking_search_stage m_search_stage; // 0x10
    unsigned char m_pad_0014[0x2C - 0x14];
    unsigned long m_search_start_time; // 0x2C
    unsigned char m_pad_0030[0x38 - 0x30];
    s_static_array<s_matchmaking_session_search, 16> m_session_searches; // 0x38
    unsigned char m_pad_6DB8[0x6E1C - 0x6DB8];
    s_matchmaking_session_properties m_session_properties; // 0x6E1C
    unsigned char m_pad_6FF0[8];
}; // 0x6FF8

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_SEEKER_H__

