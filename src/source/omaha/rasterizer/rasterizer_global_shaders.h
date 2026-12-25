#pragma once
#ifndef __RASTERIZER_GLOBAL_SHADERS_H__
#define __RASTERIZER_GLOBAL_SHADERS_H__

/* ---------- headers */

/* ---------- constants */

enum e_global_shader_type
{
    _global_shader_screen_copy = 0,
    _global_shader_yuv_to_rgb,
    _global_shader_loading_screen,
    _global_shader_loading_screen_lines,
    _global_shader_loading_screen_points,
    _global_shader_loading_screen_composite,
    _global_shader_loading_screen_background,
    _global_shader_pure_copy,
    k_number_of_global_shaders,
};

/* ---------- definitions */

struct s_rasterizer_global_shader_globals
{
    struct D3DPixelShader * pixel_shaders[k_number_of_global_shaders];
    struct D3DVertexShader * vertex_shaders[k_number_of_global_shaders];
};

class c_rasterizer_global_shaders
{
public:
    static void initialize(void);
    static void dispose(void);
    static void setup_global_shader(e_global_shader_type shader);

private:
    static unsigned long const * get_global_vertex_shader_code(e_global_shader_type index);
    static unsigned long const * get_global_pixel_shader_code(e_global_shader_type index);
};

/* ---------- prototypes */

/* ---------- globals */

extern s_rasterizer_global_shader_globals g_rasterizer_global_shader_globals;

/* ---------- public code */

#endif // __RASTERIZER_GLOBAL_SHADERS_H__
