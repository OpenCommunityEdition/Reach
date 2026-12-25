#pragma once
#ifndef __LOGIC_MATCHMAKING_SESSION_RATING_H__
#define __LOGIC_MATCHMAKING_SESSION_RATING_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\networking\online\online_constants_xenon.h"

/* ---------- constants */

/* ---------- definitions */

struct s_matchmaking_search_party_preferences;
struct s_matchmaking_session_properties;

/* ---------- prototypes */

extern float network_session_matchmaking_get_session_rating(char const * searcher_name, s_matchmaking_session_properties const * searcher_properties, s_matchmaking_search_party_preferences const * search_preferences, char const * searchee_name, s_matchmaking_session_properties const * searchee_properties);
extern float network_session_matchmaking_get_session_rating_internal(long my_weighted_property_count, s_static_array<s_online_weighted_property, 17> const * my_weighted_properties, long their_weighted_property_count, s_static_array<s_online_weighted_property, 17> const * their_weighted_properties);
extern bool network_session_matchmaking_hopper_property_is_boolean(e_online_property_id property);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_MATCHMAKING_SESSION_RATING_H__

