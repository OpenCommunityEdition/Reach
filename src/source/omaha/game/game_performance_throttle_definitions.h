#pragma once
#ifndef __GAME_PERFORMANCE_THROTTLE_DEFINITIONS_H__
#define __GAME_PERFORMANCE_THROTTLE_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_game_performance_throttle_profile
{
    long maximum_havok_proxy_count;
    long maximum_ragdoll_count;
    long maximum_impact_count;
    long vehicle_suspension_update_frequency;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_PERFORMANCE_THROTTLE_DEFINITIONS_H__

