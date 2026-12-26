#ifndef __CUI_RENDER_BUFFER_H__
#define __CUI_RENDER_BUFFER_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_buffer.h"
#include "omaha\interface\cui\cui_list.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\emblems.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\text\draw_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_render_buffer.h"

/* ---------- constants */

enum e_cui_render_command_type
{
    _cui_render_command_none = 0,
    _cui_render_command_begin_screen = 1,
    _cui_render_command_end_screen = 2,
    _cui_render_command_begin_container = 3,
    _cui_render_command_end_container = 4,
    _cui_render_command_push_model_view_matrix = 5,
    _cui_render_command_clear_model_view_matrix = 6,
    _cui_render_command_load_model_view_matrix = 7,
    _cui_render_command_load_2d_camera_model_view_matrix = 8,
    _cui_render_command_multiply_model_view_matrix = 9,
    _cui_render_command_translate_model_view_matrix = 10,
    _cui_render_command_pop_model_view_matrix = 11,
    _cui_render_command_push_projection_matrix = 12,
    _cui_render_command_load_orthographic_projection_matrix = 13,
    _cui_render_command_pop_projection_matrix = 14,
    _cui_render_command_textured_quad = 15,
    _cui_render_command_16 = 16,
    _cui_render_command_simple_text = 17,
    _cui_render_command_complex_text = 18,
    _cui_render_command_debug_text = 19,
    _cui_render_command_debug_rect = 20,
    _cui_render_command_explicitly_shaded_quad = 21,
    _cui_render_command_begin_explicit_shader = 22,
    _cui_render_command_end_explicit_shader = 23,
    _cui_render_command_texture_camera = 24,
    _cui_render_command_explicitly_shaded_texture_camera = 25,
    _cui_render_command_texture_camera_snapshot = 26,
    _cui_render_command_emblem = 27,
    _cui_render_command_custom_bitmap = 28,
    _cui_render_command_explicitly_shaded_custom_bitmap = 29,
    _cui_render_command_background_blur = 30,
    k_cui_render_command_type_count = 31,
};

/* ---------- definitions */

class c_custom_bitmap;

struct s_cui_render_explicit_shader_constant
{
    unsigned char data[20];
};

struct s_cui_render_begin_screen_command
{
    bool unknown0;
    unsigned char pad[3];
};

struct s_cui_render_debug_widget_name_command
{
    long name;
};

struct s_cui_render_matrix_command
{
    real_matrix4x3 matrix;
};

struct s_cui_render_point_command
{
    real_point3d point;
};

struct s_cui_render_textured_quad_command
{
    real_rectangle2d coords;
    argb_color color;
    c_rasterizer_texture_ref texture;
    real_rectangle2d tex_coords;
};

struct s_cui_render_simple_text_command
{
    real_rectangle2d bounds;
    argb_color color;
    e_font_id font;
};

struct s_cui_render_complex_text_command
{
    real_rectangle2d bounds;
    argb_color color;
    e_font_id font;
    argb_color drop_shadow_color;
    bool use_wrapping;
    bool use_ellipses;
    c_enum_no_init<e_text_justification, char, 0, k_text_justification_count> justification;
    c_enum_no_init<e_text_drop_shadow_style, char, 0, k_text_drop_shadow_style_count> drop_shadow_style;
    real_point2d rotation_origin;
    float rotation_angle;
    float scale;
};

struct s_cui_render_debug_text_command
{
    argb_color color;
};

struct s_cui_render_debug_rect_command
{
    real_rectangle2d coords;
    argb_color color;
};

struct s_cui_render_explicitly_shaded_quad_command
{
    real_rectangle2d coords;
    argb_color color;
    c_rasterizer_texture_ref texture0;
    c_rasterizer_texture_ref texture1;
    real_rectangle2d tex_coords;
    long shader_id;
};

struct s_cui_render_begin_explicit_shader_command
{
    real_rectangle2d coords;
    argb_color color;
    long shader_id;
    c_rasterizer_texture_ref texture;
};

struct s_cui_render_texture_camera_command
{
    real_rectangle2d coords;
    argb_color color;
    real_point3d camera_position;
    vector3d camera_forward;
    vector3d camera_up;
    float vertical_fov;
    float pixel_aspect_ratio;
    float exposure;
    float illum_scale;
    float near_plane;
    float far_plane;
    float alpha_matte_distance;
    unsigned long render_flags;
    s_emblem_info emblem_info;
};

struct s_cui_render_explicitly_shaded_texture_camera_command
{
    real_rectangle2d coords;
    argb_color color;
    real_point3d camera_position;
    vector3d camera_forward;
    vector3d camera_up;
    float vertical_fov;
    float pixel_aspect_ratio;
    float exposure;
    float illum_scale;
    float near_plane;
    float far_plane;
    float alpha_matte_distance;
    unsigned long render_flags;
    s_emblem_info emblem_info;
    long shader_id;
    c_rasterizer_texture_ref texture;
};

struct s_cui_render_texture_camera_snapshot_command
{
    real_rectangle2d coords;
    argb_color color;
    real_point3d camera_position;
    vector3d camera_forward;
    vector3d camera_up;
    float vertical_fov;
    float pixel_aspect_ratio;
    float exposure;
    float illum_scale;
    float near_plane;
    float far_plane;
    float alpha_matte_distance;
    unsigned long render_flags;
    s_emblem_info emblem_info;
    c_custom_bitmap * custom_bitmap;
};

