/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\interface\cui\cui_render_renderer.h"

#include <xtl.h>
#include <xgraphics.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\interface\cui\cui_buffer.h"
#include "omaha\interface\cui\cui_render.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\cui_render_surface_allocator.h"
#include "omaha\interface\cui\cui_render_view.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\matrix_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\emblems.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_textures_xenon_formats.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_render_renderer.cpp"

/* ---------- constants */

#ifndef ROUND_UP_TO_POWER_OF_TWO
#define ROUND_UP_TO_POWER_OF_TWO(value, power_of_two) (((value) + ((power_of_two) - 1)) & ~((power_of_two) - 1))
#endif

/* ---------- definitions */

struct s_cui_render_execute_command
{
    void (* execute_func)(s_cui_render_execute_command const *);
};

class c_cui_render_command_renderer
{
public:
    c_cui_render_command_renderer(c_cui_render_view const * view);

    bool render(s_cui_render_command_header const * header);

    c_cui_render_view const * get_view(void) const
    {
        return m_view;
    }

    void set_view(c_cui_render_view const * view)
    {
        m_view = view;
    }

    void push_model_view_matrix(void);
    void clear_model_view_matrix(void);
    void load_model_view_matrix(real_matrix4x3 const * matrix);
    void load_default_camera_model_view_matrix(void);
    void load_2d_camera_model_view_matrix(void);
    void load_3d_camera_model_view_matrix(void);
    void multiply_model_view_matrix(real_matrix4x3 const * matrix);
    void translate_model_view_matrix(real_point3d const * point);
    void pop_model_view_matrix(void);

    void push_projection_matrix(void);
    void load_default_projection_matrix(void);
    void load_perspective_projection_matrix(void);
    void load_orthographic_projection_matrix(void);
    void pop_projection_matrix(void);

private:
    struct s_projection_matrix
    {
        float elements[16];
    };

    c_cui_render_view const * m_view;
    c_static_stack<s_projection_matrix, 32> m_projection_matrix_stack;
    s_projection_matrix m_current_projection_matrix;
    c_static_stack<real_matrix4x3, 96> m_model_view_matrix_stack;
    real_matrix4x3 m_current_model_view_matrix;
};

class c_cui_render_buffer_renderer
{
public:
    c_cui_render_buffer_renderer(c_cui_render_views * views, c_cui_render_command_renderer * command_renderer);
    c_cui_render_buffer_iterator render(e_surface surface, c_cui_render_buffer_iterator begin, c_cui_render_buffer_iterator end);

private:
    enum e_render_target_type
    {
        _render_target_type_surface = 0,
        _render_target_type_offscreen,
    };

    c_cui_render_buffer_iterator render(
        long depth,
        e_surface surface,
        c_cui_render_buffer_iterator begin,
        c_cui_render_buffer_iterator end,
        real_rectangle2d const * rect);
    void render_texture_camera(s_cui_render_texture_camera_command const * command);
    void render_texture_camera_snapshot(s_cui_render_texture_camera_snapshot_command const * command);
    void render_background_blur(e_surface surface, s_cui_render_background_blur_command const * command);
    void set_render_target(e_surface surface, e_render_target_type target_type, real_rectangle2d const * bounds);
    void allocate_and_resolve_texture(real_rectangle2d const * bounds);
    void render_resolved_explicit_shader(long texture_index, s_cui_render_command_header const * command_header);
    void render_resolved_texture_camera(long texture_index, s_cui_render_command_header const * command_header);
    void render_explicitly_shaded_resolved_texture_camera(long texture_index, s_cui_render_command_header const * command_header);
    void render_resolved_background_blur(e_surface surface, s_cui_render_background_blur_command const * command, long texture_index);

    c_cui_render_views * m_views;
    c_cui_render_command_renderer * m_command_renderer;
    c_cui_render_surface_allocator m_surface_allocator;
};

/* ---------- prototypes */

c_cui_render_buffer_iterator find_end_explicit_shader(c_cui_render_buffer_iterator iter, c_cui_render_buffer_iterator end);
void get_resolve_rect(real_rectangle2d const * bounds, short_rectangle2d * out_rect);
void read_explicit_shader_constant_list(
    unsigned char const ** buffer_ptr,
    unsigned int * buffer_size,
    c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> * out_constants);
c_cui_render_buffer_iterator find_begin_screen(c_cui_render_buffer_iterator iter, c_cui_render_buffer_iterator end);

/* ---------- globals */

/* ---------- public code */

c_cui_render_command_renderer::c_cui_render_command_renderer(c_cui_render_view const * view) :
    m_view(view),
    m_projection_matrix_stack(),
    m_model_view_matrix_stack()
{
}

