#pragma once
#ifndef __GEOMETRY_SAMPLING_H__
#define __GEOMETRY_SAMPLING_H__

/* ---------- headers */

#include "omaha\render\lightmap_sample.h"

/* ---------- constants */

enum e_geometry_sampler_outcome
{
    _geometry_sampler_outcome_success = 0,
    _geometry_sampler_outcome_temporary_failure,
    _geometry_sampler_outcome_failure,
    _geometry_sampler_outcome_hit_but_failure,
};

/* ---------- definitions */

class c_global_material_type;
struct half_dual_vmf_lightprobe;

struct s_geometry_sample
{
    union
    {
    unsigned char data[0xD4];
        struct
        {
            unsigned char unknown_00_to_C8[0xC8];
            long object_type;
        };
        struct
        {
            unsigned char unknown_00[0x0C];
            s_lightmap_sample lightmap_sample;
        };
        struct
        {
            real_point3d m_sample_point;
            s_dual_vmf_basis m_dual_vmf;
            s_analytical_light m_analytical_light;
            s_analytical_light m_directional_analytical_light;
            s_analytical_light m_secondary_analytical_light;
            rgb_color m_diffuse;
            vector3d m_normal;
            unsigned char m_pad_C4[8];
            float m_wetness;
            float m_wetness_interpolated;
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

    static void convert_half_dual_vmf_to_lighting_sample(
        half_dual_vmf_lightprobe const * probe,
        s_geometry_sample * sample);
    static e_geometry_sampler_outcome sample_air_probes(
        real_point3d const * position,
        s_geometry_sample * sample,
        float maximum_distance,
        float * out_closest_probe_distance);
    static e_geometry_sampler_outcome sample_one_air_probe(
        real_point3d const * position,
        long air_probe_index,
        s_geometry_sample * sample);
    static e_geometry_sampler_outcome sample(
        real_point3d const & position,
        vector3d const & direction,
        long vector_index,
        bool flag0,
        long ignore_object_index,
        bool flag1,
        bool flag2,
        float * out_distance,
        s_geometry_sample & out_sample);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GEOMETRY_SAMPLING_H__

