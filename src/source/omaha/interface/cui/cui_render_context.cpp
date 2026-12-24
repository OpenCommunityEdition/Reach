/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_render_context.cpp"

/* ---------- constants */

float const c_cui_render_context::k_default_texture_camera_pixel_aspect_ratio = 1.0f;
float const c_cui_render_context::k_default_texture_camera_exposure = 1.0f;
float const c_cui_render_context::k_default_texture_camera_illum_scale = 1.0f;
float const c_cui_render_context::k_default_texture_camera_near_plane = 0.001f;
float const c_cui_render_context::k_default_texture_camera_far_plane = 10000.0f;
float const c_cui_render_context::k_default_texture_camera_alpha_matte_distance = 10.0f;
unsigned long const c_cui_render_context::k_default_texture_camera_render_flags = 0x000062BD;
float const c_cui_render_context::k_default_horizontal_blur_size = 10.124f;
float const c_cui_render_context::k_default_vertical_blur_size = 10.124f;

/* ---------- definitions */

/* ---------- prototypes */

unsigned int get_explicit_shader_constant_list_size(c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants);
void write_empty_command(c_cui_render_buffer * buffer, e_cui_render_command_type command_type);
void write_matrix_command(c_cui_render_buffer * buffer, e_cui_render_command_type command_type, real_matrix4x3 const * matrix);
void write_point_command(c_cui_render_buffer * buffer, e_cui_render_command_type command_type, real_point3d const * point);
void write_explicit_shader_constant_list(c_cui_render_buffer * buffer, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants);
void write_debug_widget_name_command(c_cui_render_buffer * buffer, e_cui_render_command_type command_type, long name);
void release_custom_bitmap_resource(void * resource);

/* ---------- globals */

/* ---------- public code */

c_cui_render_context::c_cui_render_context(c_cui_screen_widget * screen, c_cui_render_buffer * buffer) :
    m_screen(screen),
    m_buffer(buffer),
    m_opacity(1.0f),
    m_color_tint(*global_real_argb_white)
{
    assert_tag_debug_untracked_jul_11_2011(70, m_buffer);
}

bool c_cui_render_context::evaluate_string(c_cui_component const * component, long string_id, wchar_t * buffer, unsigned int buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(79, component);
    assert_tag_debug_untracked_jul_11_2011(80, m_screen);

    return m_screen->evaluate_string(component, string_id, buffer, buffer_size);
}

void c_cui_render_context::add_resource(void (* release_proc)(void *), void * resource) const
{
    m_buffer->add_resource(release_proc, resource);
}

void c_cui_render_context::render_begin_container(long name) const
{
    write_debug_widget_name_command(m_buffer, _cui_render_command_begin_container, name);
}

void c_cui_render_context::render_end_container(long name) const
{
    write_debug_widget_name_command(m_buffer, _cui_render_command_end_container, name);
}

void c_cui_render_context::render_textured_quad(real_rectangle2d const * coords, argb_color const * tint_color, c_rasterizer_texture_ref texture, real_rectangle2d const * tex_coords) const
{
    assert_tag_debug_untracked_jul_11_2011(114, coords);
    assert_tag_debug_untracked_jul_11_2011(115, tint_color);
    assert_tag_debug_untracked_jul_11_2011(116, tex_coords);

    if (m_buffer->begin_command(_cui_render_command_textured_quad, sizeof(s_cui_render_textured_quad_command)))
    {
        s_cui_render_textured_quad_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        memcpy(&command->coords, coords, sizeof(command->coords));
        command->color = get_final_color(tint_color);
        command->texture = texture;
        command->tex_coords = *tex_coords;
        m_buffer->end_command();
    }
}

argb_color c_cui_render_context::get_final_color(argb_color const * tint_color) const
{
    argb_color final_color = *tint_color;
    real_argb_colors_multiply(&m_color_tint, tint_color, &final_color);
    final_color.alpha *= m_opacity;
    final_color.alpha = PIN(final_color.alpha, 0.0f, 1.0f);
    final_color.red = PIN(final_color.red, 0.0f, 1.0f);
    final_color.green = PIN(final_color.green, 0.0f, 1.0f);
    final_color.blue = PIN(final_color.blue, 0.0f, 1.0f);
    return final_color;
}