bool c_cui_render_command_renderer::render(s_cui_render_command_header const * header)
{
    assert_tag_debug_untracked_jul_11_2011(44, m_view);
    assert_tag_debug_untracked_jul_11_2011(45, header);

    void const * data_ptr = cui_render_command_get_data(header);
    bool handled = true;

    switch (header->type)
    {
    case _cui_render_command_none:
        {
            s_cui_render_execute_command const * command = static_cast<s_cui_render_execute_command const *>(data_ptr);
            assert_tag_debug_untracked_jul_11_2011(57, command->execute_func);
            command->execute_func(command);
        }
        break;
    case _cui_render_command_push_model_view_matrix:
        if (!m_model_view_matrix_stack.full())
        {
            push_model_view_matrix();
        }
        break;
    case _cui_render_command_clear_model_view_matrix:
        clear_model_view_matrix();
        break;
    case _cui_render_command_load_model_view_matrix:
        {
            s_cui_render_matrix_command const * command = static_cast<s_cui_render_matrix_command const *>(data_ptr);
            load_model_view_matrix(&command->matrix);
        }
        break;
    case _cui_render_command_load_2d_camera_model_view_matrix:
        load_2d_camera_model_view_matrix();
        break;
    case _cui_render_command_multiply_model_view_matrix:
        {
            s_cui_render_matrix_command const * command = static_cast<s_cui_render_matrix_command const *>(data_ptr);
            multiply_model_view_matrix(&command->matrix);
        }
        break;
    case _cui_render_command_translate_model_view_matrix:
        {
            s_cui_render_point_command const * command = static_cast<s_cui_render_point_command const *>(data_ptr);
            translate_model_view_matrix(&command->point);
        }
        break;
    case _cui_render_command_pop_model_view_matrix:
        if (!m_model_view_matrix_stack.empty())
        {
            pop_model_view_matrix();
        }
        break;
    case _cui_render_command_push_projection_matrix:
        if (!m_projection_matrix_stack.full())
        {
            push_projection_matrix();
        }
        break;
    case _cui_render_command_load_orthographic_projection_matrix:
        load_orthographic_projection_matrix();
        break;
    case _cui_render_command_pop_projection_matrix:
        if (!m_projection_matrix_stack.empty())
        {
            pop_projection_matrix();
        }
        break;
    case _cui_render_command_textured_quad:
        {
            s_cui_render_textured_quad_command const * command = static_cast<s_cui_render_textured_quad_command const *>(data_ptr);
            cui_render_textured_quad(&command->coords, &command->color, command->texture, &command->tex_coords);
        }
        break;
    case _cui_render_command_simple_text:
        {
            unsigned char const * read_position = static_cast<unsigned char const *>(data_ptr);
            unsigned int buffer_size = header->size;
            s_cui_render_simple_text_command const * command = NULL;
            wchar_t const * text = NULL;
            cui_buffer_get_read_ptr(&read_position, &buffer_size, &command);
            cui_buffer_read_length_encoded_wchar_string(&read_position, &buffer_size, &text, NULL);
            cui_render_simple_text(&command->bounds, &command->color, command->font, text);
        }
        break;
    case _cui_render_command_complex_text:
        {
            unsigned char const * read_position = static_cast<unsigned char const *>(data_ptr);
            unsigned int buffer_size = header->size;
            s_cui_render_complex_text_command const * command = NULL;
            wchar_t const * text = NULL;
            cui_buffer_get_read_ptr(&read_position, &buffer_size, &command);
            cui_buffer_read_length_encoded_wchar_string(&read_position, &buffer_size, &text, NULL);
            cui_render_complex_text(
                &command->bounds,
                &command->color,
                command->font,
                command->justification,
                command->drop_shadow_style,
                &command->drop_shadow_color,
                command->use_wrapping,
                command->use_ellipses,
                &command->rotation_origin,
                command->rotation_angle,
                command->scale,
                text);
        }
        break;
    case _cui_render_command_debug_text:
        {
            unsigned char const * read_position = static_cast<unsigned char const *>(data_ptr);
            unsigned int buffer_size = header->size;
            s_cui_render_debug_text_command const * command = NULL;
            char const * text = NULL;
            cui_buffer_get_read_ptr(&read_position, &buffer_size, &command);
            cui_buffer_read_length_encoded_char_string(&read_position, &buffer_size, &text, NULL);
            cui_render_debug_text(&command->color, text);
        }
        break;
    case _cui_render_command_debug_rect:
        {
            s_cui_render_debug_rect_command const * command = static_cast<s_cui_render_debug_rect_command const *>(data_ptr);
            cui_render_debug_rect(&command->coords, &command->color);
        }
        break;
    case _cui_render_command_explicitly_shaded_quad:
        {
            unsigned char const * read_position = static_cast<unsigned char const *>(data_ptr);
            unsigned int buffer_size = header->size;
            s_cui_render_explicitly_shaded_quad_command const * command = NULL;
            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> constants;
            cui_buffer_get_read_ptr(&read_position, &buffer_size, &command);
            read_explicit_shader_constant_list(&read_position, &buffer_size, &constants);
            cui_render_explicitly_shaded_quad(
                &command->coords,
                &command->color,
                command->texture0,
                command->texture1,
                &command->tex_coords,
                false,
                command->shader_id,
                &constants);
        }
        break;
    case _cui_render_command_emblem:
        {
            s_cui_render_emblem_command const * command = static_cast<s_cui_render_emblem_command const *>(data_ptr);
            cui_render_emblem(
                &command->coords,
                command->emblem_type,
                command->emblem_index,
                &command->primary_color,
                &command->secondary_color,
                &command->background_color,
                command->emblem_flags,
                &command->tex_coords);
        }
        break;
    case _cui_render_command_custom_bitmap:
        {
            s_cui_render_custom_bitmap_command const * command = static_cast<s_cui_render_custom_bitmap_command const *>(data_ptr);
            cui_render_textured_quad(
                &command->coords,
                &command->color,
                command->custom_bitmap->get_texture_ref(),
                &command->tex_coords);
        }
        break;
    case _cui_render_command_explicitly_shaded_custom_bitmap:
        {
            unsigned char const * read_position = static_cast<unsigned char const *>(data_ptr);
            unsigned int buffer_size = header->size;
            s_cui_render_explicitly_shaded_custom_bitmap_command const * command = NULL;
            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> constants;
            cui_buffer_get_read_ptr(&read_position, &buffer_size, &command);
            read_explicit_shader_constant_list(&read_position, &buffer_size, &constants);
            cui_render_explicitly_shaded_quad(
                &command->coords,
                &command->color,
                command->custom_bitmap->get_texture_ref(),
                command->texture,
                &command->tex_coords,
                false,
                command->shader_id,
                &constants);
        }
        break;
    case _cui_render_command_begin_container:
        {
            if (render_debug_pix_events)
            {
                s_cui_render_debug_widget_name_command const * cmd = static_cast<s_cui_render_debug_widget_name_command const *>(data_ptr);
                c_static_string<128> event_label("widget ");
                event_label.append(string_id_get_string_const(cmd->name));
                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], event_label.get_string());
            }
        }
        break;
    case _cui_render_command_end_container:
        {
            RASTERIZER_PIX_END_EVENT();
        }
        break;
    default:
        handled = false;
        break;
    }

    return handled;
}

void c_cui_render_command_renderer::push_model_view_matrix(void)
{
    memcpy(&m_model_view_matrix_stack[m_model_view_matrix_stack.push()], &m_current_model_view_matrix, sizeof(m_current_model_view_matrix));
}

void c_cui_render_command_renderer::clear_model_view_matrix(void)
{
    memcpy(&m_current_model_view_matrix, global_identity4x3, sizeof(m_current_model_view_matrix));
    cui_render_set_model_view_matrix(global_identity4x3);
}

void c_cui_render_command_renderer::load_model_view_matrix(real_matrix4x3 const * matrix)
{
    memcpy(&m_current_model_view_matrix, matrix, sizeof(m_current_model_view_matrix));
    cui_render_set_model_view_matrix(matrix);
}

void c_cui_render_command_renderer::load_default_camera_model_view_matrix(void)
{
    assert_tag_debug_untracked_jul_11_2011(273, m_view);
    load_model_view_matrix(m_view->get_default_camera_matrix());
}

