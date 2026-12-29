#pragma once
#ifndef __CUI_RENDER_H__
#define __CUI_RENDER_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\emblems.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\text\draw_string.h"

/* ---------- constants */

/* ---------- definitions */

struct D3DSurface;
struct bitmap_data;
struct s_cui_render_explicit_shader_constant;
template<typename t_element, long k_maximum_count> class c_static_sized_dynamic_array;

/* ---------- prototypes */

extern float cui_render_get_horizontal_scale(bool use_title_safe_aspect_ratio);
extern bool cui_render_get_bitmap_texture_ref_and_data(long bitmap_group_index, long sequence_index, long frame_index, c_rasterizer_texture_ref * out_texture_ref, bitmap_data const ** out_bitmap_data);
extern void cui_render_set_model_view_matrix(real_matrix4x3 const * matrix);
extern void cui_render_set_projection_matrix(float const * matrix);
extern void cui_render_textured_quad(real_rectangle2d const * coords, argb_color const * tint_color, c_rasterizer_texture_ref texture, real_rectangle2d const * tex_coords);
extern void cui_render_emblem(real_rectangle2d const * coords, long foreground_emblem_index, long background_emblem_index, argb_color const * primary_color, argb_color const * secondary_color, argb_color const * background_color, c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> emblem_flags, real_rectangle2d const * tex_coords);
extern void cui_render_explicitly_shaded_quad(real_rectangle2d const * coords, argb_color const * tint_color, c_rasterizer_texture_ref texture0, c_rasterizer_texture_ref texture1, real_rectangle2d const * tex_coords, bool use_alpha_channel, long explicit_shader_index, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants);
extern void cui_render_simple_text(real_rectangle2d const * coords, argb_color const * tint_color, e_font_id font, wchar_t const * text);
extern void cui_render_complex_text(real_rectangle2d const * coords, argb_color const * tint_color, e_font_id font, e_text_justification justification, e_text_drop_shadow_style text_drop_shadow_style, argb_color const * text_drop_shadow_color, bool wrap_horizontally, bool align_bottom_vertically, real_point2d const * rotation_origin, float rotation_angle, float scale, wchar_t const * text);
extern void cui_render_debug_text(argb_color const * tint_color, char const * text);
extern void cui_render_debug_rect(real_rectangle2d const * coords, argb_color const * color);
extern void cui_render_texture_camera(
    D3DSurface * accumulation_surface,
    c_rasterizer_texture_ref accumulation_texture,
    D3DSurface * albedo_surface,
    c_rasterizer_texture_ref albedo_texture,
    D3DSurface * normal_surface,
    c_rasterizer_texture_ref normal_texture,
    D3DSurface * depth_surface,
    c_rasterizer_texture_ref depth_texture,
    real_point3d const * camera_position,
    vector3d const * camera_forward,
    vector3d const * camera_up,
    float vertical_fov,
    float pixel_aspect_ratio,
    float exposure,
    float illum_scale,
    float near_plane,
    float far_plane,
    float alpha_matte_distance,
    unsigned long render_flags);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_RENDER_H__

