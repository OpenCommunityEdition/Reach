#include "omaha\render\render_rain_occlusion.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\render\render_rain_sheets.h"
#include "omaha\render\render_information.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\render_structure.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_stipple.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_design_definitions.h"
#include "omaha\interface\user_interface_internal.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_rain_occlusion.cpp"

vector3d const s_rain_occlusion_parameter::x_axis = {1.0f, 0.0f, 0.0f};
vector3d const s_rain_occlusion_parameter::y_axis = {0.0f, 1.0f, 0.0f};
vector3d const s_rain_occlusion_parameter::z_axis = {0.0f, 0.0f, -1.0f};

bool render_rain_occlusion_enabled = true;
bool render_rain_occlusion_from_design_tag = true;
static bool g_debug_rain_occlusion;
static bool g_rain_occlusion_objects;
c_view_stack g_rain_view_stack_element;
c_rain_occlusion_view c_rain_occlusion_view::g_rain_occlusion_view;

c_view_stack * c_rain_occlusion_view::get_view_stack_element(void)
{
    return &g_rain_view_stack_element;
}

bool c_rain_occlusion_view::setup_shadow_camera_and_projection(long width, long height)
{
    bool result = false;
    render_projection * rasterizer_projection = g_rain_view_stack_element.get_rasterizer_projection_modifiable();
    render_camera * rasterizer_camera = g_rain_view_stack_element.get_rasterizer_camera_modifiable();
    *rasterizer_projection = projection;
    *rasterizer_camera = camera;
    result = true;
    return result;
}

void c_rain_occlusion_view::build_visibility_projection(void)
{
    bounds.transform.forward = s_rain_occlusion_parameter::z_axis;
    bounds.transform.up = s_rain_occlusion_parameter::y_axis;
    bounds.transform.left = s_rain_occlusion_parameter::x_axis;
    bounds.transform.position.x = settings->origin.x;
    bounds.transform.position.y = settings->origin.y;
    bounds.transform.position.z = settings->origin.z - settings->depth * 0.5f;
    bounds.half_size.i = settings->depth * 0.5f;
    bounds.half_size.j = settings->width * 0.5f;
    bounds.half_size.k = settings->width * 0.5f;
    long resolution_x = settings->map_resolution;
    long resolution_y = settings->map_resolution;
    camera.display_pixel_bounds.x0 = camera.window_pixel_bounds.x0 = camera.render_pixel_bounds.x0 = camera.render_title_safe_pixel_bounds.x0 = 0;
    camera.display_pixel_bounds.y0 = camera.window_pixel_bounds.y0 = camera.render_pixel_bounds.y0 = camera.render_title_safe_pixel_bounds.y0 = 0;
    {
        int16_point2d extent;
        extent.x = short(resolution_x);
        camera.render_title_safe_pixel_bounds.x1 = extent.x;
        camera.render_pixel_bounds.x1 = extent.x;
        camera.window_pixel_bounds.x1 = extent.x;
        camera.display_pixel_bounds.x1 = extent.x;
        extent.y = short(resolution_y);
        camera.render_title_safe_pixel_bounds.y1 = extent.y;
        camera.render_pixel_bounds.y1 = extent.y;
        camera.window_pixel_bounds.y1 = extent.y;
        camera.display_pixel_bounds.y1 = extent.y;
    }
    camera.position = bounds.transform.position;
    camera.forward = bounds.transform.forward;
    camera.up = bounds.transform.up;
    camera.z_near = 0.0f;
    camera.z_far = settings->depth;
    camera.vertical_field_of_view = 1.0f / 180.0f;
    assert_tag_debug_untracked_jul_11_2011(131, camera.vertical_field_of_view < k_pi - k_real_epsilon);
    assert_tag_debug_untracked_jul_11_2011(132, camera.vertical_field_of_view > k_real_epsilon);
    camera.field_of_view_scale = 1.0f;
    camera.mirrored = false;
    camera.enlarge_view = false;
    render_camera_build_orthogonal_projection(&bounds, &camera.render_pixel_bounds, &projection);
    render_visibility_build_projection(&camera, &projection, settings->cluster_reference, &visibility);
}

void c_rain_occlusion_view::compute_visibility(void)
{
    c_visibility_collection * parent = get_global_camera_collection();
    s_rain_visibility_input input;
    c_visibility_collection collection(&input);
    real_point3d position;
    set_real_point3d(&position, settings->origin.x, settings->origin.y, settings->origin.z);
    collection.compute(_visibility_collection_type_camera, 32, &visibility, 1, &position, 0.0f,
        c_player_view::get_current()->m_starting_cluster, parent->get_input()->user_index,
        parent->get_input()->player_window_index, &parent->m_camera_position, parent->m_unknown0C);
}

void c_rain_occlusion_view::render_setup(void)
{
    short_rectangle2d viewport;
    viewport.x0 = viewport.y0 = 0;
    viewport.x1 = short(get()->settings->map_resolution);
    viewport.y1 = short(get()->settings->map_resolution);
    c_rasterizer::begin(viewport, viewport);
    render_set_camera_into_vertex_constants(g_rain_view_stack_element.get_rasterizer_camera(), g_rain_view_stack_element.get_rasterizer_projection());
}