void c_cui_render_command_renderer::load_2d_camera_model_view_matrix(void)
{
    assert_tag_debug_untracked_jul_11_2011(280, m_view);
    load_model_view_matrix(m_view->get_2d_camera_matrix());
}

void c_cui_render_command_renderer::load_3d_camera_model_view_matrix(void)
{
    assert_tag_debug_untracked_jul_11_2011(287, m_view);
    load_model_view_matrix(m_view->get_3d_camera_matrix());
}

void c_cui_render_command_renderer::multiply_model_view_matrix(real_matrix4x3 const * matrix)
{
    matrix4x3_multiply(&m_current_model_view_matrix, matrix, &m_current_model_view_matrix);
    cui_render_set_model_view_matrix(&m_current_model_view_matrix);
}

void c_cui_render_command_renderer::translate_model_view_matrix(real_point3d const * point)
{
    real_matrix4x3 translation;
    matrix4x3_translation(&translation, point);
    matrix4x3_multiply(&m_current_model_view_matrix, &translation, &m_current_model_view_matrix);
    cui_render_set_model_view_matrix(&m_current_model_view_matrix);
}

void c_cui_render_command_renderer::pop_model_view_matrix(void)
{
    memcpy(&m_current_model_view_matrix, &m_model_view_matrix_stack[m_model_view_matrix_stack.top()], sizeof(m_current_model_view_matrix));
    m_model_view_matrix_stack.pop();
    cui_render_set_model_view_matrix(&m_current_model_view_matrix);
}

void c_cui_render_command_renderer::push_projection_matrix(void)
{
    memcpy(&m_projection_matrix_stack[m_projection_matrix_stack.push()], &m_current_projection_matrix, sizeof(m_current_projection_matrix));
}

void c_cui_render_command_renderer::load_default_projection_matrix(void)
{
    assert_tag_debug_untracked_jul_11_2011(325, m_view);
    memcpy(&m_current_projection_matrix, m_view->get_default_projection_matrix(), sizeof(m_current_projection_matrix));
    cui_render_set_projection_matrix(m_current_projection_matrix.elements);
}

void c_cui_render_command_renderer::load_perspective_projection_matrix(void)
{
    assert_tag_debug_untracked_jul_11_2011(333, m_view);
    memcpy(&m_current_projection_matrix, m_view->get_perspective_projection_matrix(), sizeof(m_current_projection_matrix));
    cui_render_set_projection_matrix(m_current_projection_matrix.elements);
}

void c_cui_render_command_renderer::load_orthographic_projection_matrix(void)
{
    assert_tag_debug_untracked_jul_11_2011(341, m_view);
    memcpy(&m_current_projection_matrix, m_view->get_orthographic_projection_matrix(), sizeof(m_current_projection_matrix));
    cui_render_set_projection_matrix(m_current_projection_matrix.elements);
}

void c_cui_render_command_renderer::pop_projection_matrix(void)
{
    memcpy(&m_current_projection_matrix, &m_projection_matrix_stack[m_projection_matrix_stack.top()], sizeof(m_current_projection_matrix));
    m_projection_matrix_stack.pop();
    cui_render_set_projection_matrix(m_current_projection_matrix.elements);
}

c_cui_render_buffer_renderer::c_cui_render_buffer_renderer(
    c_cui_render_views * views,
    c_cui_render_command_renderer * command_renderer) :
    m_views(views),
    m_command_renderer(command_renderer),
    m_surface_allocator(static_cast<e_surface>(19))
{
    assert_tag_debug_untracked_jul_11_2011(365, m_views);
    assert_tag_debug_untracked_jul_11_2011(366, m_command_renderer);
}

c_cui_render_buffer_iterator c_cui_render_buffer_renderer::render(
    e_surface surface,
    c_cui_render_buffer_iterator begin,
    c_cui_render_buffer_iterator end)
{
    c_cui_render_buffer_iterator result;
    m_command_renderer->load_default_camera_model_view_matrix();
    m_command_renderer->load_default_projection_matrix();
    result = render(0, surface, begin, end, NULL);
    assert_tag_debug_untracked_jul_11_2011(382, !m_surface_allocator.get_texture_count());
    assert_tag_debug_untracked_jul_11_2011(383, !m_surface_allocator.get_surface_count());
    return result;
}

