#pragma once
#ifndef __OBJECT_RECYCLING_H__
#define __OBJECT_RECYCLING_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_recycling_group
{
    unsigned short identifier;
    short member_count;
    long first_member;
    real_point3d world_position;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_RECYCLING_H__

