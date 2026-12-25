#pragma once
#ifndef __NETWORK_WHITELIST_H__
#define __NETWORK_WHITELIST_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_whitelist_state
{
    _whitelist_state_6 = 6
};

enum e_restricted_activity
{
    _restricted_activity_0 = 0,
    _restricted_activity_1 = 1,
    _restricted_activity_2 = 2,
    k_restricted_activity_count = 3
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool network_whitelist_initialize(void);
extern void network_whitelist_dispose(void);
extern void network_whitelist_update(void);
extern e_whitelist_state network_whitelist_get_state(void);
extern bool network_whitelist_are_activities_permitted(c_flags<e_restricted_activity, unsigned char, k_restricted_activity_count> activities);
extern c_flags<e_restricted_activity, unsigned char, k_restricted_activity_count> network_whitelist_get_permitted_activities(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_WHITELIST_H__

