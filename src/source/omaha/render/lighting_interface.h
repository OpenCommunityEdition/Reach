#pragma once
#ifndef __LIGHTING_INTERFACE_H__
#define __LIGHTING_INTERFACE_H__

/* ---------- headers */

#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\geometry\geometry_sampling.h"

/* ---------- constants */

enum e_pass;

enum
{
    k_maximum_cached_lights = 10,
};

#define NOT_AN_UBER_LIGHT_ID        0
#define INVALID_UBER_LIGHT_ID       0xFFABCD00u
#define SKY_UBER_LIGHT_ID           0xFFBEEF00u
#define FAKED_OBJECT_UBER_LIGHT_ID  0xFFCAFE00u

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

struct s_location;

struct analytical_light_constants
{
    vector4d direction_and_cone;        // 0x00
    vector4d color_and_falloff;         // 0x10
    vector4d gel_projection[3];         // 0x20
    long uber_light_index;              // 0x50
    int is_directional_light;           // 0x54
    int has_gel_texture;                // 0x58
};

struct cached_analytical_lights
{
    long uber_light_index;              // 0x00
    long use_count;                     // 0x04
    analytical_light_constants constants; // 0x08
};

class c_lighting_interface
{
public:
    static void setup_structure_bounce_lighting_for_pass(e_pass pass);
    static void setup_structure_lighting_for_pass(e_pass pass, long analytical_light_index, bool set_sky_vmf);
    static void set_lightmap_vmf_constants(s_dual_vmf_basis const * vmf, float scale);
    static bool convert_light_for_object_lighting(s_analytical_light * out_light, long uber_light_index, s_analytical_light const * directional_light);
    static void set_lightmap_analytical_light_constants(s_analytical_light const * light, bool use_cache, float scale, s_analytical_light const * fallback_light);
    static void set_lightmap_bounce_light_constants(s_analytical_light const * light, float scale);
    static void get_0th_scenario_sky_light(s_analytical_light * out_light, s_dual_vmf_basis * out_vmf, long sky_index);
    static void get_0th_scenario_sky_light(s_analytical_light * out_light, s_dual_vmf_basis * out_vmf, s_location * location);
    static void process_prt(long prt_memory_designator, long render_model_index);
    static analytical_light_constants * find_cached_lights(long uber_light_index);
    static void cache_light(long uber_light_index, analytical_light_constants * constants);
    static long m_last_analytical_light_index;
    static long m_last_gel_texture_index;
    static cached_analytical_lights m_cached_lights[k_maximum_cached_lights];
    static long m_render_debug_lightprobes;
    static long m_cached_light_stack_top;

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

extern bool render_debug_analytical_lightmap_light_enabled;
extern bool render_debug_vmf_lightmap_light_enabled;
extern bool render_debug_bounce_light_enabled;
extern bool g_render_cloud_texture;

extern short render_lightmap_debug_mode;
extern bool rasterizer_force_default_lighting(void);

/* ---------- public code */

#endif // __LIGHTING_INTERFACE_H__

