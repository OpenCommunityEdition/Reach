#pragma once
#ifndef __GEOMETRY_SAMPLING_H__
#define __GEOMETRY_SAMPLING_H__

/* ---------- headers */

#include "omaha\render\lightmap_sample.h"

/* ---------- constants */

/* ---------- definitions */

class c_global_material_type;

struct s_geometry_sample
{
    union
    {
    unsigned char data[0xD4];
        struct
        {
            unsigned char unknown_00[0x0C];
            s_lightmap_sample lightmap_sample;
        };
    };
};

struct s_geometry_test_result
{
    s_geometry_test_result(void);
    unsigned char unknown_00[0x18];
    real_point2d uv;
    unsigned char unknown_20[0x170 - 0x20];
};

class c_geometry_sampler
{
public:
    static s_geometry_sample m_default_lightprobe_sample;
    static bool geometry_test_collision_result(long structure_bsp_index, long object_index, long instanced_geometry_index, long surface_index, real_point3d const * position, bool force, bool in_editor, bool & early_out, s_geometry_test_result & result);
    static float sample_wetness_deterministic(long structure_bsp_index, long instanced_geometry_index, long surface_index, real_point3d const * position, c_global_material_type material_type);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GEOMETRY_SAMPLING_H__

