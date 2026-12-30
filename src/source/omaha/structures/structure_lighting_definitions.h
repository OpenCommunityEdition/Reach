#pragma once
#ifndef __STRUCTURE_LIGHTING_DEFINITIONS_H__
#define __STRUCTURE_LIGHTING_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_structure_lighting_generic_light_type
{
    _structure_lighting_generic_light_type_point = 0u,
    _structure_lighting_generic_light_type_spot = 1u,
    _structure_lighting_generic_light_type_directional = 2u,
};

/* ---------- definitions */

struct scenario;

struct s_structure_lighting_generic_light_definition
{
    unsigned short type;                // 0x00
    unsigned char pad02[6];             // 0x02
    rgb_color color;                    // 0x08
    float intensity;                    // 0x14
    unsigned char pad18[4];             // 0x18
    float field_of_view;                // 0x1C
    unsigned char pad20[0x34 - 0x20];   // 0x20
    float near_clip_distance;           // 0x34
    unsigned char pad38[0x50 - 0x38];   // 0x38
};

struct s_structure_lighting_generic_light_instance
{
    long definition_index;              // 0x00
    unsigned char pad04[4];             // 0x04
    vector3d position;                  // 0x08
    vector3d forward;                   // 0x14
    vector3d up;                        // 0x20
    unsigned char pad2C[0x64 - 0x2C];   // 0x2C
    s_tag_reference gel_bitmap;         // 0x64 (index at 0x70)
    unsigned char pad74[0x84 - 0x74];   // 0x74
};

struct s_structure_lighting_info
{
    unsigned char pad00[4];             // 0x00
    s_tag_block generic_light_definitions; // 0x04
    s_tag_block generic_light_instances;   // 0x10
};

/* ---------- prototypes */

extern void decode_max_light_unique_id(long * out_bsp_index, long * out_light_index, long unique_id);
extern s_structure_lighting_info * scenario_structure_lighting_info_get(scenario const * scenario_ptr, long bsp_index);

/* ---------- globals */

/* ---------- public code */

#endif // __STRUCTURE_LIGHTING_DEFINITIONS_H__