struct s_cui_render_emblem_command
{
    real_rectangle2d coords;
    long emblem_type;
    long emblem_index;
    argb_color primary_color;
    argb_color secondary_color;
    argb_color background_color;
    c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> emblem_flags;
    real_rectangle2d tex_coords;
};

struct s_cui_render_custom_bitmap_command
{
    real_rectangle2d coords;
    argb_color color;
    c_custom_bitmap * custom_bitmap;
    real_rectangle2d tex_coords;
};

struct s_cui_render_explicitly_shaded_custom_bitmap_command
{
    real_rectangle2d coords;
    argb_color color;
    c_custom_bitmap * custom_bitmap;
    c_rasterizer_texture_ref texture;
    real_rectangle2d tex_coords;
    long shader_id;
};

struct s_cui_render_background_blur_command
{
    real_rectangle2d coords;
    float horizontal_blur_size;
    float vertical_blur_size;
};

struct s_cui_render_command_header
{
    c_enum_no_init<e_cui_render_command_type, short, 0, k_cui_render_command_type_count> type;
    unsigned short size;
};

struct s_cui_render_resource
{
    void (* release_proc)(void *);
    void * resource;
};

class c_cui_render_buffer_page
{
    friend class c_cui_list<c_cui_render_buffer_page>;
public:
    c_cui_render_buffer_page(void);
    bool begin_command(e_cui_render_command_type type, unsigned short size);
    unsigned int remaining(void) const;
    c_cui_render_buffer_page * get_next(void);
    unsigned int capacity(void) const;
    unsigned int size(void) const;
    void clear(void);

    template<typename t_command>
    void get_write_ptr(t_command ** out_write_ptr)
    {
        unsigned int remaining_size = this->remaining();
        cui_buffer_get_write_ptr(&m_write_ptr, &remaining_size, out_write_ptr);
    }

    template<typename t_element>
    void write(t_element const & value)
    {
        unsigned int remaining_size = this->remaining();
        cui_buffer_write(&m_write_ptr, &remaining_size, value);
    }

    template<typename t_element>
    void write(t_element const * elements, unsigned int count)
    {
        unsigned int remaining_size = this->remaining();
        cui_buffer_write(&m_write_ptr, &remaining_size, elements, count);
    }

    void write_string(wchar_t const * string, unsigned int length)
    {
        unsigned int remaining_size = this->remaining();
        cui_buffer_write_length_encoded_wchar_string(&m_write_ptr, &remaining_size, string, length);
    }

    void write_string(char const * string, unsigned int length)
    {
        unsigned int remaining_size = this->remaining();
        cui_buffer_write_length_encoded_char_string(&m_write_ptr, &remaining_size, string, length);
    }

    void end_command(void)
    {
        assert_tag_debug_untracked_jul_11_2011(54, m_write_ptr == m_write_end_ptr);
    }

protected:
    union
    {
    unsigned char m_data[2056];
        struct
        {
            c_cui_render_buffer_page * m_prev;
            c_cui_render_buffer_page * m_next;
            unsigned char m_buffer[2048];
        };
    };
    unsigned char * m_write_ptr;
    unsigned char * m_write_end_ptr;
};

class c_cui_render_buffer :
    public c_cui_list<c_cui_render_buffer_page>
{
public:
    c_cui_render_buffer(void);
    ~c_cui_render_buffer(void);

    unsigned int capacity(void) const;
    unsigned int size(void) const;
    unsigned int remaining(void) const;
    unsigned int wasted(void) const;
    void add_resource(void (* release_proc)(void *), void * resource);
    bool begin_command(e_cui_render_command_type type, unsigned short size);
    void clear(void);
    void purge(void);

    template<typename t_element>
    void write(t_element const & value)
    {
        c_cui_render_buffer_page * page = this->get_tail();
        assert_tag_debug_untracked_jul_11_2011(273, page);
        page->write(value);
    }

    template<typename t_element>
    void write(t_element const * elements, unsigned int count)
    {
        c_cui_render_buffer_page * page = this->get_tail();
        assert_tag_debug_untracked_jul_11_2011(285, page);
        page->write(elements, count);
    }

    template<typename t_command>
    void get_write_ptr(t_command ** out_write_ptr)
    {
        c_cui_render_buffer_page * page = this->get_tail();
        assert_tag_debug_untracked_jul_11_2011(296, page);
        page->get_write_ptr(out_write_ptr);
    }

    void write_string(wchar_t const * string, unsigned int length)
    {
        c_cui_render_buffer_page * page = this->get_tail();
        assert_tag_debug_untracked_jul_11_2011(307, page);
        page->write_string(string, length);
    }

    void write_string(char const * string, unsigned int length)
    {
        c_cui_render_buffer_page * page = this->get_tail();
        assert_tag_debug_untracked_jul_11_2011(318, page);
        page->write_string(string, length);
    }

    void end_command(void)
    {
        c_cui_render_buffer_page * page = this->get_tail();
        assert_tag_debug_untracked_jul_11_2011(328, page);
        page->end_command();
    }

private:
    c_cui_render_buffer_page * add_page(void);
    void release_resources(void);

    c_cui_list<c_cui_render_buffer_page> m_free_pages;
    long m_peak_page_count;
    c_static_sized_dynamic_array<s_cui_render_resource, 32> m_resources;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_RENDER_BUFFER_H__
