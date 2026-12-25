#pragma once
#ifndef __LOGIC_MATCHMAKING_DESIRABILITY_H__
#define __LOGIC_MATCHMAKING_DESIRABILITY_H__

/* ---------- headers */

#include "omaha\networking\logic\logic_matchmaking_composition.h"

/* ---------- constants */

enum e_matchmaking_search_stage
{
    _matchmaking_search_stage_best = 0,
    _matchmaking_search_stage_acceptible = 1,
    k_matchmaking_search_stage_count,
};

/* ---------- definitions */

struct s_matchmaking_search_party_preferences
{
    e_matchmaking_search_stage search_stage; // 0x0
    long search_stage_query_index; // 0x4
};

struct s_matchmaking_gather_party_properties
{
    s_matchmaking_search_party_preferences search_party_preferences; // 0x0
    s_matchmaking_session_properties session_properties; // 0x8
}; // 0x1DC

struct s_matchmaking_search_party_properties;

/* ---------- prototypes */

extern void network_matchmaking_build_allowed_skill_range(s_matchmaking_session_properties const * session_properties, long desired_skill_range, long * minimum_skill_level_out, long * maximum_skill_level_out);
extern void network_matchmaking_get_skill_bounds_for_prefer_skill(s_matchmaking_session_properties const * session_properties, long * minimum_skill_level_out, long * maximum_skill_level_out);
extern void network_matchmaking_get_latency_for_prefer_good_connection(s_matchmaking_session_properties const * session_properties, long * latency_out);
extern void network_matchmaking_search_party_properties_set_connection_latency(
    bool connection_latency_valid,
    long connection_latency_ms,
    s_matchmaking_search_party_properties * search_party_properties_out);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_DESIRABILITY_H__
