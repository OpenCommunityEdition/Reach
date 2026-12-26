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

extern void postprocess_garbage_collection_globals(long game_globals_tag_index);

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_RECYCLING_H__

