/* ---------- headers */

#include "omaha\render\render_tron_effect.h"

#include "omaha\rasterizer\rasterizer_dynamic_geometry.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_stipple.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\render\views\render_view_stack.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_tron_effect.cpp"

#define RECTANGLE_WIDTH(rect) ((rect)->x1 - (rect)->x0)
#define RECTANGLE_HEIGHT(rect) ((rect)->y1 - (rect)->y0)
#define SCREEN_RESOLUTION_WIDTH_QUARTER 288
#define SCREEN_RESOLUTION_HEIGHT_QUARTER 180

/* ---------- constants */

static float const k_z_camera_aspect_ratio = 1.8f;
static float const k_aspect_ratio_epsilon = 0.001f;
static e_surface const k_z_camera_depth = static_cast<e_surface>(59);
static e_surface const k_z_camera_source = static_cast<e_surface>(60);
static e_surface const k_z_camera_output = static_cast<e_surface>(61);

/* ---------- globals */

real_rectangle2d c_tron_effect::valid_texture_rectangle;
short_rectangle2d c_tron_effect::adjusted_rectangle;

static long g_tron_shader = 59;
static e_alpha_blend_mode g_tron_blend_mode = _alpha_blend_additive;

/* ---------- public code */

void c_tron_effect::resolve_z_camera(short_rectangle2d const * rectangle)
{
    if (get_z_camera_active())
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "tron_z_camera_resolve");

        long width = RECTANGLE_WIDTH(rectangle);
        long height = RECTANGLE_HEIGHT(rectangle);
        float aspect_ratio = float(width) / float(height);
        adjusted_rectangle = *rectangle;
        {
            render_camera const * camera = c_player_view::get_view_stack_element()->get_rasterizer_camera();
            float center_x = camera->window_title_safe_pixel_bounds.x0 + 0.5f * RECTANGLE_WIDTH(&camera->window_title_safe_pixel_bounds) - camera->window_pixel_bounds.x0;
            float center_y = camera->window_title_safe_pixel_bounds.y0 + 0.5f * RECTANGLE_HEIGHT(&camera->window_title_safe_pixel_bounds) - camera->window_pixel_bounds.y0;

            adjusted_rectangle.x0 = short(center_x - width / 4);
            adjusted_rectangle.x1 = short(center_x + width / 4);
            adjusted_rectangle.y0 = short(center_y - height / 4);
            adjusted_rectangle.y1 = short(center_y + height / 4);
        }

        width = RECTANGLE_WIDTH(&adjusted_rectangle);
        height = RECTANGLE_HEIGHT(&adjusted_rectangle);
        if (aspect_ratio > k_z_camera_aspect_ratio + k_aspect_ratio_epsilon)
        {
            long new_width = long(floor(k_z_camera_aspect_ratio * height + 0.5f));
            long offset = (width - new_width) / 2;
            adjusted_rectangle.x0 += offset;
            adjusted_rectangle.x1 -= offset;
        }
        else if (aspect_ratio < k_z_camera_aspect_ratio - k_aspect_ratio_epsilon)
        {
            long new_height = long(floor(width / k_z_camera_aspect_ratio + 0.5f));
            long offset = (height - new_height) / 2;
            adjusted_rectangle.y0 += offset;
            adjusted_rectangle.y1 -= offset;
        }

        switch (c_surface::get_current_splitscreen_res())
        {
        case _splitscreen_res_default:
        default:
            adjusted_rectangle.x0 /= 2;
            adjusted_rectangle.y0 /= 2;
            adjusted_rectangle.x1 /= 2;
            adjusted_rectangle.y1 /= 2;
            break;
        }

        valid_texture_rectangle.x0 = 0.0f;
        valid_texture_rectangle.y0 = 0.0f;
        valid_texture_rectangle.x1 = float(RECTANGLE_WIDTH(&adjusted_rectangle));
        valid_texture_rectangle.y1 = float(RECTANGLE_HEIGHT(&adjusted_rectangle));

        // Resolve whole tiles and keep the original image bounds in texture space.
        long const alignment_mask = 31;
        {
            long x_offset = adjusted_rectangle.x0 & alignment_mask;
            if (x_offset)
            {
                adjusted_rectangle.x0 -= x_offset;
                valid_texture_rectangle.x0 += x_offset;
                valid_texture_rectangle.x1 += x_offset;
            }
            x_offset = adjusted_rectangle.x1 & alignment_mask;
            if (x_offset)
                adjusted_rectangle.x1 += 32 - x_offset;

            long y_offset = adjusted_rectangle.y0 & alignment_mask;
            if (y_offset)
            {
                adjusted_rectangle.y0 -= y_offset;
                valid_texture_rectangle.y0 += y_offset;
                valid_texture_rectangle.y1 += y_offset;
            }
            y_offset = adjusted_rectangle.y1 & alignment_mask;
            if (y_offset)
                adjusted_rectangle.y1 += 32 - y_offset;
        }

        c_surface::set_all(static_cast<e_surface>(11), _surface_disable, _surface_disable, _surface_disable, _surface_disable);
        assert_tag_debug_untracked_jul_11_2011(150, (RECTANGLE_WIDTH(&adjusted_rectangle) <= SCREEN_RESOLUTION_WIDTH_QUARTER+64) && (RECTANGLE_HEIGHT(&adjusted_rectangle) <= SCREEN_RESOLUTION_HEIGHT_QUARTER+64));
        c_surface::resolve(k_z_camera_depth, 4, &adjusted_rectangle, 0, 0);

        valid_texture_rectangle.x0 /= SCREEN_RESOLUTION_WIDTH_QUARTER + 64;
        valid_texture_rectangle.x1 /= SCREEN_RESOLUTION_WIDTH_QUARTER + 64;
        valid_texture_rectangle.y0 /= SCREEN_RESOLUTION_HEIGHT_QUARTER + 64;
        valid_texture_rectangle.y1 /= SCREEN_RESOLUTION_HEIGHT_QUARTER + 64;

        RASTERIZER_PIX_END_EVENT();
    }
}