void c_rain_occlusion_view::submit_visibility_and_render(void)
{
    c_view_stack::begin(&g_rain_view_stack_element, render_setup);
    render_set_camera_into_vertex_constants(g_rain_view_stack_element.get_rasterizer_camera(), g_rain_view_stack_element.get_rasterizer_projection());
    c_rasterizer_states::setup_targets_shadow_generate(true, settings->map_resolution, settings->map_resolution, _surface_rain_occlusion);
    c_surface::set_all(_surface_rain_occlusion, _surface_disable, _surface_disable, _surface_disable, _surface_disable);
    c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
    bool saved_stipple = g_disable_default_stipple_stencil;
    g_disable_default_stipple_stencil = true;
    if (g_rain_occlusion_objects)
    {
        c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
        c_object_renderer::render_occlusions(entry_points);
    }
    if (render_rain_occlusion_from_design_tag)
    {
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_color_write_enable(0, 15);
        rain_occlusion_from_design_tag(_pass_z_only, true, false);
    }
    else
    {
        c_structure_renderer::render_occlusions();
    }
    g_disable_default_stipple_stencil = saved_stipple;
    c_surface::resolve(_surface_rain_occlusion, 4, &camera.render_pixel_bounds, 0, 0);
    c_view_stack::end();
}

void c_rain_occlusion_view::render(e_output_user_index user, long player_window)
{
    if (render_rain_occlusion_enabled)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_rain_occlusion], "render_rain_occlusion");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_rain_occlusion);
        c_visible_items::push_marker();
        setup_shadow_camera_and_projection(settings->map_resolution, settings->map_resolution);
        build_visibility_projection();
        if (!render_rain_occlusion_from_design_tag)
            compute_visibility();
        submit_visibility_and_render();
        c_rasterizer_samplers::clear_sampler_textures(0xFFFF);
        c_visible_items::pop_marker();
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_rain_occlusion);
        RASTERIZER_PIX_END_EVENT();
    }
}

void c_rain_occlusion_view::set_rain_occlusion_setting(s_rain_occlusion_parameter * parameters)
{
    settings = parameters;
}

void render_debug_rain_occlusion(bool enabled)
{
    g_debug_rain_occlusion = enabled;
}

void debug_render_rain_occlusion(void)
{
    if (!g_debug_rain_occlusion)
        return;
    else
    {
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_surface::set_surface_as_texture(0, _surface_rain_occlusion);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);
        if (c_rasterizer_shaders::set_explicit_shaders(2, e_vertex_type(7), e_transfer_vector_vertex_types(0), e_entry_point(0)))
        {
            vector4d color;
            color.i = 1.0f;
            color.j = 1.0f;
            color.k = 1.0f;
            color.l = 1.0f;
            c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &color);
            long width = 512;
            long height = 512;
            {
                float inverse_screen_width = 1.0f / c_rasterizer::render_globals.k_render_resolution_x;
                float inverse_screen_height = 1.0f / c_rasterizer::render_globals.k_render_resolution_y;
                c_rasterizer_dynamic_geometry::draw_textured_screen_quad(
                    50.0f * inverse_screen_width * 2.0f - 1.0f, 70.0f * inverse_screen_height * 2.0f - 1.0f,
                    (width + 50) * inverse_screen_width * 2.0f - 1.0f, (height + 70) * inverse_screen_height * 2.0f - 1.0f);
            }
            c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(-1));
        }
    }
}

void c_rain_occlusion_view::rain_occlusion_from_design_tag(e_pass pass, bool cull, bool all_instances)
{
    long design_index;
    s_structure_design const * design;
    for (design_index = global_structure_design_first_active_index_get(); design_index != NONE;
         design_index = global_structure_design_next_active_index_get(design_index))
    {
        design = global_structure_design_get(global_scenario_get(), design_index);
        s_render_geometry const * render_geometry = &design->render_geometry;
        for (long instance_index = 0; instance_index < design->rain_sheets.count; ++instance_index)
        {
            s_rain_sheet_instance const * instance = static_cast<s_rain_sheet_instance const *>(
                tag_block_get_element_with_size(&design->rain_sheets, instance_index, sizeof(s_rain_sheet_instance)));
            if (!(instance->flags & 0x20) && !all_instances)
                continue;
            s_mesh const * mesh = static_cast<s_mesh const *>(
                tag_block_get_element_with_size(&render_geometry->meshes, instance->mesh_index, sizeof(s_mesh)));
            if (cull && (instance->center.x + instance->radius < settings->origin.x - settings->width / 2.0f ||
                         instance->center.x - instance->radius > settings->origin.x + settings->width / 2.0f ||
                         instance->center.y + instance->radius < settings->origin.y - settings->width / 2.0f ||
                         instance->center.y - instance->radius > settings->origin.y + settings->width / 2.0f))
                continue;
            c_render_information::set_attribution(c_render_information::_attribution_instance, c_render_information::pass_to_modifier(pass));
            for (long part_index = 0; part_index < mesh->parts.count; ++part_index)
            {
                s_part const * part = static_cast<s_part const *>(
                    tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part)));
                geometry_material const * material = static_cast<geometry_material const *>(
                    tag_block_get_element_with_size(&design->rain_materials, part->render_method_index, sizeof(geometry_material)));
                c_structure_renderer::render_rain_occluder_instance_mesh_part(
                    render_geometry, mesh, part, &material->render_method, pass, design_index, instance_index);
            }
        }
    }
}
