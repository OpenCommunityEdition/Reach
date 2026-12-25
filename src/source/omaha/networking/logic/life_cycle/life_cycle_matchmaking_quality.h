#pragma once
#ifndef __LIFE_CYCLE_MATCHMAKING_QUALITY_H__
#define __LIFE_CYCLE_MATCHMAKING_QUALITY_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_helpers.h"

/* ---------- constants */

/* ---------- definitions */

class c_matchmaking_quality
{
public:
    void set_aborted(e_life_cycle_disbanding_reason disbanding_reason);
    void set_role_searching(void);
    void set_role_gathering(void);
    bool needs_submission_to_webstats(void) const;
    void submit_to_webstats(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_MATCHMAKING_QUALITY_H__

