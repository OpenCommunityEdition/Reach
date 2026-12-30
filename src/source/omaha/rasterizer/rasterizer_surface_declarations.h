#pragma once
#ifndef __RASTERIZER_SURFACE_DECLARATIONS_H__
#define __RASTERIZER_SURFACE_DECLARATIONS_H__

/* ---------- headers */

/* ---------- constants */

enum e_surface
{
    _surface_none = -1,
    _surface_disable = 0,
    _surface_display = 1,
    _surface_depth_stencil = 8,
    _surface_stipple_resolve = 16,
    _surface_stipple = 17,
    _surface_window_18 = 18,
    _surface_window_22 = 22,
    _surface_normal = 28,
    _surface_shadow_mask = 2,
    _surface_shadow_0 = 3,
    _surface_depth_stencil_ms = 10,
    _surface_depth_stencil_with_higher_highz = 13,
    _surface_accum_LDR = 26,
    _surface_albedo = 27,
    _surface_distortion = 58,
    _surface_weather_occlusion = 36,
    _surface_rain_drop_buffer = 64,
    _surface_rain_splash_buffer = 65,
    _surface_rain_occlusion = 81,
    _surface_cheap_particle_position = 82,
    _surface_cheap_particle_velocity = 83,
    _surface_cheap_particle_state = 84,
    _surface_low_res_transparency = 76,
    _surface_low_res_smoke_lighting = 77,
    _surface_low_res_smoke_lighting_blur = 78,
    _surface_screen_fog_lut = 86,
    _surface_window_31 = 31,
    _surface_window_32 = 32,
    _surface_screenshot_composite_8bit = 20,
    _surface_screenshot_display = 21,
    _surface_screenshot_depth = 23,
    _surface_display_pre_gamma = 25,
    _surface_screenshot_composite_16i = 28,
    _surface_screenshot_composite_16f = 41,
    _surface_aux_bloom = 42,
    _surface_aux_small = 43,
    _surface_depth_of_field_blur = 56,
};

/* ---------- definitions */

struct s_surface_group_description
{
    long surface_index;
    char const * name;
    unsigned long flags;
    bool is_depth_stencil;

    float texture_width;
    float texture_height;
    unsigned long texture_format;
    long texture_exp_bias;
    bool texture_srgb;
    unsigned long multisample_type;

    float surface_width;
    float surface_height;
    unsigned long surface_format;
    long surface_exp_bias;
    bool surface_srgb;
    bool fast_clear;
    long resolve_exp_bias;

    long base_EDRAM_tile_offset;
    long base_hierarchical_z_EDRAM_tile_offset;
    long texture_alias_surface;
    unsigned long texture_alias_byte_offset;
};

/* ---------- prototypes */

char const * get_surface_name(e_surface surface);

/* ---------- globals */

extern unsigned long k_surface_rain_occlusion_edge_length;
extern s_surface_group_description g_surface_group_descriptions[97];

/* ---------- public code */

#endif // __RASTERIZER_SURFACE_DECLARATIONS_H__