c_cui_render_buffer_iterator c_cui_render_buffer_renderer::render(
    long depth,
    e_surface surface,
    c_cui_render_buffer_iterator begin,
    c_cui_render_buffer_iterator end,
    real_rectangle2d const * rect)
{
    c_cui_render_buffer_iterator iterator = begin;
    e_render_target_type render_target_type = depth == 0 ? _render_target_type_surface : _render_target_type_offscreen;
    unsigned int texture_count = 0;
    c_cui_render_view const * old_view = NULL;
    c_cui_render_view const * active_view = NULL;

    while (iterator != end)
    {
        if (iterator->type == _cui_render_command_begin_explicit_shader)
        {
            s_cui_render_begin_explicit_shader_command const * command = static_cast<s_cui_render_begin_explicit_shader_command const *>(iterator.get_data());
            if (texture_count < 128)
            {
                ++iterator;
                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "offscreen");
                iterator = render(depth + 1, surface, iterator, end, &command->coords);
                RASTERIZER_PIX_END_EVENT();
                ++texture_count;
            }
            else
            {
                iterator = find_end_explicit_shader(iterator, end);
                if (iterator != end)
                {
                    ++iterator;
                }
            }
        }
        else if (iterator->type == _cui_render_command_texture_camera || iterator->type == _cui_render_command_explicitly_shaded_texture_camera)
        {
            s_cui_render_texture_camera_command const * command = static_cast<s_cui_render_texture_camera_command const *>(iterator.get_data());
            if (texture_count + 3 < 128)
            {
                m_command_renderer->push_projection_matrix();
                m_command_renderer->push_model_view_matrix();
                emblem_set_render_constants_from_user_interface(&command->emblem_info);
                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "texture camera");
                render_texture_camera(command);
                RASTERIZER_PIX_END_EVENT();
                m_command_renderer->pop_model_view_matrix();
                m_command_renderer->pop_projection_matrix();
                set_render_target(surface, render_target_type, rect);
                ++texture_count;
            }
            ++iterator;
        }
        else if (iterator->type == _cui_render_command_texture_camera_snapshot)
        {
            s_cui_render_texture_camera_snapshot_command const * command = static_cast<s_cui_render_texture_camera_snapshot_command const *>(iterator.get_data());
            if (texture_count + 3 < 128 && !command->custom_bitmap->is_ready())
            {
                m_command_renderer->push_projection_matrix();
                m_command_renderer->push_model_view_matrix();
                emblem_set_render_constants_from_user_interface(&command->emblem_info);
                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "texture camera snapshot");
                render_texture_camera_snapshot(command);
                RASTERIZER_PIX_END_EVENT();
                m_command_renderer->pop_model_view_matrix();
                m_command_renderer->pop_projection_matrix();
                set_render_target(surface, render_target_type, rect);
            }
            ++iterator;
        }
        else if (iterator->type == _cui_render_command_background_blur)
        {
            s_cui_render_background_blur_command const * command = static_cast<s_cui_render_background_blur_command const *>(iterator.get_data());
            if (texture_count + 3 < 128)
            {
                m_command_renderer->push_projection_matrix();
                m_command_renderer->push_model_view_matrix();
                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "background blur");
                render_background_blur(surface, command);
                RASTERIZER_PIX_END_EVENT();
                m_command_renderer->pop_model_view_matrix();
                m_command_renderer->pop_projection_matrix();
                set_render_target(surface, render_target_type, rect);
                ++texture_count;
            }
            ++iterator;
        }
        else
        {
            if (iterator->type == _cui_render_command_end_screen || iterator->type == _cui_render_command_end_explicit_shader)
            {
                break;
            }
            else
            {
                ++iterator;
            }
        }
    }

    set_render_target(surface, render_target_type, rect);

    if (depth != 0)
    {
        old_view = m_command_renderer->get_view();
        active_view = depth != 0 ? m_views->get_offscreen_surface_view() : m_views->get_window_view();
        m_command_renderer->push_model_view_matrix();
        if (active_view != old_view)
        {
            m_command_renderer->push_projection_matrix();
            m_command_renderer->set_view(active_view);
            m_command_renderer->load_default_projection_matrix();
        }
        m_command_renderer->load_default_camera_model_view_matrix();
    }

    unsigned int resolved_texture_index = 0;
    iterator = begin;
    while (iterator != end)
    {
        if (iterator->type == _cui_render_command_begin_explicit_shader)
        {
            render_resolved_explicit_shader(texture_count - resolved_texture_index - 1, iterator.get_header());
            ++resolved_texture_index;
            iterator = find_end_explicit_shader(iterator, end);
            if (iterator != end)
            {
                ++iterator;
            }
        }
        else if (iterator->type == _cui_render_command_texture_camera)
        {
            render_resolved_texture_camera(texture_count - resolved_texture_index - 1, iterator.get_header());
            ++resolved_texture_index;
            ++iterator;
        }
        else if (iterator->type == _cui_render_command_explicitly_shaded_texture_camera)
        {
            render_explicitly_shaded_resolved_texture_camera(texture_count - resolved_texture_index - 1, iterator.get_header());
            ++resolved_texture_index;
            ++iterator;
        }
        else if (iterator->type == _cui_render_command_background_blur)
        {
            s_cui_render_background_blur_command const * command = static_cast<s_cui_render_background_blur_command const *>(iterator.get_data());
            render_resolved_background_blur(surface, command, texture_count - resolved_texture_index - 1);
            ++resolved_texture_index;
            ++iterator;
        }
        else if (iterator->type == _cui_render_command_end_screen || iterator->type == _cui_render_command_end_explicit_shader)
        {
            ++iterator;
            break;
        }
        else
        {
            m_command_renderer->render(iterator.get_header());
            ++iterator;
        }
    }

    m_surface_allocator.release_textures(texture_count);

    if (depth != 0)
    {
        assert_tag_debug_untracked_jul_11_2011(607, rect);
        allocate_and_resolve_texture(rect);
        m_command_renderer->pop_model_view_matrix();
        if (active_view != old_view)
        {
            m_command_renderer->set_view(old_view);
            m_command_renderer->pop_projection_matrix();
        }
    }

    return iterator;
}