void c_tron_effect::process_z_camera(void)
{
    if (get_z_camera_active())
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "tron_z_camera_process");
        c_screen_postprocess::setup_rasterizer_for_postprocess(false);
        c_surface::set_possibly_stale_surface_as_texture(1, k_z_camera_source);
        c_screen_postprocess::copy(60, k_z_camera_depth, k_z_camera_output, _sampler_filter_point, _sampler_address_clamp, 500.0f, 1000.0f, 500.0f, 1.0f, &valid_texture_rectangle);
        c_surface::resolve(k_z_camera_output, 0);
        RASTERIZER_PIX_END_EVENT();
    }
}

bool c_tron_effect::render_tron_objects(float red, float green, float blue)
{
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
    entry_points.set(static_cast<e_object_entry_point_flags>(6), true);
    c_rasterizer::clear(32, 0, 0.0f, 0);
    c_rasterizer_states::set_stencil_mode(_stencil_mode_11);
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    c_rasterizer_states::set_scissor_rect(NULL);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
    c_rasterizer_states::set_color_write_enable(0, 15);
    c_rasterizer_states::set_alpha_to_coverage_enabled(false, 0);

    g_disable_default_stipple_stencil = true;
    c_object_renderer::render_shadows_generate(0, entry_points, 2, true);
    g_disable_default_stipple_stencil = false;
    c_rasterizer::flush_hi_z_stencil(false);
    c_surface::resolve(_surface_depth_stencil, 4);

    c_screen_postprocess::setup_rasterizer_for_postprocess(false);
    c_rasterizer_states::set_alpha_blend_mode(g_tron_blend_mode);
    if (c_rasterizer_shaders::set_explicit_shaders(g_tron_shader, static_cast<e_vertex_type>(7), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
    {
        c_rasterizer_states::set_stencil_mode(_stencil_mode_12);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_rasterizer_states::set_color_write_enable(0, 15);
        c_rasterizer_states::set_alpha_to_coverage_enabled(false, 0);
        c_surface::set_surface_as_texture(0, _surface_depth_stencil);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);

        __declspec(align(16)) vector4d color;
        color.i = pow(2.0f, red);
        color.j = pow(2.0f, green);
        color.k = pow(2.0f, blue);
        color.l = 1.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &color);
        c_rasterizer_dynamic_geometry::draw_fullscreen_quad(c_surface::get_surface_width(_surface_depth_stencil), c_surface::get_surface_height(_surface_depth_stencil));
    }
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
    return true;
}
