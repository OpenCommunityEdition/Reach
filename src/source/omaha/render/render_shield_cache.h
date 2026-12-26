#pragma once
#ifndef __RENDER_SHIELD_CACHE_H__
#define __RENDER_SHIELD_CACHE_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_object_cache_message_datum
{
    long object_index;
    real_point3d point;
    short node_index;
    short region_index;

    static s_object_cache_message_datum * get(long index);
};

/* ---------- prototypes */

void shield_render_cache_message_initialize(void);
void shield_render_cache_message_initialize_for_new_map(void);
void shield_render_cache_message_dispose_from_old_map(void);
void shield_render_cache_message_dispose(void);
void shield_render_cache_message_reset(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_SHIELD_CACHE_H__