void c_cui_render_buffer_renderer::render_texture_camera(s_cui_render_texture_camera_command const * command)
{
    c_cui_render_surface_allocator local_surface_allocator(_surface_depth_stencil);
    real_rectangle2d const * coords = &command->coords;
    int final_texture_width = static_cast<int>((coords->x1 - coords->x0) * cui_render_get_horizontal_scale(true));
    int final_texture_height = static_cast<int>(coords->y1 - coords->y0);

    short_rectangle2d resolve_rect = { 0 };
    resolve_rect.x1 = static_cast<unsigned short>(ROUND_UP_TO_POWER_OF_TWO(static_cast<unsigned int>(final_texture_width), GPU_TEXTURE_TILE_DIMENSION));
    resolve_rect.y1 = static_cast<unsigned short>(ROUND_UP_TO_POWER_OF_TWO(static_cast<unsigned int>(final_texture_height), GPU_TEXTURE_TILE_DIMENSION));

    D3DFORMAT alias_surface_format = static_cast<D3DFORMAT>(MAKESRGBFMT(D3DFMT_A8B8G8R8));
    D3DFORMAT albedo_srgb_texture_format = static_cast<D3DFORMAT>(MAKE_GOOD_SRGB_FMT(D3DFMT_A8B8G8R8));

    c_cui_render_surface_allocator::s_surface_allocation * render_accumulation_surface = m_surface_allocator.allocate_surface(resolve_rect.x1, resolve_rect.y1, D3DFMT_A8B8G8R8);
    c_cui_render_surface_allocator::s_surface_allocation * albedo_surface_allocation = m_surface_allocator.allocate_alias_surface(resolve_rect.x1, resolve_rect.y1, alias_surface_format);
    c_cui_render_surface_allocator::s_surface_allocation * depth_stencil_surface = m_surface_allocator.allocate_depth_stencil_surface(resolve_rect.x1, resolve_rect.y1, D3DFMT_D24FS8);
    c_cui_render_surface_allocator::s_surface_allocation * normal_surface = m_surface_allocator.allocate_surface(
        resolve_rect.x1,
        resolve_rect.y1,
        static_cast<D3DFORMAT>(MAKED3DFMT(GPUTEXTUREFORMAT_2_10_10_10, GPUENDIAN_8IN32, TRUE, GPUSIGN_ALL_UNSIGNED, GPUNUMFORMAT_FRACTION, GPUSWIZZLE_ABGR)));

    unsigned int texture_width_aligned = ROUND_UP_TO_POWER_OF_TWO(final_texture_width, GPU_TEXTURE_TILE_DIMENSION);
    unsigned int rounded_height = ROUND_UP_TO_POWER_OF_TWO(final_texture_height, GPU_TEXTURE_TILE_DIMENSION);

    c_cui_render_surface_allocator::s_texture_allocation * accum_buffer_texture = m_surface_allocator.allocate_texture(texture_width_aligned, rounded_height, D3DFMT_A8B8G8R8);
    c_cui_render_surface_allocator::s_texture_allocation * albedo_texture = m_surface_allocator.allocate_alias_texture(texture_width_aligned, rounded_height, albedo_srgb_texture_format);
    c_cui_render_surface_allocator::s_texture_allocation * normal_texture = local_surface_allocator.allocate_texture(
        texture_width_aligned,
        rounded_height,
        static_cast<D3DFORMAT>(MAKED3DFMT(GPUTEXTUREFORMAT_2_10_10_10, GPUENDIAN_8IN32, TRUE, GPUSIGN_ALL_UNSIGNED, GPUNUMFORMAT_FRACTION, GPUSWIZZLE_ABGR)));
    c_cui_render_surface_allocator::s_texture_allocation * depth_texture_allocation = local_surface_allocator.allocate_texture(texture_width_aligned, rounded_height, D3DFMT_D24FS8);

    if (render_accumulation_surface && render_accumulation_surface->valid &&
        accum_buffer_texture && accum_buffer_texture->valid &&
        albedo_surface_allocation && albedo_surface_allocation->valid &&
        albedo_texture && albedo_texture->valid &&
        normal_surface && normal_surface->valid &&
        normal_texture && normal_texture->valid &&
        depth_stencil_surface && depth_stencil_surface->valid &&
        depth_texture_allocation && depth_texture_allocation->valid)
    {
        cui_render_texture_camera(
            &render_accumulation_surface->d3d_surface,
            accum_buffer_texture->texture_ref,
            &albedo_surface_allocation->d3d_surface,
            albedo_texture->texture_ref,
            &normal_surface->d3d_surface,
            normal_texture->texture_ref,
            &depth_stencil_surface->d3d_surface,
            depth_texture_allocation->texture_ref,
            &command->camera_position,
            &command->camera_forward,
            &command->camera_up,
            command->vertical_fov,
            command->pixel_aspect_ratio,
            command->exposure,
            command->illum_scale,
            command->near_plane,
            command->far_plane,
            command->alpha_matte_distance,
            command->render_flags);

        XGSetTextureHeader(
            final_texture_width,
            final_texture_height,
            1,
            0,
            D3DFMT_A8B8G8R8,
            0,
            0,
            XGHEADER_CONTIGUOUS_MIP_OFFSET,
            0,
            &accum_buffer_texture->d3d_texture,
            NULL,
            NULL);
        XGOffsetResourceAddress(&accum_buffer_texture->d3d_texture, reinterpret_cast<void *>(accum_buffer_texture->offset));
    }

    local_surface_allocator.release_texture();
    local_surface_allocator.release_texture();
    m_surface_allocator.release_alias_texture();
    m_surface_allocator.release_surfaces(2);
    m_surface_allocator.release_alias_surface();
    m_surface_allocator.release_surface();
}

