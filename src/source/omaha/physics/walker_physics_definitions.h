#pragma once
#ifndef __WALKER_PHYSICS_DEFINITIONS_H__
#define __WALKER_PHYSICS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_walker_physics_leg
{
    enum e_leg_side : unsigned long
    {
        _leg_side_left = 0,
        _leg_side_right,
        k_leg_side_count,
    };

    enum e_flags
    {
        _physically_constrained_plant_bit = 0,
        k_flags_count,
    };

    char leg_group;                     // 0x00
    unsigned char leg_side;             // 0x01
    char leg_side_order;                // 0x02
    bool valid;                         // 0x03
    unsigned char m_pad_04[0x14 - 0x04];
    long foot_marker_group_name;        // 0x14
    unsigned char m_pad_18[0x54 - 0x18];
    long flags;                         // 0x54
    vector3d initial_hip_to_foot_offset; // 0x58
    unsigned char m_pad_64[0x70 - 0x64];
    float upper_leg_length;             // 0x70
    float lower_leg_length;             // 0x74
    unsigned char m_pad_78[0x80 - 0x78];
    short runtime_foot_marker_group_index; // 0x80
    short runtime_foot_node_index;      // 0x82
    short runtime_hip_node_index;       // 0x84
    short runtime_knee_node_index;      // 0x86
    real_point3d plant_constraint_position; // 0x88
    unsigned char m_pad_94[0xA0 - 0x94];
};

struct s_walker_physics_definition
{
    unsigned char m_pad_00[0x10];
    s_tag_block legs;                   // 0x10
    unsigned char m_pad_1C[0x28 - 0x1C];
    real_point3d object_space_pivot_position; // 0x28
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WALKER_PHYSICS_DEFINITIONS_H__