void c_cui_render_context::render_simple_text(real_rectangle2d const * bounds, argb_color const * tint_color, e_font_id font, wchar_t const * text) const
{
    assert_tag_debug_untracked_jul_11_2011(177, bounds);
    assert_tag_debug_untracked_jul_11_2011(178, tint_color);
    assert_tag_debug_untracked_jul_11_2011(179, text);

    unsigned int length = ustrlen(text);
    if (m_buffer->begin_command(_cui_render_command_simple_text, static_cast<unsigned short>(sizeof(s_cui_render_simple_text_command) + cui_buffer_get_length_encoded_wchar_string_size(length))))
    {
        s_cui_render_simple_text_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        memcpy(&command->bounds, bounds, sizeof(command->bounds));
        command->color = get_final_color(tint_color);
        command->font = font;
        m_buffer->write_string(text, length);
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_complex_text(real_rectangle2d const * bounds, argb_color const * tint_color, e_font_id font, e_text_justification justification, e_text_drop_shadow_style text_drop_shadow_style, argb_color const * text_drop_shadow_color, bool use_wrapping, bool use_ellipses, real_point2d const * rotation_origin, float rotation_angle, float scale, wchar_t const * text) const
{
    assert_tag_debug_untracked_jul_11_2011(213, bounds);
    assert_tag_debug_untracked_jul_11_2011(214, tint_color);
    assert_tag_debug_untracked_jul_11_2011(215, text_drop_shadow_style != _shadow_none ? text_drop_shadow_color != NULL: true);
    assert_tag_debug_untracked_jul_11_2011(216, rotation_origin);
    assert_tag_debug_untracked_jul_11_2011(217, text);

    unsigned int length = ustrlen(text);
    if (m_buffer->begin_command(_cui_render_command_complex_text, static_cast<unsigned short>(sizeof(s_cui_render_complex_text_command) + cui_buffer_get_length_encoded_wchar_string_size(length))))
    {
        s_cui_render_complex_text_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        memcpy(&command->bounds, bounds, sizeof(command->bounds));
        command->color = get_final_color(tint_color);
        command->font = font;
        command->justification = justification;
        command->drop_shadow_style = text_drop_shadow_style;
        command->drop_shadow_color = text_drop_shadow_style != _shadow_none ? *text_drop_shadow_color : *global_real_argb_black;
        command->use_wrapping = use_wrapping;
        command->use_ellipses = use_ellipses;
        command->rotation_origin = *rotation_origin;
        command->rotation_angle = rotation_angle;
        command->scale = scale;
        m_buffer->write_string(text, length);
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_debug_text(real_rectangle2d const * bounds, argb_color const * tint_color, char const * text) const
{
    (void)bounds;
    assert_tag_debug_untracked_jul_11_2011(252, tint_color);
    assert_tag_debug_untracked_jul_11_2011(253, text);

    unsigned int length = strlen(text);
    if (m_buffer->begin_command(_cui_render_command_debug_text, static_cast<unsigned short>(sizeof(s_cui_render_debug_text_command) + cui_buffer_get_length_encoded_char_string_size(length))))
    {
        s_cui_render_debug_text_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        command->color = get_final_color(tint_color);
        m_buffer->write_string(text, length);
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_debug_rect(real_rectangle2d const * coords, argb_color const * color) const
{
    assert_tag_debug_untracked_jul_11_2011(275, coords);
    assert_tag_debug_untracked_jul_11_2011(276, color);

    if (m_buffer->begin_command(_cui_render_command_debug_rect, sizeof(s_cui_render_debug_rect_command)))
    {
        s_cui_render_debug_rect_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        memcpy(&command->coords, coords, sizeof(command->coords));
        command->color = get_final_color(color);
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_explicitly_shaded_quad(real_rectangle2d const * coords, argb_color const * tint_color, c_rasterizer_texture_ref texture0, c_rasterizer_texture_ref texture1, real_rectangle2d const * tex_coords, long shader_id, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants) const
{
    assert_tag_debug_untracked_jul_11_2011(300, coords);
    assert_tag_debug_untracked_jul_11_2011(301, tint_color);
    assert_tag_debug_untracked_jul_11_2011(302, tex_coords);
    assert_tag_debug_untracked_jul_11_2011(303, constants);

    unsigned int command_size = sizeof(s_cui_render_explicitly_shaded_quad_command) + get_explicit_shader_constant_list_size(constants);
    if (m_buffer->begin_command(_cui_render_command_explicitly_shaded_quad, static_cast<unsigned short>(command_size)))
    {
        s_cui_render_explicitly_shaded_quad_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        memcpy(&command->coords, coords, sizeof(command->coords));
        command->color = get_final_color(tint_color);
        command->texture0 = texture0;
        command->texture1 = texture1;
        command->tex_coords = *tex_coords;
        command->shader_id = shader_id;
        write_explicit_shader_constant_list(m_buffer, constants);
        m_buffer->end_command();
    }
}

unsigned int get_explicit_shader_constant_list_size(c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants)
{
    return sizeof(unsigned int) + constants->count() * sizeof(s_cui_render_explicit_shader_constant);
}

void c_cui_render_context::begin_explicit_shader(real_rectangle2d const * coords, argb_color const * tint_color, long shader_id, c_rasterizer_texture_ref texture, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants) const
{
    assert_tag_debug_untracked_jul_11_2011(334, coords);
    assert_tag_debug_untracked_jul_11_2011(335, tint_color);
    assert_tag_debug_untracked_jul_11_2011(336, constants);

    unsigned int command_size = sizeof(s_cui_render_begin_explicit_shader_command) + get_explicit_shader_constant_list_size(constants);
    if (m_buffer->begin_command(_cui_render_command_begin_explicit_shader, static_cast<unsigned short>(command_size)))
    {
        s_cui_render_begin_explicit_shader_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        memcpy(&command->coords, coords, sizeof(command->coords));
        command->color = get_final_color(tint_color);
        command->shader_id = shader_id;
        command->texture = texture;
        write_explicit_shader_constant_list(m_buffer, constants);
        m_buffer->end_command();
    }
}

void c_cui_render_context::end_explicit_shader(void) const
{
    write_empty_command(m_buffer, _cui_render_command_end_explicit_shader);
}

void c_cui_render_context::render_texture_camera(real_rectangle2d const * coords, argb_color const * tint_color, real_point3d const * camera_position, vector3d const * camera_forward, vector3d const * camera_up, float vertical_fov, float pixel_aspect_ratio, float exposure, float illum_scale, float near_plane, float far_plane, float alpha_matte_distance, unsigned long render_flags, s_emblem_info const * emblem_info) const
{
    assert_tag_debug_untracked_jul_11_2011(380, coords);
    assert_tag_debug_untracked_jul_11_2011(381, tint_color);
    assert_tag_debug_untracked_jul_11_2011(382, camera_position);
    assert_tag_debug_untracked_jul_11_2011(383, camera_forward);
    assert_tag_debug_untracked_jul_11_2011(384, camera_up);
    assert_tag_debug_untracked_jul_11_2011(385, emblem_info);

    if (m_buffer->begin_command(_cui_render_command_texture_camera, sizeof(s_cui_render_texture_camera_command)))
    {
        s_cui_render_texture_camera_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        command->coords = *coords;
        command->color = get_final_color(tint_color);
        command->camera_position = *camera_position;
        command->camera_forward = *camera_forward;
        command->camera_up = *camera_up;
        command->vertical_fov = vertical_fov;
        command->pixel_aspect_ratio = pixel_aspect_ratio;
        command->exposure = exposure;
        command->illum_scale = illum_scale;
        command->near_plane = near_plane;
        command->far_plane = far_plane;
        command->alpha_matte_distance = alpha_matte_distance;
        command->render_flags = render_flags;
        command->emblem_info = *emblem_info;
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_explicitly_shaded_texture_camera(real_rectangle2d const * coords, argb_color const * tint_color, real_point3d const * camera_position, vector3d const * camera_forward, vector3d const * camera_up, float vertical_fov, float pixel_aspect_ratio, float exposure, float illum_scale, float near_plane, float far_plane, float alpha_matte_distance, unsigned long render_flags, s_emblem_info const * emblem_info, long shader_id, c_rasterizer_texture_ref texture, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants) const
{
    assert_tag_debug_untracked_jul_11_2011(431, coords);
    assert_tag_debug_untracked_jul_11_2011(432, tint_color);
    assert_tag_debug_untracked_jul_11_2011(433, camera_position);
    assert_tag_debug_untracked_jul_11_2011(434, camera_forward);
    assert_tag_debug_untracked_jul_11_2011(435, camera_up);
    assert_tag_debug_untracked_jul_11_2011(436, emblem_info);
    assert_tag_debug_untracked_jul_11_2011(437, constants);

    unsigned int command_size = sizeof(s_cui_render_explicitly_shaded_texture_camera_command) + get_explicit_shader_constant_list_size(constants);
    if (m_buffer->begin_command(_cui_render_command_explicitly_shaded_texture_camera, static_cast<unsigned short>(command_size)))
    {
        s_cui_render_explicitly_shaded_texture_camera_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        command->coords = *coords;
        command->color = get_final_color(tint_color);
        command->camera_position = *camera_position;
        command->camera_forward = *camera_forward;
        command->camera_up = *camera_up;
        command->vertical_fov = vertical_fov;
        command->pixel_aspect_ratio = pixel_aspect_ratio;
        command->exposure = exposure;
        command->illum_scale = illum_scale;
        command->near_plane = near_plane;
        command->far_plane = far_plane;
        command->alpha_matte_distance = alpha_matte_distance;
        command->render_flags = render_flags;
        command->emblem_info = *emblem_info;
        command->shader_id = shader_id;
        command->texture = texture;
        write_explicit_shader_constant_list(m_buffer, constants);
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_texture_camera_snapshot(real_rectangle2d const * coords, argb_color const * tint_color, real_point3d const * camera_position, vector3d const * camera_forward, vector3d const * camera_up, float vertical_fov, float pixel_aspect_ratio, float exposure, float illum_scale, float near_plane, float far_plane, float alpha_matte_distance, unsigned long render_flags, s_emblem_info const * emblem_info, c_custom_bitmap * custom_bitmap) const
{
    assert_tag_debug_untracked_jul_11_2011(489, coords);
    assert_tag_debug_untracked_jul_11_2011(490, tint_color);
    assert_tag_debug_untracked_jul_11_2011(491, camera_position);
    assert_tag_debug_untracked_jul_11_2011(492, camera_forward);
    assert_tag_debug_untracked_jul_11_2011(493, camera_up);
    assert_tag_debug_untracked_jul_11_2011(494, emblem_info);
    assert_tag_debug_untracked_jul_11_2011(495, custom_bitmap);

    if (m_buffer->begin_command(_cui_render_command_texture_camera_snapshot, sizeof(s_cui_render_texture_camera_snapshot_command)))
    {
        s_cui_render_texture_camera_snapshot_command * command = NULL;
        custom_bitmap_acquire(custom_bitmap);
        add_resource(release_custom_bitmap_resource, custom_bitmap);
        m_buffer->get_write_ptr(&command);
        command->coords = *coords;
        command->color = get_final_color(tint_color);
        command->camera_position = *camera_position;
        command->camera_forward = *camera_forward;
        command->camera_up = *camera_up;
        command->vertical_fov = vertical_fov;
        command->pixel_aspect_ratio = pixel_aspect_ratio;
        command->exposure = exposure;
        command->illum_scale = illum_scale;
        command->near_plane = near_plane;
        command->far_plane = far_plane;
        command->alpha_matte_distance = alpha_matte_distance;
        command->render_flags = render_flags;
        command->emblem_info = *emblem_info;
        command->custom_bitmap = custom_bitmap;
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_emblem(real_rectangle2d const * coords, long emblem_type, long emblem_index, argb_color const * primary_color, argb_color const * secondary_color, argb_color const * background_color, c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> emblem_flags, real_rectangle2d const * tex_coords) const
{
    assert_tag_debug_untracked_jul_11_2011(538, coords);
    assert_tag_debug_untracked_jul_11_2011(539, primary_color);
    assert_tag_debug_untracked_jul_11_2011(540, secondary_color);
    assert_tag_debug_untracked_jul_11_2011(541, background_color);
    assert_tag_debug_untracked_jul_11_2011(542, tex_coords);

    if (m_buffer->begin_command(_cui_render_command_emblem, sizeof(s_cui_render_emblem_command)))
    {
        s_cui_render_emblem_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        command->coords = *coords;
        command->emblem_type = emblem_type;
        command->emblem_index = emblem_index;
        command->primary_color = get_final_color(primary_color);
        command->secondary_color = get_final_color(secondary_color);
        command->background_color = get_final_color(background_color);
        command->emblem_flags = emblem_flags;
        command->tex_coords = *tex_coords;
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_custom_bitmap(real_rectangle2d const * coords, argb_color const * tint_color, c_custom_bitmap * custom_bitmap, real_rectangle2d const * tex_coords) const
{
    assert_tag_debug_untracked_jul_11_2011(569, coords);
    assert_tag_debug_untracked_jul_11_2011(570, tint_color);
    assert_tag_debug_untracked_jul_11_2011(571, custom_bitmap);
    assert_tag_debug_untracked_jul_11_2011(572, tex_coords);

    if (m_buffer->begin_command(_cui_render_command_custom_bitmap, sizeof(s_cui_render_custom_bitmap_command)))
    {
        s_cui_render_custom_bitmap_command * command = NULL;
        custom_bitmap_acquire(custom_bitmap);
        add_resource(release_custom_bitmap_resource, custom_bitmap);
        m_buffer->get_write_ptr(&command);
        memcpy(&command->coords, coords, sizeof(command->coords));
        command->color = get_final_color(tint_color);
        command->custom_bitmap = custom_bitmap;
        command->tex_coords = *tex_coords;
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_explicitly_shaded_custom_bitmap(real_rectangle2d const * coords, argb_color const * tint_color, c_custom_bitmap * custom_bitmap, c_rasterizer_texture_ref texture, real_rectangle2d const * tex_coords, long shader_id, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants) const
{
    assert_tag_debug_untracked_jul_11_2011(601, coords);
    assert_tag_debug_untracked_jul_11_2011(602, tint_color);
    assert_tag_debug_untracked_jul_11_2011(603, custom_bitmap);
    assert_tag_debug_untracked_jul_11_2011(604, tex_coords);
    assert_tag_debug_untracked_jul_11_2011(605, constants);

    unsigned int command_size = sizeof(s_cui_render_explicitly_shaded_custom_bitmap_command) + get_explicit_shader_constant_list_size(constants);
    if (m_buffer->begin_command(_cui_render_command_explicitly_shaded_custom_bitmap, static_cast<unsigned short>(command_size)))
    {
        s_cui_render_explicitly_shaded_custom_bitmap_command * command = NULL;
        custom_bitmap_acquire(custom_bitmap);
        add_resource(release_custom_bitmap_resource, custom_bitmap);
        m_buffer->get_write_ptr(&command);
        memcpy(&command->coords, coords, sizeof(command->coords));
        command->color = get_final_color(tint_color);
        command->custom_bitmap = custom_bitmap;
        command->texture = texture;
        command->tex_coords = *tex_coords;
        command->shader_id = shader_id;
        write_explicit_shader_constant_list(m_buffer, constants);
        m_buffer->end_command();
    }
}

void c_cui_render_context::render_background_blur(real_rectangle2d const * coords, float horizontal_blur_size, float vertical_blur_size) const
{
    assert_tag_debug_untracked_jul_11_2011(637, coords);

    if (m_buffer->begin_command(_cui_render_command_background_blur, sizeof(s_cui_render_background_blur_command)))
    {
        s_cui_render_background_blur_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        memcpy(&command->coords, coords, sizeof(command->coords));
        command->horizontal_blur_size = horizontal_blur_size;
        command->vertical_blur_size = vertical_blur_size;
        m_buffer->end_command();
    }
}

void c_cui_render_context::begin_screen(bool unknown) const
{
    if (m_buffer->begin_command(_cui_render_command_begin_screen, sizeof(s_cui_render_begin_screen_command)))
    {
        s_cui_render_begin_screen_command * command = NULL;
        m_buffer->get_write_ptr(&command);
        command->unknown0 = unknown;
        m_buffer->end_command();
    }
}

void c_cui_render_context::end_screen(void) const
{
    write_empty_command(m_buffer, _cui_render_command_end_screen);
}

void c_cui_render_context::push_model_view_matrix(void) const
{
    write_empty_command(m_buffer, _cui_render_command_push_model_view_matrix);
}

void c_cui_render_context::clear_model_view_matrix(void) const
{
    write_empty_command(m_buffer, _cui_render_command_clear_model_view_matrix);
}

void c_cui_render_context::load_model_view_matrix(real_matrix4x3 const * matrix) const
{
    assert_tag_debug_untracked_jul_11_2011(689, matrix);

    write_matrix_command(m_buffer, _cui_render_command_load_model_view_matrix, matrix);
}

void c_cui_render_context::load_2d_camera_model_view_matrix(void) const
{
    write_empty_command(m_buffer, _cui_render_command_load_2d_camera_model_view_matrix);
}

void c_cui_render_context::multiply_model_view_matrix(real_matrix4x3 const * matrix) const
{
    assert_tag_debug_untracked_jul_11_2011(703, matrix);

    write_matrix_command(m_buffer, _cui_render_command_multiply_model_view_matrix, matrix);
}

void c_cui_render_context::translate_model_view_matrix(real_point3d const * point) const
{
    assert_tag_debug_untracked_jul_11_2011(711, point);

    write_point_command(m_buffer, _cui_render_command_translate_model_view_matrix, point);
}

void c_cui_render_context::pop_model_view_matrix(void) const
{
    write_empty_command(m_buffer, _cui_render_command_pop_model_view_matrix);
}

void c_cui_render_context::push_projection_matrix(void) const
{
    write_empty_command(m_buffer, _cui_render_command_push_projection_matrix);
}

void c_cui_render_context::load_orthographic_projection_matrix(void) const
{
    write_empty_command(m_buffer, _cui_render_command_load_orthographic_projection_matrix);
}

void c_cui_render_context::pop_projection_matrix(void) const
{
    write_empty_command(m_buffer, _cui_render_command_pop_projection_matrix);
}

void write_empty_command(c_cui_render_buffer * buffer, e_cui_render_command_type command_type)
{
    if (buffer->begin_command(command_type, 0))
    {
        buffer->end_command();
    }
}

void write_matrix_command(c_cui_render_buffer * buffer, e_cui_render_command_type command_type, real_matrix4x3 const * matrix)
{
    if (buffer->begin_command(command_type, sizeof(s_cui_render_matrix_command)))
    {
        s_cui_render_matrix_command * command = NULL;
        buffer->get_write_ptr(&command);
        memcpy(&command->matrix, matrix, sizeof(command->matrix));
        buffer->end_command();
    }
}

void write_point_command(c_cui_render_buffer * buffer, e_cui_render_command_type command_type, real_point3d const * point)
{
    if (buffer->begin_command(command_type, sizeof(s_cui_render_point_command)))
    {
        s_cui_render_point_command * command = NULL;
        buffer->get_write_ptr(&command);
        memcpy(&command->point, point, sizeof(command->point));
        buffer->end_command();
    }
}

void write_explicit_shader_constant_list(c_cui_render_buffer * buffer, c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> const * constants)
{
    unsigned int count = static_cast<unsigned int>(constants->count());
    buffer->write(count);
    if (count != 0)
    {
        buffer->write(constants->get_element(0), count);
    }
}

void write_debug_widget_name_command(c_cui_render_buffer * buffer, e_cui_render_command_type command_type, long name)
{
    if (buffer->begin_command(command_type, sizeof(s_cui_render_debug_widget_name_command)))
    {
        s_cui_render_debug_widget_name_command * command = NULL;
        buffer->get_write_ptr(&command);
        command->name = name;
        buffer->end_command();
    }
}

void release_custom_bitmap_resource(void * resource)
{
    custom_bitmap_release(static_cast<c_custom_bitmap *>(resource));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
