#pragma once
#ifndef __ACTOR_MOVING_OBJECTS_H__
#define __ACTOR_MOVING_OBJECTS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_recent_obstacle_flags
{
    _recent_obstacle_successful_bit = 0,
    _recent_obstacle_valid_bit,
    k_recent_obstacle_flag_count
};
typedef c_flags<e_recent_obstacle_flags, unsigned short, k_recent_obstacle_flag_count> c_recent_obstacle_flags;

/* ---------- definitions */

class c_recent_obstacle
{
public:
    long m_object_index;
    short m_ticks;
    c_recent_obstacle_flags m_flags;
};

/* ---------- prototypes */

extern c_recent_obstacle * actor_find_recent_obstacle(long actor_index, long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __ACTOR_MOVING_OBJECTS_H__

