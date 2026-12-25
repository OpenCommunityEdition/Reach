#pragma once
#ifndef __STRUCTURE_PHYSICS_DEFINITIONS_H__
#define __STRUCTURE_PHYSICS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_structure_physics_water_debug_triangle
{
    real_point3d points[3];
};

struct s_structure_physics_water_instance
{
    unsigned char m_pad_00[0x04];
    vector3d water_velocity;
    unsigned char m_pad_10[0x24 - 0x10];
    s_tag_block planes;
    s_tag_block debug_triangles;
    real_rectangle3d bounds;
};

struct s_structure_design_physics
{
    unsigned char m_pad_00[0x1C];
    s_tag_block water_mopp_code;
    unsigned char m_pad_28[0x34 - 0x28];
    s_tag_block water_instances;
};

/* ---------- prototypes */

extern void structure_physics_design_fixup(s_structure_design_physics * physics);

/* ---------- globals */

/* ---------- public code */

#endif // __STRUCTURE_PHYSICS_DEFINITIONS_H__

