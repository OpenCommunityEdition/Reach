#pragma once
#ifndef __LOGIC_MATCHMAKING_SEEKER_H__
#define __LOGIC_MATCHMAKING_SEEKER_H__

/* ---------- headers */

#include "omaha\networking\logic\logic_matchmaking_desirability.h"

/* ---------- constants */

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

/* ---------- definitions */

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

class c_matchmaking_seeker
{
public:
    static void dump_session_query(char const * description, long search_index, long search_count, s_matchmaking_session_search_query const * query);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_SEEKER_H__

