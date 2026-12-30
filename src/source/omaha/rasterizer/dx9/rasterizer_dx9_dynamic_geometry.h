#pragma once
#ifndef __RASTERIZER_DX9_DYNAMIC_GEOMETRY_H__
#define __RASTERIZER_DX9_DYNAMIC_GEOMETRY_H__

/* ---------- headers */

#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_vertex_definitions.h"
#include "omaha\interface\user_interface_internal.h"

#include "omaha\rasterizer\rasterizer_textures.h"

/* ---------- constants */

/* ---------- definitions */

union int16_point2d;
struct s_tag_reference;

struct rasterizer_vertex_world
{
    vector4d position;
    float extra[3];
};

struct rasterizer_dynamic_screen_geometry_parameters
{
    unsigned char header[0x08];
    c_rasterizer_texture_ref hardware_formats[3];
    bool map_wrapped[3];
    unsigned char pad_17[0x0D];
    vector2d map_texture_scale[3];
    vector2d map_scale[3];
    unsigned char pad_54[0x3C];
    short framebuffer_blend_function;
    bool point_sampled;
    unsigned char pad_93;
    long explicit_override_index;
};

/* ---------- prototypes */

extern void rasterizer_quad_screenspace(int16_point2d const (&points)[4], unsigned long color, s_tag_reference const * texture, short stage, bool additive);

extern void draw_tesselated_quad(void);
extern void rasterizer_quad_screenspace_explicit(int16_point2d const (&points)[4], unsigned long color, c_rasterizer_texture_ref texture_ref, bool point_sampled, e_alpha_blend_mode blend_mode);
extern void rasterizer_psuedo_dynamic_screen_quad_draw(rasterizer_dynamic_screen_geometry_parameters const * parameters, rasterizer_vertex_screen * vertices);
extern void rasterizer_draw_screen_facing_lens_flare(rasterizer_vertex_screen const * const vertices, long bitmap_group_index, long bitmap_index, float brightness, float modulation_factor, float tint_power);

/* ---------- globals */

extern float g_screenspace_scale_x;
extern float g_screenspace_scale_y;
extern float g_screenspace_pixel_center;
extern float g_screenspace_offset_x;
extern float g_screenspace_offset_y;

/* ---------- public code */

#endif // __RASTERIZER_DX9_DYNAMIC_GEOMETRY_H__

