#pragma once
#ifndef __LIGHTMAP_SAMPLE_H__
#define __LIGHTMAP_SAMPLE_H__

/* ---------- headers */

#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_vmf_light
{
    void clear(void);

    vector3d direction;
    float analytical_mask;
    rgb_color color;
    float normalized_bandwidth;
};

struct s_dual_vmf_basis
{
    void clear(void);
    bool has_analytical_light_contribution(void);

    s_vmf_light lights[2];
};

struct s_analytical_light
{
    void clear(void);
    void convert_point_light_to_directional_light(real_point3d const * point, s_analytical_light * light) const;

    union
    {
        vector3d direction;
        real_point3d position;
    };
    rgb_color color;
    bool is_directional_light;
    union
    {
    long unique_id;
        long analytical_light_index;
    };
};

struct s_lightmap_sample
{
    void clear(void);
    float get_intensity(bool include_analytical_light) const;
    void get_bright_direction(vector3d * direction) const;
    void get_bright_color(rgb_color * color) const;
    void get_dark_color(rgb_color * color) const;
    void convert_to_ambient(rgb_color * color, bool include_analytical_light) const;
    void adjust_contrast(float maximum_contrast, bool include_analytical_light);
    void convert_to_sh(float * red, float * green, float * blue, bool include_analytical_light) const;
    void calculate_shadow_direction(vector3d * direction) const;
    void calculate_color_in_direction(vector3d const * direction, rgb_color * color) const;
    float construct_analytical_light_from_dualvmf(s_analytical_light * light) const;

    s_dual_vmf_basis m_dual_vmf;
    s_analytical_light m_analytical_light;
    s_analytical_light m_directional_analytical_light;
    s_analytical_light m_secondary_analytical_light;
};

struct s_geometry_sample;
struct s_object_lighting_source_info;

/* ---------- prototypes */

extern long lights_sky_lighting_at_point_new(
    real_point3d const * point,
    s_geometry_sample * sample,
    s_object_lighting_source_info * source_info);

extern float decompressed_normalized_bandwidth(float y);
extern void eval_vmf(float k, float CZH[3]);
extern float coth(float k);
extern long build_max_light_unique_id(long bsp_index, long light_instance_index);
extern void decode_max_light_unique_id(long * bsp_index, long * light_instance_index, long unique_id);

/* ---------- globals */

/* ---------- public code */

#endif // __LIGHTMAP_SAMPLE_H__

