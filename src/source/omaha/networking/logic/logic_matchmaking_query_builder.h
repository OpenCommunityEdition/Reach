#pragma once
#ifndef __LOGIC_MATCHMAKING_QUERY_BUILDER_H__
#define __LOGIC_MATCHMAKING_QUERY_BUILDER_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\logic_matchmaking_seeker.h"
#include "omaha\networking\online\online_session_search_xenon.h"

/* ---------- constants */

enum e_session_search_query_builder_flags
{
    _session_search_query_builder_synchronous_networking_bit = 0,
    k_session_search_query_builder_flags_count = 1,
};

/* ---------- definitions */

typedef c_flags<e_session_search_query_builder_flags, unsigned char, k_session_search_query_builder_flags_count> t_session_search_query_builder_flags;

/* ---------- prototypes */

extern void network_build_session_search_query(t_session_search_query_builder_flags query_flags, s_matchmaking_search_party_preferences const * search_preferences, e_online_context_value game_mode, e_online_context_value game_type, s_matchmaking_session_properties const * session_properties, s_matchmaking_session_search_query * query_out, s_online_session_search_parameters * online_query_out, bool * final_query_out);
extern void network_build_session_search_parameters_from_session_properties(t_session_search_query_builder_flags query_flags, char const * description, s_matchmaking_session_properties const * session_properties, s_matchmaking_search_party_preferences const * search_preferences, e_online_context_value game_mode, e_online_context_value game_type, s_online_session_search_parameters * online_query_out);
extern void network_build_session_search_parameters_from_session_properties_simple(s_matchmaking_session_properties const * session_properties, s_matchmaking_search_party_preferences const * search_preferences, s_online_session_search_parameters * online_query_out);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_QUERY_BUILDER_H__

