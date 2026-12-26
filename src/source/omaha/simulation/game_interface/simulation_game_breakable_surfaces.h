#ifndef __SIMULATION_GAME_BREAKABLE_SURFACES_H__
#define __SIMULATION_GAME_BREAKABLE_SURFACES_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_simulation_breakable_surface_group_update_flag
{
    _simulation_breakable_surface_group_update_surfaces_bit = 0,
};

/* ---------- definitions */

struct s_simulation_breakable_surface_break_event_data
{
    long structure_bsp_index; // 0x0
    long instanced_geometry_instance_index; // 0x4
    long seed_surface_index; // 0x8
    real_point3d epicenter; // 0xC
    s_location location; // 0x18
    vector3d direction; // 0x1C
};

struct s_simulation_breakable_surface_damage_aoe_event_data
{
    s_location location; // 0x0
    real_point3d epicenter; // 0x4
    float radius; // 0x10
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_BREAKABLE_SURFACES_H__

