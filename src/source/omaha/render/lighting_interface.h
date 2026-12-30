#pragma once
#ifndef __LIGHTING_INTERFACE_H__
#define __LIGHTING_INTERFACE_H__

/* ---------- headers */

#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\geometry\geometry_sampling.h"

/* ---------- constants */

enum e_pass;

/* ---------- definitions */

struct render_lighting
{
    real_vector3d shadow_direction;
    s_geometry_sample lightprobe_sample;
    c_dynamic_cubemap_sample cubemap_state;
    long cinematic_sh_light_index;
};

struct render_lighting;
struct s_lightmap_sample;
union vector3d;
union vector4d;
union rgb_color;

class c_lighting_interface
{
public:
    static void clear_cached_states(void);
    static void clear_cache_per_frame(void);
    static bool set_imposter_capturing_light(
        vector3d const * key_light_direction,
        vector3d const * fill_light_direction,
        float key_light_intensity,
        float fill_light_intensity,
        vector4d const * ambient_color);
    static void set_lightmap_sample_constants(s_lightmap_sample const * sample, float scale, bool flag);
    static bool setup_object_lighting_for_pass(render_lighting const * lighting, float alpha, e_pass pass);
    static bool set_simple_directional_light(vector3d const * light_direction, rgb_color const * light_color);
    static void setup_default_lighting(void);
    static long sky_index_at_point(struct s_location * location);
    static void get_lightmap_analytical_light(s_analytical_light * light, long analytical_light_index);
    static bool get_default_sky_lightprobe(s_lightmap_sample * sample);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIGHTING_INTERFACE_H__