void c_cui_render_buffer_renderer::render_texture_camera_snapshot(s_cui_render_texture_camera_snapshot_command const * command)
{
    c_cui_render_surface_allocator local_surface_allocator(_surface_depth_stencil);
    real_rectangle2d const * coords = &command->coords;
    int final_texture_width = static_cast<int>(coords->x1 - coords->x0);
    int final_texture_height = static_cast<int>(coords->y1 - coords->y0);

    short_rectangle2d resolve_rect = { 0 };
    resolve_rect.x1 = static_cast<unsigned short>(ROUND_UP_TO_POWER_OF_TWO(static_cast<unsigned int>(final_texture_width), GPU_TEXTURE_TILE_DIMENSION));
    resolve_rect.y1 = static_cast<unsigned short>(ROUND_UP_TO_POWER_OF_TWO(static_cast<unsigned int>(final_texture_height), GPU_TEXTURE_TILE_DIMENSION));

    assert_tag_debug_untracked_jul_11_2011(746, command->custom_bitmap->get_width() == ROUND_UP_TO_POWER_OF_TWO(final_texture_width, GPU_TEXTURE_TILE_DIMENSION));
    assert_tag_debug_untracked_jul_11_2011(747, command->custom_bitmap->get_height() == ROUND_UP_TO_POWER_OF_TWO(final_texture_height, GPU_TEXTURE_TILE_DIMENSION));

    D3DFORMAT alias_surface_format = static_cast<D3DFORMAT>(MAKESRGBFMT(D3DFMT_A8B8G8R8));
    D3DFORMAT albedo_srgb_texture_format = D3DFMT_A8B8G8R8;

    c_cui_render_surface_allocator::s_surface_allocation * render_accumulation_surface = m_surface_allocator.allocate_surface(resolve_rect.x1, resolve_rect.y1, D3DFMT_A8B8G8R8);
    c_cui_render_surface_allocator::s_surface_allocation * albedo_surface_allocation = m_surface_allocator.allocate_alias_surface(resolve_rect.x1, resolve_rect.y1, alias_surface_format);
    c_cui_render_surface_allocator::s_surface_allocation * depth_stencil_surface = m_surface_allocator.allocate_depth_stencil_surface(resolve_rect.x1, resolve_rect.y1, D3DFMT_D24FS8);
    c_cui_render_surface_allocator::s_surface_allocation * normal_surface = m_surface_allocator.allocate_surface(
        resolve_rect.x1,
        resolve_rect.y1,
        static_cast<D3DFORMAT>(MAKED3DFMT(GPUTEXTUREFORMAT_2_10_10_10, GPUENDIAN_8IN32, TRUE, GPUSIGN_ALL_UNSIGNED, GPUNUMFORMAT_FRACTION, GPUSWIZZLE_ABGR)));

    unsigned int texture_width_aligned = ROUND_UP_TO_POWER_OF_TWO(final_texture_width, GPU_TEXTURE_TILE_DIMENSION);
    unsigned int rounded_height = ROUND_UP_TO_POWER_OF_TWO(final_texture_height, GPU_TEXTURE_TILE_DIMENSION);

    c_cui_render_surface_allocator::s_texture_allocation * accum_buffer_texture = m_surface_allocator.allocate_texture(texture_width_aligned, rounded_height, D3DFMT_A8B8G8R8);
    c_cui_render_surface_allocator::s_texture_allocation * albedo_texture = m_surface_allocator.allocate_alias_texture(texture_width_aligned, rounded_height, albedo_srgb_texture_format);
    c_cui_render_surface_allocator::s_texture_allocation * normal_texture = local_surface_allocator.allocate_texture(
        texture_width_aligned,
        rounded_height,
        static_cast<D3DFORMAT>(MAKED3DFMT(GPUTEXTUREFORMAT_2_10_10_10, GPUENDIAN_8IN32, TRUE, GPUSIGN_ALL_UNSIGNED, GPUNUMFORMAT_FRACTION, GPUSWIZZLE_ABGR)));
    c_cui_render_surface_allocator::s_texture_allocation * depth_texture_allocation = local_surface_allocator.allocate_texture(texture_width_aligned, rounded_height, D3DFMT_D24FS8);

    if (render_accumulation_surface && render_accumulation_surface->valid &&
        accum_buffer_texture && accum_buffer_texture->valid &&
        albedo_surface_allocation && albedo_surface_allocation->valid &&
        albedo_texture && albedo_texture->valid &&
        normal_surface && normal_surface->valid &&
        normal_texture && normal_texture->valid &&
        depth_stencil_surface && depth_stencil_surface->valid &&
        depth_texture_allocation && depth_texture_allocation->valid)
    {
        cui_render_texture_camera(
            &render_accumulation_surface->d3d_surface,
            accum_buffer_texture->texture_ref,
            &albedo_surface_allocation->d3d_surface,
            albedo_texture->texture_ref,
            &normal_surface->d3d_surface,
            normal_texture->texture_ref,
            &depth_stencil_surface->d3d_surface,
            depth_texture_allocation->texture_ref,
            &command->camera_position,
            &command->camera_forward,
            &command->camera_up,
            command->vertical_fov,
            command->pixel_aspect_ratio,
            command->exposure,
            command->illum_scale,
            command->near_plane,
            command->far_plane,
            command->alpha_matte_distance,
            command->render_flags);

        unsigned long fence = c_rasterizer::insert_fence();
        c_rasterizer::block_on_fence(fence);

        XGSetTextureHeader(
            final_texture_width,
            final_texture_height,
            1,
            0,
            D3DFMT_A8B8G8R8,
            0,
            0,
            XGHEADER_CONTIGUOUS_MIP_OFFSET,
            0,
            &accum_buffer_texture->d3d_texture,
            NULL,
            NULL);
        XGOffsetResourceAddress(&accum_buffer_texture->d3d_texture, reinterpret_cast<void *>(accum_buffer_texture->offset));

        POINT dest_origin = { 0, 0 };
        XGTEXTURE_DESC source_desc;
        XGTEXTURE_DESC dest_desc;
        XGGetTextureDesc(&accum_buffer_texture->d3d_texture, 0, &source_desc);
        XGGetTextureDesc(command->custom_bitmap->get_texture(), 0, &dest_desc);

        RECT copy_rect = { 0, 0, static_cast<LONG>(source_desc.WidthInBlocks), static_cast<LONG>(source_desc.HeightInBlocks) };
        D3DLOCKED_RECT locked_source;
        D3DLOCKED_RECT target_locked_rect;
        accum_buffer_texture->d3d_texture.LockRect(0, &locked_source, NULL, D3DLOCK_READONLY);
        command->custom_bitmap->get_texture()->LockRect(0, &target_locked_rect, NULL, 0);

        XGUntileSurface(
            target_locked_rect.pBits,
            target_locked_rect.Pitch,
            &dest_origin,
            locked_source.pBits,
            locked_source.Pitch / source_desc.BytesPerBlock,
            source_desc.HeightInBlocks,
            &copy_rect,
            dest_desc.BytesPerBlock);

        command->custom_bitmap->get_texture()->UnlockRect(0);
        accum_buffer_texture->d3d_texture.UnlockRect(0);
        command->custom_bitmap->set_ready(true);
    }

    local_surface_allocator.release_texture();
    local_surface_allocator.release_texture();
    m_surface_allocator.release_alias_texture();
    m_surface_allocator.release_texture();
    m_surface_allocator.release_surfaces(2);
    m_surface_allocator.release_alias_surface();
    m_surface_allocator.release_surface();
}

void c_cui_render_buffer_renderer::render_background_blur(
    e_surface surface,
    s_cui_render_background_blur_command const * command)
{
    c_render_surface * render_surface = c_render_surfaces_interface::get_render_surface(surface);
    if (render_surface)
    {
        s_surface_description const & backbuffer_desc = render_surface->get_surface_description();
        long source_width = backbuffer_desc.m_texture_width;
        long screen_height = backbuffer_desc.m_texture_height;
        short_rectangle2d bounds = { 0 };
        bounds.x1 = static_cast<short>(ROUND_UP_TO_POWER_OF_TWO(source_width / 4, GPU_TEXTURE_TILE_DIMENSION));
        bounds.y1 = static_cast<short>(ROUND_UP_TO_POWER_OF_TWO(screen_height / 4, GPU_TEXTURE_TILE_DIMENSION));

        D3DFORMAT surface_format = static_cast<D3DFORMAT>(MAKESRGBFMT(D3DFMT_A8B8G8R8));
        D3DFORMAT blur_texture_format = D3DFMT_A8R8G8B8;

        c_cui_render_surface_allocator::s_surface_allocation * pass_surface_a = m_surface_allocator.allocate_surface(bounds.x1, bounds.y1, surface_format);
        c_cui_render_surface_allocator::s_surface_allocation * second_surface = m_surface_allocator.allocate_surface(bounds.x1, bounds.y1, surface_format);
        c_cui_render_surface_allocator::s_texture_allocation * temp_tex_a = m_surface_allocator.allocate_texture(bounds.x1, bounds.y1, blur_texture_format);
        c_cui_render_surface_allocator::s_texture_allocation * temp_tex_b = m_surface_allocator.allocate_texture(bounds.x1, bounds.y1, blur_texture_format);
        c_cui_render_surface_allocator::s_texture_allocation * resolved_allocation = m_surface_allocator.allocate_texture(source_width, screen_height, D3DFMT_X8R8G8B8);

        if (second_surface && second_surface->valid &&
            pass_surface_a && pass_surface_a->valid &&
            temp_tex_b && temp_tex_b->valid &&
            temp_tex_a && temp_tex_a->valid &&
            resolved_allocation && resolved_allocation->valid)
        {
            c_screen_postprocess::setup_rasterizer_for_postprocess(false);
            c_surface::set_resolve_surface(0, surface);
            c_surface::resolve(resolved_allocation->texture_ref, 0);
            c_screen_postprocess::blur_surface_explicit(
                command->horizontal_blur_size,
                command->vertical_blur_size,
                resolved_allocation->texture_ref,
                &second_surface->d3d_surface,
                temp_tex_b->texture_ref,
                &pass_surface_a->d3d_surface,
                temp_tex_a->texture_ref);
        }

        m_surface_allocator.release_textures(2);
        m_surface_allocator.release_surfaces(2);
    }
}

