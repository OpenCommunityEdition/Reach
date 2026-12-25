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
    long hip_node_a_name;               // 0x04
    long hip_node_b_name;               // 0x08
    long knee_node_a_name;              // 0x0C
    long knee_node_b_name;              // 0x10
    long foot_marker_group_name;        // 0x14
    unsigned char m_pad_18[0x54 - 0x18];
    long flags;                         // 0x54
    vector3d initial_hip_to_foot_offset; // 0x58
    vector3d initial_hip_position;      // 0x64
    float upper_leg_length;             // 0x70
    float lower_leg_length;             // 0x74
    short runtime_hip_node_a_index;     // 0x78
    short runtime_hip_node_b_index;     // 0x7A
    short runtime_knee_node_a_index;    // 0x7C
    short runtime_knee_node_b_index;    // 0x7E
    short runtime_foot_marker_group_index; // 0x80
    short runtime_foot_node_index;      // 0x82
    short runtime_hip_node_index;       // 0x84
    short runtime_knee_node_index;      // 0x86
    real_point3d plant_constraint_position; // 0x88
    unsigned char m_pad_94[0xA0 - 0x94];
};

struct s_walker_physics_definition
{
    vector3d maximum_leg_motion;        // 0x00
    float maximum_turn;                 // 0x0C
    s_tag_block legs;                   // 0x10
    float leg_apex_fraction;            // 0x1C
    unsigned char m_pad_20[0x28 - 0x20];
    real_point3d object_space_pivot_position; // 0x28
};

struct s_defalt_node_transforms
{
    real_orientation orientation;       // 0x00
    real_matrix4x3 local_matrix;        // 0x20
    real_matrix4x3 world_matrix;        // 0x54
};

/* ---------- prototypes */

extern void walker_physics_definition_struct_postprocess(s_walker_physics_definition * walker_physics, bool for_editor, long tag_index);
extern void walker_physics_definition_leg_block_postprocess(s_walker_physics_leg * leg, long tag_index, bool for_editor);
extern void walker_physics_build_default_matrices(long render_model_index, long maximum_transform_count, s_defalt_node_transforms * transforms, long node_index);

/* ---------- globals */

/* ---------- public code */

#endif // __WALKER_PHYSICS_DEFINITIONS_H__

