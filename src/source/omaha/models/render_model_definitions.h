#pragma once
#ifndef __RENDER_MODEL_DEFINITIONS_H__
#define __RENDER_MODEL_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    RENDER_MODEL_DEFINITION_TAG = 'mode',
    k_render_model_instance_bitfield_bit_count = 128,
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

struct render_model_definition
{
    unsigned char pad0[12];
    s_tag_block regions;                // 0x0C (12)
    unsigned char pad18[4];
    long instance_starting_mesh_index;  // 0x1C (28)
    s_tag_block instance_placements;    // 0x20 (32)
    unsigned char pad2C[28];
    s_tag_block materials;              // 0x48 (72)
    unsigned char pad54[20];
    s_tag_block meshes;                 // 0x68 (104)
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_MODEL_DEFINITIONS_H__