void c_cui_render_buffer_renderer::set_render_target(
    e_surface surface,
    e_render_target_type target_type,
    real_rectangle2d const * bounds)
{
    if (target_type == _render_target_type_surface)
    {
        c_surface::set_all(_surface_disable, surface, _surface_disable, _surface_disable, _surface_disable);
    }
    else
    {
        c_surface::set_all(_surface_disable, static_cast<e_surface>(19), _surface_disable, _surface_disable, _surface_disable);
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
        c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_off);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_scissor_rect(NULL);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_rasterizer_states::set_color_write_enable(0, 15);
        c_rasterizer_states::set_alpha_to_coverage_enabled(false, 0);
        c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
        short_rectangle2d resolve_rect;
        get_resolve_rect(bounds, &resolve_rect);
        c_rasterizer::clear(15, 0xFF000000, 0.0f, 0, &resolve_rect);
    }
}

void c_cui_render_buffer_renderer::allocate_and_resolve_texture(real_rectangle2d const * bounds)
{
    int texture_width = static_cast<int>((bounds->x1 - bounds->x0) > 1.0f ? (bounds->x1 - bounds->x0) : 1.0f);
    int pixel_height = static_cast<int>((bounds->y1 - bounds->y0) > 1.0f ? (bounds->y1 - bounds->y0) : 1.0f);

    int rounded_w = ROUND_UP_TO_POWER_OF_TWO(texture_width, GPU_TEXTURE_TILE_DIMENSION);
    int rounded_h = ROUND_UP_TO_POWER_OF_TWO(pixel_height, GPU_TEXTURE_TILE_DIMENSION);
    D3DFORMAT fmt = D3DFMT_A8R8G8B8;
    c_cui_render_surface_allocator::s_texture_allocation * texture_allocation = m_surface_allocator.allocate_texture(
        rounded_w,
        rounded_h,
        fmt);

    if (texture_allocation && texture_allocation->valid)
    {
        short_rectangle2d resolve_rect = { 0 };
        resolve_rect.x1 = static_cast<unsigned short>(ROUND_UP_TO_POWER_OF_TWO(static_cast<unsigned int>(texture_width), GPU_TEXTURE_TILE_DIMENSION));
        resolve_rect.y1 = static_cast<unsigned short>(ROUND_UP_TO_POWER_OF_TWO(static_cast<unsigned int>(pixel_height), GPU_TEXTURE_TILE_DIMENSION));

        c_render_surface * dest_surface = c_render_surfaces_interface::get_render_surface(static_cast<e_surface>(19));
        s_surface_description const & surface_description = dest_surface->get_surface_description();
        resolve_rect.x1 = static_cast<short>(resolve_rect.x1 > surface_description.m_surface_width ? surface_description.m_surface_width : resolve_rect.x1);
        resolve_rect.y1 = static_cast<short>(resolve_rect.y1 > surface_description.m_surface_height ? surface_description.m_surface_height : resolve_rect.y1);

        c_surface::set_resolve_surface(0, static_cast<e_surface>(19));
        c_surface::resolve(texture_allocation->texture_ref, 0, &resolve_rect, 0, 0);

        D3DFORMAT resolve_format = D3DFMT_A8R8G8B8;
        XGSetTextureHeader(
            texture_width,
            pixel_height,
            1,
            0,
            resolve_format,
            0,
            0,
            XGHEADER_CONTIGUOUS_MIP_OFFSET,
            0,
            &texture_allocation->d3d_texture,
            NULL,
            NULL);
        XGOffsetResourceAddress(&texture_allocation->d3d_texture, reinterpret_cast<void *>(texture_allocation->offset));
    }
}

void c_cui_render_buffer_renderer::render_resolved_explicit_shader(
    long texture_index,
    s_cui_render_command_header const * command_header)
{
    assert_tag_debug_untracked_jul_11_2011(1012, command_header->type == _cui_render_command_type_begin_explict_shader);

    unsigned int texture_count = m_surface_allocator.get_texture_count();
    if (texture_index >= 0 && static_cast<unsigned int>(texture_index) < texture_count)
    {
        unsigned int allocated_texture_index = texture_count - texture_index - 1;
        c_cui_render_surface_allocator::s_texture_allocation * texture_allocation = m_surface_allocator.get_texture(allocated_texture_index);
        if (texture_allocation->valid)
        {
            real_rectangle2d texture_coordinates;
            texture_coordinates.x0 = 0.0f;
            texture_coordinates.x1 = 1.0f;
            texture_coordinates.y0 = 0.0f;
            texture_coordinates.y1 = 1.0f;
            unsigned char const * read_position = static_cast<unsigned char const *>(cui_render_command_get_data(command_header));
            unsigned int buffer_size = command_header->size;
            s_cui_render_begin_explicit_shader_command const * command = NULL;
            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> constants;
            cui_buffer_get_read_ptr(&read_position, &buffer_size, &command);
            read_explicit_shader_constant_list(&read_position, &buffer_size, &constants);

            cui_render_explicitly_shaded_quad(
                &command->coords,
                &command->color,
                texture_allocation->texture_ref,
                command->texture,
                &texture_coordinates,
                true,
                command->shader_id,
                &constants);
        }
    }
}

void c_cui_render_buffer_renderer::render_resolved_texture_camera(
    long texture_index,
    s_cui_render_command_header const * command_header)
{
    assert_tag_debug_untracked_jul_11_2011(1044, command_header->type == _cui_render_command_type_texture_camera);

    unsigned int texture_count = m_surface_allocator.get_texture_count();
    if (texture_index >= 0 && static_cast<unsigned int>(texture_index) < texture_count)
    {
        unsigned int allocated_texture_index;
        c_cui_render_surface_allocator::s_texture_allocation * texture_allocation;
        allocated_texture_index = texture_count - texture_index - 1;
        texture_allocation = m_surface_allocator.get_texture(allocated_texture_index);
        if (texture_allocation->valid)
        {
            s_cui_render_texture_camera_command const * command = static_cast<s_cui_render_texture_camera_command const *>(cui_render_command_get_data(command_header));
            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> constants;
            real_rectangle2d texture_coordinates;
            texture_coordinates.x0 = 0.0f;
            texture_coordinates.x1 = 1.0f;
            texture_coordinates.y0 = 0.0f;
            texture_coordinates.y1 = 1.0f;

            cui_render_explicitly_shaded_quad(
                &command->coords,
                &command->color,
                texture_allocation->texture_ref,
                c_rasterizer_texture_ref(),
                &texture_coordinates,
                false,
                161,
                &constants);
        }
    }
}

