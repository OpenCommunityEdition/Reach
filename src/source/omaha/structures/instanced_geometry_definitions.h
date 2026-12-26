#pragma once
#ifndef __INSTANCED_GEOMETRY_DEFINITIONS_H__
#define __INSTANCED_GEOMETRY_DEFINITIONS_H__

/* ---------- headers */

#include <math.h>
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

enum e_structure_instanced_geometry_instance_flags
{
    _structure_instanced_geometry_instance_unknown0_bit = 0,
    _structure_instanced_geometry_instance_render_only_bit,
};

/* ---------- definitions */

struct structure_instanced_geometry_instance
{
    unsigned char unknown_00[0x34];
    short definition_index;
    unsigned short flags;
    union
    {
    unsigned char unknown_38[0x3C - 0x38];
        struct
        {
            unsigned short mesh_index;
            short compression_index;
        };
    };
    c_big_flags_typed_no_init<long, 128> seam_flags;
    real_rectangle3d bounds;
    real_point3d bounding_sphere_center;
    float bounding_sphere_radius;
    unsigned char unknown_74[0xA0 - 0x74];
};

struct structure_instanced_geometry_definition
{
    union
    {
    unsigned char unknown_00[0x144];
        struct
        {
            unsigned char collision_data[0xE0];
            s_tag_block render_bsp;             // 0xE0
            unsigned char unknown_EC[0x140 - 0xEC];
            unsigned short mesh_index;          // 0x140
            short compression_index;
        };
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INSTANCED_GEOMETRY_DEFINITIONS_H__

