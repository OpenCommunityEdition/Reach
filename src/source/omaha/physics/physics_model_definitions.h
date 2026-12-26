#ifndef __PHYSICS_MODEL_DEFINITIONS_H__
#define __PHYSICS_MODEL_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\physics\havok_component.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_physics_model_definition_tag = 'phmo',
};

enum e_physics_model_rigid_body_flags
{
    _physics_model_rigid_body_is_expensive_plant_bit_18 = 18,
    _physics_model_rigid_body_is_expensive_plant_bit_19 = 19,
};

enum e_physics_model_constraint_flags
{
    _physics_model_constraint_not_created_automatically_bit = 3,
};

enum e_physics_model_rigid_body_runtime_flags
{
    _physics_model_rigid_body_override_water_bounds_bit = 2,
};

/* ---------- definitions */

class hkReferencedObject;

struct s_physics_model_node_edge_constraint
{
    s_physics_model_constraint_reference reference; // 0x00
    long flags;                         // 0x04
    unsigned char m_pad_08[0x24 - 0x08];
};

struct s_physics_model_node_edge
{
    long runtime_material_type;         // 0x00
    short node_a;                       // 0x04
    short node_b;                       // 0x06
    s_tag_block constraints;            // 0x08
    long node_a_material;               // 0x14
    long node_b_material;               // 0x18
};

struct s_physics_model_rigid_body
{
    union
    {
    unsigned char m_pad_00[0x44];
        struct
        {
            unsigned char m_pad_00_to_size[0x1E];
            unsigned short rigid_body_size; // 0x1E
        };
    };
    real_rectangle3d water_physics_bounds;
    unsigned char m_pad_5C[0xA0 - 0x5C];
    unsigned long flags;
    unsigned char m_pad_A4[0xB2 - 0xA4];
    unsigned short runtime_flags;
    unsigned char m_pad_B4[0xC0 - 0xB4];
};

struct s_physics_model_definition
{
    unsigned char m_pad_00[0x44];
    s_tag_block powered_chains;         // 0x44
    s_tag_block node_edges;             // 0x50
    s_tag_block rigid_bodies;
};

struct s_physics_model_powered_chain
{
    unsigned char m_pad_00[0x0C];
    s_tag_block constraints;            // 0x0C
};

struct s_physics_model_constraint_bodies
{
    long name;                          // 0x00
    short node_index_a;                 // 0x04
    short node_index_b;                 // 0x06
    real_matrix4x3 transform_a;         // 0x08
    real_matrix4x3 transform_b;         // 0x3C
};

/* ---------- prototypes */

extern void update_referenced_object_definition_reference_count_and_user_data(hkReferencedObject * referenced_object);

extern s_physics_model_constraint_bodies const * physics_model_constraint_reference_get_constraint_bodies(s_physics_model_definition * physics_model, s_physics_model_constraint_reference const * constraint_reference);

/* ---------- globals */

/* ---------- public code */

#endif // __PHYSICS_MODEL_DEFINITIONS_H__