void c_cui_render_buffer_renderer::render_explicitly_shaded_resolved_texture_camera(
    long texture_index,
    s_cui_render_command_header const * command_header)
{
    assert_tag_debug_untracked_jul_11_2011(1072, command_header->type == _cui_render_command_type_explicitly_shaded_texture_camera);

    unsigned int texture_count = m_surface_allocator.get_texture_count();
    if (texture_index >= 0 && static_cast<unsigned int>(texture_index) < texture_count)
    {
        unsigned int allocated_texture_index;
        c_cui_render_surface_allocator::s_texture_allocation * texture_allocation;
        allocated_texture_index = texture_count - texture_index - 1;
        texture_allocation = m_surface_allocator.get_texture(allocated_texture_index);
        if (texture_allocation->valid)
        {
            unsigned char const * read_position = static_cast<unsigned char const *>(cui_render_command_get_data(command_header));
            unsigned int buffer_size = command_header->size;
            s_cui_render_explicitly_shaded_texture_camera_command const * command = NULL;
            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> constants;
            real_rectangle2d texture_coordinates;
            texture_coordinates.x0 = 0.0f;
            texture_coordinates.x1 = 1.0f;
            texture_coordinates.y0 = 0.0f;
            texture_coordinates.y1 = 1.0f;

            cui_buffer_get_read_ptr(&read_position, &buffer_size, &command);
            read_explicit_shader_constant_list(&read_position, &buffer_size, &constants);

            cui_render_explicitly_shaded_quad(
                &command->coords,
                &command->color,
                texture_allocation->texture_ref,
                command->texture,
                &texture_coordinates,
                false,
                command->shader_id,
                &constants);
        }
    }
}

void c_cui_render_buffer_renderer::render_resolved_background_blur(
    e_surface surface,
    s_cui_render_background_blur_command const * command,
    long texture_index)
{
    unsigned int texture_count = m_surface_allocator.get_texture_count();
    if (texture_index >= 0 && static_cast<unsigned int>(texture_index) < texture_count)
    {
        c_render_surface * dest_surface = c_render_surfaces_interface::get_render_surface(surface);
        unsigned int allocated_texture_index = texture_count - texture_index - 1;
        c_cui_render_surface_allocator::s_texture_allocation * texture_allocation = m_surface_allocator.get_texture(allocated_texture_index);
        if (dest_surface && texture_allocation->valid)
        {
            s_surface_description const & surface_description = dest_surface->get_surface_description();
            real_rectangle2d texture_coordinates;
            texture_coordinates.x0 = command->coords.x0 / static_cast<float>(surface_description.m_texture_width);
            texture_coordinates.x1 = command->coords.x1 / static_cast<float>(surface_description.m_texture_width);
            texture_coordinates.y0 = command->coords.y0 / static_cast<float>(surface_description.m_texture_height);
            texture_coordinates.y1 = command->coords.y1 / static_cast<float>(surface_description.m_texture_height);

            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> constants;
            cui_render_explicitly_shaded_quad(
                &command->coords,
                global_real_argb_white,
                texture_allocation->texture_ref,
                c_rasterizer_texture_ref(),
                &texture_coordinates,
                false,
                132,
                &constants);
        }
    }
}

void cui_render(
    e_surface surface,
    e_window_index window_index,
    c_cui_render_buffer * render_buffer,
    bool skip_non_essential)
{
    assert_tag_debug_untracked_jul_11_2011(1152, render_buffer);

    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "cui_render");

    c_cui_render_views views(window_index, static_cast<e_surface>(19));
    c_cui_render_command_renderer command_renderer(views.get_window_view());
    for (c_cui_render_buffer_iterator iter = render_buffer->begin(); iter != render_buffer->end(); )
    {
        s_cui_render_begin_screen_command const * command = static_cast<s_cui_render_begin_screen_command const *>(iter.get_data());
        c_cui_render_buffer_iterator end = render_buffer->end();
        if (!skip_non_essential || command->unknown0)
        {
            c_cui_render_buffer_renderer buffer_renderer(&views, &command_renderer);
            iter = buffer_renderer.render(surface, ++iter, end);
        }
        else
        {
            iter = find_begin_screen(++iter, end);
        }
    }

    RASTERIZER_PIX_END_EVENT();
}

/* ---------- private code */

c_cui_render_buffer_iterator find_end_explicit_shader(
    c_cui_render_buffer_iterator iter,
    c_cui_render_buffer_iterator end)
{
    long nesting = 0;
    c_cui_render_buffer_iterator iterator = iter;
    while (iterator != end)
    {
        if (iterator->type == _cui_render_command_begin_explicit_shader)
        {
            ++nesting;
        }
        else if (iterator->type == _cui_render_command_end_explicit_shader && --nesting == 0)
        {
            break;
        }
        ++iterator;
    }
    return iterator;
}

void get_resolve_rect(real_rectangle2d const * bounds, short_rectangle2d * out_rect)
{
    short const alignment = 8;
    out_rect->x0 = 0;
    out_rect->y0 = 0;
    out_rect->x1 = static_cast<short>((static_cast<int>(bounds->x1 - bounds->x0) + (alignment - 1)) & ~(alignment - 1));
    out_rect->y1 = static_cast<short>((static_cast<int>(bounds->y1 - bounds->y0) + (alignment - 1)) & ~(alignment - 1));
}

void read_explicit_shader_constant_list(
    unsigned char const ** buffer_ptr,
    unsigned int * buffer_size,
    c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> * out_constants)
{
    unsigned int count = 0;
    cui_buffer_read(buffer_ptr, buffer_size, &count);
    for (unsigned int i = 0; i < count; ++i)
    {
        cui_buffer_read(buffer_ptr, buffer_size, &out_constants->add_element());
    }
}

c_cui_render_buffer_iterator find_begin_screen(
    c_cui_render_buffer_iterator iter,
    c_cui_render_buffer_iterator end)
{
    while (iter != end)
    {
        if (iter->type == _cui_render_command_begin_screen)
        {
            break;
        }
        else
        {
            ++iter;
        }
    }
    return iter;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
