#pragma once
#ifndef __OVERHEAD_MAP_H__
#define __OVERHEAD_MAP_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_output_user_index;

/* ---------- definitions */

struct s_overhead_map_globals
{
    struct s_overhead_map_user
    {
        bool map_toggle; // 0x0
        long map_up_ticks; // 0x4
        float overhead_map_fade; // 0x8
        float sphere_x; // 0xC
        float sphere_v; // 0x10
        bool initialized; // 0x14
        euler_angles2d camera_angles; // 0x18
        float camera_distance; // 0x20
    };

    s_overhead_map_user users[4]; // 0x0
};

/* ---------- prototypes */

extern void overhead_map_initialize(void);
extern void overhead_map_dispose(void);
extern void overhead_map_initialize_for_new_map(void);
extern void overhead_map_dispose_from_old_map(void);
extern void overhead_map_update(void);
extern void overhead_map_render(enum e_output_user_index user_index);

/* ---------- globals */

extern s_overhead_map_globals overhead_map_globals;

/* ---------- public code */

#endif // __OVERHEAD_MAP_H__

