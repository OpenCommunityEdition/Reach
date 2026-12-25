#pragma once
#ifndef __LIFE_CYCLE_MATCHMAKING_QUALITY_H__
#define __LIFE_CYCLE_MATCHMAKING_QUALITY_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"

/* ---------- constants */

/* ---------- definitions */

struct s_machine_locality;
struct s_matchmaking_session_properties;
struct s_online_session_search_parameters;

class c_matchmaking_quality
{
public:
    void set_aborted(e_life_cycle_disbanding_reason disbanding_reason);
    void set_role_searching(void);
    void set_role_gathering(void);
    void initialize(bool a1);
    void set_posse_data(
        s_matchmaking_session_properties const * session_properties,
        s_online_session_search_parameters const * search_parameters,
        long locality_count,
        s_machine_locality * localities);
    void set_joined_group_data(
        s_matchmaking_session_properties const * session_properties,
        s_online_session_search_parameters const * search_parameters,
        unsigned long ping_ms,
        float initial_session_score,
        float desirability,
        long tracked_session_count,
        long joinable_session_count);
    bool needs_submission_to_webstats(void) const;
    void submit_to_webstats(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_MATCHMAKING_QUALITY_H__

