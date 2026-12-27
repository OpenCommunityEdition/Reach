/* ---------- headers */

#include "blamlib\screen_shader.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\objects\objects.h"
#include "omaha\rasterizer\rasterizer_dynamic_geometry.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_projection.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\views\render_view.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_render_debug_screen_shaders;

/* ---------- public code */

void debug_screen_shaders(s_screen_effect_shader_sample_result * sample_result)
{
    char buffer[2048];
    char temp_string[256];
    char const * layer_names[k_number_of_screen_shader_layers] =
    {
        "pre-UI ",
        "post-UI",
        "pre-transparents",
    };

    csnzprintf(buffer, sizeof(buffer), "|n|n|n|n|nlayer  index sort  alpha  name|n");
    for (long layer_index = 0; layer_index < k_number_of_screen_shader_layers; layer_index++)
    {
        for (long shader_index = 0; shader_index < sample_result->count; shader_index++)
        {
            c_render_method_shader_screen const * shader = c_render_method_shader_screen::get(sample_result->shaders[shader_index].tag_index);
            if (shader->render_layer == layer_index)
            {
                csnzprintf(
                    temp_string,
                    sizeof(temp_string),
                    "%s %-4d %-5d %1.4f %s|n",
                    layer_names[layer_index],
                    shader_index,
                    sample_result->shaders[shader_index].sort_order,
                    sample_result->shaders[shader_index].alpha,
                    tag_get_name(sample_result->shaders[shader_index].tag_index));
                csnzappendf(buffer, sizeof(buffer), temp_string);
            }
        }
    }
    render_debug_string(buffer);
}

c_render_method_shader_screen const * c_render_method_shader_screen::get(long tag_index)
{
    return (c_render_method_shader_screen const *)tag_get('rmss', tag_index);
}

void render_screen_shaders(
    s_screen_effect_shader_sample_result * sample_result,
    long layer,
    e_surface target_surface,
    e_surface source_surface,
    real_rectangle2d const * bounds)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "screen_shaders");
    for (long shader_index = 0; shader_index < sample_result->count; shader_index++)
    {
        c_render_method_shader_screen const * shader = c_render_method_shader_screen::get(sample_result->shaders[shader_index].tag_index);
        if (layer == shader->render_layer)
        {
            s_screen_shader_context context;
            context.shader = &sample_result->shaders[shader_index];
            if (render_debug_pix_events)
            {
                char const * shader_name = tag_name_strip_path(tag_get_name(sample_result->shaders[shader_index].tag_index));
                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], shader_name);
            }
            if ((shader->render_flags & (1 << _screen_shader_flag_resolve_source_bit)) != 0)
            {
                c_surface::resolve(source_surface, 0);
            }
            if (c_render_method::get_is_transparent(sample_result->shaders[shader_index].tag_index))
            {
                c_rasterizer_states::begin_high_quality_blend();
            }
            else
            {
                c_rasterizer_states::end_high_quality_blend();
            }
            if (layer != _screen_shader_layer_pre_transparents)
            {
                c_surface::set(0, target_surface);
            }
            c_rasterizer_states::set_color_write_enable(0, 7);
            render_method_submit_data(
                true,
                NONE,
                invalid_cluster_reference_get(),
                NONE,
                0.0f,
                NULL,
                (long)&context,
                screen_shader_context_function_callback);

            vector4d screen_size;
            screen_size.n[0] = (float)c_surface::get_surface_width((e_surface)34);
            screen_size.n[1] = (float)c_surface::get_surface_height((e_surface)34);
            screen_size.n[2] = -0.4999f;
            screen_size.n[3] = -0.4999f;
            c_rasterizer_shaders::set_vertex_shader_constant(250, 1, &screen_size);
            c_rasterizer_shaders::set_pixel_shader_constant(202, 1, &screen_size);

            vector4d bounds_scale;
            bounds_scale.n[0] = 1.0f;
            bounds_scale.n[1] = 1.0f;
            bounds_scale.n[2] = 0.0f;
            bounds_scale.n[3] = 0.0f;
            if (bounds != NULL)
            {
                bounds_scale.n[0] = 1.0f / (bounds->x1 - bounds->x0);
                bounds_scale.n[1] = 1.0f / (bounds->y1 - bounds->y0);
                bounds_scale.n[2] = -bounds->x0 * bounds_scale.n[0];
                bounds_scale.n[3] = -bounds->y0 * bounds_scale.n[1];
            }
            c_rasterizer_shaders::set_vertex_shader_constant(251, 1, &bounds_scale);
            c_rasterizer_shaders::set_pixel_shader_constant(200, 1, &bounds_scale);

            vector4d inv_transform;
            inv_transform.n[0] = 1.0f / bounds_scale.n[0];
            inv_transform.n[1] = 1.0f / bounds_scale.n[1];
            inv_transform.n[2] = -bounds_scale.n[2] * inv_transform.n[0];
            inv_transform.n[3] = -bounds_scale.n[3] * inv_transform.n[1];
            c_rasterizer_shaders::set_pixel_shader_constant(201, 1, &inv_transform);

            c_player_view * player_view = c_player_view::get_current();
            XMMATRIX pixel_to_world = reinterpret_cast<s_rasterizer_projection const *>(player_view->pad0 + 0x480)->get_pixel_to_world_relative_to(&c_view_stack::top()->get_rasterizer_camera()->position);
            c_rasterizer_shaders::set_pixel_shader_constant(204, 4, (vector4d const *)&pixel_to_world);

            e_entry_point entry_point = screenshot_in_progress() ? _entry_point_albedo : _entry_point_default;
            if (render_method_submit(
                sample_result->shaders[shader_index].tag_index,
                (c_render_method const *)shader,
                (e_vertex_type)7,
                (e_transfer_vector_vertex_types)0,
                entry_point))
            {
                c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                    c_surface::get_surface_width(target_surface),
                    c_surface::get_surface_height(target_surface));
            }
            RASTERIZER_PIX_END_EVENT();
        }
    }
    if (g_render_debug_screen_shaders && layer == _screen_shader_layer_post_ui)
    {
        debug_screen_shaders(sample_result);
    }
    RASTERIZER_PIX_END_EVENT();
    render_method_submit_valid(false);
}

float screen_shader_context_function_callback(long context, long function_name, long entry_point)
{
    s_screen_shader_context * shader_context = (s_screen_shader_context *)context;
    float result = shader_context->shader->value;

    switch (function_name)
    {
    case _screen_shader_function_game_time:
        result = g_render_time.total_time_seconds;
        break;
    case _screen_shader_function_alpha:
        result = shader_context->shader->alpha;
        break;
    case _screen_shader_function_real_time:
        result = g_render_time.real_time_seconds;
        break;
    case _screen_shader_function_custom:
        break;
    default:
        if (shader_context->shader->object_index != NONE)
        {
            object_get_function_value(shader_context->shader->object_index, function_name, entry_point, &result);
        }
        break;
    }

    return result;
}

/* ---------- private code */
