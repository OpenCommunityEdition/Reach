#pragma once
#ifndef __RENDER_INFORMATION_H__
#define __RENDER_INFORMATION_H__

/* ---------- headers */

#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\geometry\geometry_sampling.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_shader_extern_lighting_info
{
    real_vector3d shadow_direction;
    s_geometry_sample lightprobe_sample;
    c_dynamic_cubemap_sample cubemap_state;
    long cinematic_sh_light_index;
    unsigned char reserved[0x14];
};

struct s_shader_extern_info
{
    long context;
    long unused_04;
    s_shader_extern_lighting_info lighting;
    long memory_pool_designator;
    long cpu_memory_pool_designator;
    long secondary_memory_pool_designator;
    long tertiary_memory_pool_designator;
    real_vector4d dynamic_parameters_0;
    real_vector4d dynamic_parameters_1;
};

struct s_render_fullscreen_text_context
{
    char const * string;
    real_rgb_color const * text_color;
    real_rgb_color const * shadow_color;
    float font_scale;
};

class c_render_information
{
public:
    static void add_index_count(long count);
    static void add_vertex_count(long count);
    static void add_shader_count(long count);
    static void clear_frame(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_INFORMATION_H__

