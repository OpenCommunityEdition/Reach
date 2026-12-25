#pragma once
#ifndef __RENDER_MODEL_DEFINITIONS_H__
#define __RENDER_MODEL_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    RENDER_MODEL_DEFINITION_TAG = 'mode',
    k_render_model_instance_bitfield_bit_count = 128,
    k_render_model_instance_bitfield_dword_count = 4,
    MAXIMUM_NODES_PER_MODEL = 255,
    MAXIMUM_REGIONS_PER_MODEL = 16,
};

/* ---------- definitions */

struct s_render_geometry_part
{
    short material_index;               // 0x00
    unsigned char pad2[22];
};

struct s_render_geometry_subpart
{
    unsigned char pad0[8];
    unsigned short part_index;          // 0x08
    unsigned char padA[6];
};

struct s_render_geometry_mesh
{
    s_tag_block parts;                  // 0x00
    s_tag_block subparts;               // 0x0C (12)
    unsigned char pad18[68];
};

struct render_model_permutation
{
    long name;                          // 0x00
    short mesh_index;                   // 0x04
    unsigned short mesh_count;          // 0x06
    unsigned long instance_flags[4];    // 0x08
};

struct render_model_region
{
    long name;                          // 0x00
    s_tag_block permutations;           // 0x04
};

struct render_model_node
{
    long name;                          // 0x00
    short parent_node_index;            // 0x04
    short first_child_node_index;       // 0x06
    short next_sibling_node_index;      // 0x08
    unsigned char padA[2];              // 0x0A
    real_point3d default_translation;   // 0x0C
    real32_quaternion default_rotation; // 0x18
    real_matrix4x3 default_inverse_matrix; // 0x28
    unsigned char pad5C[4];             // 0x5C
};

struct render_model_marker
{
    char region_index;                  // 0x00
    char permutation_index;             // 0x01
    unsigned char node_index;           // 0x02
    unsigned char flags;                // 0x03
    real_point3d translation;           // 0x04
    real32_quaternion rotation;         // 0x10
    float scale;                        // 0x20
    vector3d direction;                 // 0x24
};

struct render_model_marker_group
{
    long name;                          // 0x00
    s_tag_block markers;                // 0x04
};

struct render_model_definition
{
    unsigned char pad0[12];
    s_tag_block regions;                // 0x0C (12)
    unsigned char pad18[4];
    long instance_starting_mesh_index;  // 0x1C (28)
    s_tag_block instance_placements;    // 0x20 (32)
    unsigned char pad2C[4];
    s_tag_block nodes;                  // 0x30 (48)
    s_tag_block marker_groups;          // 0x3C (60)
    s_tag_block materials;              // 0x48 (72)
    unsigned char pad54[20];
    s_tag_block meshes;                 // 0x68 (104)
    unsigned char pad74[0x1D8];
    s_tag_block default_node_orientations; // 0x24C (588)
};

/* ---------- prototypes */

extern void render_model_definition_get_node_orientation(render_model_definition const * render_model, short node_index, real_orientation * orientation);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_MODEL_DEFINITIONS_H__
