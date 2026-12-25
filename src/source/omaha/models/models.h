#pragma once
#ifndef __MODELS_H__
#define __MODELS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- definitions */

struct render_model_definition;
struct object_region_information;

struct s_model_customization_region_permutation
{
    long region;
    long permutation;
};

struct s_model_permutation_possibility
{
    long region_permutation_index;
    long variant_permutation_index;
    long state;
    long state_property_flags;
    float probability;
};

struct s_model_definition
{
    s_tag_reference render_model;       // index at 0x0C
    s_tag_reference collision_model;    // index at 0x1C
    s_tag_reference animation;          // index at 0x2C
    s_tag_reference physics_model;      // index at 0x3C
    unsigned char pad40[0x44];
    s_tag_block variants;               // 0x84 (132)
    unsigned char pad90[0x0C];
    s_tag_block instance_groups;        // 0x9C (156)
    unsigned char padA8[0x78];
    s_tag_block runtime_regions;        // 0x120 (288)
    s_tag_block runtime_nodes;          // 0x12C (300)
    unsigned char pad138[0x2C];
    c_big_flags_typed_no_init<long, 256> active_nodes; // 0x164 (356)
};

struct s_model_node
{
    long name;                          // 0x00
    short parent_node_index;            // 0x04
    short first_child_node_index;       // 0x06
    short next_sibling_node_index;      // 0x08
    unsigned char padA[0x52];
};

/* ---------- prototypes */

extern render_model_definition * model_get_render_model(long model_index);
extern void model_adjust_node_matrices_children_recursive(render_model_definition const * render_model, real_matrix4x3 const * change_matrix, long node_index, long node_matrices_count, real_matrix4x3 * node_matrices);

#endif // __MODELS_H__
