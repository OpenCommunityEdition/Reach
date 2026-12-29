#ifndef __CUI_RENDER_CONTEXT_H__
#define __CUI_RENDER_CONTEXT_H__
#pragma once

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\emblems.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\text\draw_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_component;
class c_cui_render_buffer;
class c_cui_screen_widget;
class c_custom_bitmap;
struct s_cui_render_explicit_shader_constant;

class c_cui_render_context
{
public:
    static float const k_default_texture_camera_pixel_aspect_ratio;
    static float const k_default_texture_camera_exposure;
    static float const k_default_texture_camera_illum_scale;
    static float const k_default_texture_camera_near_plane;
    static float const k_default_texture_camera_far_plane;
    static float const k_default_texture_camera_alpha_matte_distance;
    static unsigned long const k_default_texture_camera_render_flags;
    static float const k_default_horizontal_blur_size;
    static float const k_default_vertical_blur_size;

    c_cui_render_context(c_cui_screen_widget * screen, c_cui_render_buffer * buffer);

    c_cui_screen_widget * get_screen(void) const;
    void set_screen(c_cui_screen_widget * screen);
    bool evaluate_string(c_cui_component const * component, long string_id, wchar_t * buffer, unsigned int buffer_size);
    void add_resource(void (* release_proc)(void *), void * resource) const;
    void render_begin_container(long name) const;
    void render_end_container(long name) const;
    void render_textured_quad(real_rectangle2d const * coords, argb_color const * tint_color, c_rasterizer_texture_ref texture, real_rectangle2d const * tex_coords) const;
    void render_simple_text(real_rectangle2d const * bounds, argb_color const * tint_color, e_font_id font, wchar_t const * text) const;
    void render_complex_text(real_rectangle2d const * bounds, argb_color const * tint_color, e_font_id font, e_text_justification justification, e_text_drop_shadow_style text_drop_shadow_style, argb_color const * text_drop_shadow_color, bool use_wrapping, bool use_ellipses, real_point2d const * rotation_origin, float rotation_angle, float scale, wchar_t const * text) const;
    void render_debug_text(real_rectangle2d const * bounds, argb_color const * tint_color, char const * text) const;
    void render_debug_rect(real_rectangle2d const * coords, argb_color const * color) const;
    void render_explicitly_shaded_quad(real_rectangle2d const * coords, argb_color const * tint_color, c_rasterizer_texture_ref texture0, c_rasterizer_texture_ref texture1, real_rectangle2d const * tex_coords, long shader_id, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants) const;
    void begin_explicit_shader(real_rectangle2d const * coords, argb_color const * tint_color, long shader_id, c_rasterizer_texture_ref texture, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants) const;
    void end_explicit_shader(void) const;
    void set_opacity(float opacity);
    float get_opacity(void) const;
    argb_color const * get_tint_color(void) const;
    void set_tint_color(argb_color const * color);
    void render_texture_camera(real_rectangle2d const * coords, argb_color const * tint_color, real_point3d const * camera_position, vector3d const * camera_forward, vector3d const * camera_up, float vertical_fov, float pixel_aspect_ratio, float exposure, float illum_scale, float near_plane, float far_plane, float alpha_matte_distance, unsigned long render_flags, s_emblem_info const * emblem_info) const;
    void render_explicitly_shaded_texture_camera(real_rectangle2d const * coords, argb_color const * tint_color, real_point3d const * camera_position, vector3d const * camera_forward, vector3d const * camera_up, float vertical_fov, float pixel_aspect_ratio, float exposure, float illum_scale, float near_plane, float far_plane, float alpha_matte_distance, unsigned long render_flags, s_emblem_info const * emblem_info, long shader_id, c_rasterizer_texture_ref texture, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants) const;
    void render_texture_camera_snapshot(real_rectangle2d const * coords, argb_color const * tint_color, real_point3d const * camera_position, vector3d const * camera_forward, vector3d const * camera_up, float vertical_fov, float pixel_aspect_ratio, float exposure, float illum_scale, float near_plane, float far_plane, float alpha_matte_distance, unsigned long render_flags, s_emblem_info const * emblem_info, c_custom_bitmap * custom_bitmap) const;
    void render_emblem(real_rectangle2d const * coords, long emblem_type, long emblem_index, argb_color const * primary_color, argb_color const * secondary_color, argb_color const * background_color, c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> emblem_flags, real_rectangle2d const * tex_coords) const;
    void render_custom_bitmap(real_rectangle2d const * coords, argb_color const * tint_color, c_custom_bitmap * custom_bitmap, real_rectangle2d const * tex_coords) const;
    void render_explicitly_shaded_custom_bitmap(real_rectangle2d const * coords, argb_color const * tint_color, c_custom_bitmap * custom_bitmap, c_rasterizer_texture_ref texture, real_rectangle2d const * tex_coords, long shader_id, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants) const;
    void render_background_blur(real_rectangle2d const * coords, float horizontal_blur_size, float vertical_blur_size) const;

    void push_model_view_matrix(void) const;
    void clear_model_view_matrix(void) const;
    void load_model_view_matrix(real_matrix4x3 const * matrix) const;
    void load_2d_camera_model_view_matrix(void) const;
    void multiply_model_view_matrix(real_matrix4x3 const * matrix) const;
    void translate_model_view_matrix(real_point3d const * point) const;
    void pop_model_view_matrix(void) const;
    void push_projection_matrix(void) const;
    void load_orthographic_projection_matrix(void) const;
    void pop_projection_matrix(void) const;

protected:
    argb_color get_final_color(argb_color const * tint_color) const;

private:
    void begin_screen(bool unknown) const;
    void end_screen(void) const;

    c_cui_screen_widget * m_screen;
    c_cui_render_buffer * m_buffer;
    float m_opacity;
    argb_color m_color_tint;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline float c_cui_render_context::get_opacity(void) const
{
    return m_opacity;
}

inline void c_cui_render_context::set_opacity(float opacity)
{
    m_opacity = opacity;
}

inline argb_color const * c_cui_render_context::get_tint_color(void) const
{
    return &m_color_tint;
}

inline void c_cui_render_context::set_tint_color(argb_color const * tint_color)
{
    assert_decomp(tint_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_render_context.h", 150);
    m_color_tint = *tint_color;
}

inline c_cui_screen_widget * c_cui_render_context::get_screen(void) const
{
    return m_screen;
}

inline void c_cui_render_context::set_screen(c_cui_screen_widget * screen)
{
    assert_decomp(screen, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_render_context.h", 51);
    m_screen = screen;
}

#endif // __CUI_RENDER_CONTEXT_H__
