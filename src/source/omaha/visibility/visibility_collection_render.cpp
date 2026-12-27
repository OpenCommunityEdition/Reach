/* ---------- headers */

#include "omaha\visibility\visibility_collection_render.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structures.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\visibility\visibility_collection.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_collection_render.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern union argb_color const * global_real_argb_color_table;
extern long const global_real_argb_color_table_size;

/* ---------- public code */

void c_visibility_collection_render::render_structure_cluster_portal(structure_bsp const * bsp, short portal_index, float alpha)
{
    cluster_portal const * structure_portal;
    argb_color color = global_real_argb_color_table[portal_index % global_real_argb_color_table_size];
    color.alpha = alpha;

    structure_portal = static_cast<cluster_portal const *>(
        tag_block_get_element_with_size(&bsp->cluster_portals, portal_index, sizeof(cluster_portal)));

    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer_states::set_scissor_rect(NULL);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_alpha_blend);
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_alpha_blend);
    c_rasterizer_states::set_color_write_enable(0, 7);

    if (c_rasterizer_shaders::set_explicit_shaders(
            129,
            static_cast<e_vertex_type>(0),
            static_cast<e_transfer_vector_vertex_types>(0),
            _entry_point_default))
    {
        vector4d constant_color;
        constant_color.i = color.red;
        constant_color.j = color.green;
        constant_color.k = color.blue;
        constant_color.l = 0.2f * c_surface::get_alpha_multiplier(0);

        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &constant_color);
        c_rasterizer_dynamic_geometry::draw_worldspace_polygon(
            static_cast<real_point3d const *>(structure_portal->vertices.address),
            structure_portal->vertices.count);
    }
}

void c_visibility_collection_render::render_region_cluster_portals(long region_cluster_index, float alpha, bool only_visible)
{
    s_visibility_region const * region;
    c_rasterizer_globals const * rasterizer_globals;
    s_visibility_cluster_debug_view const * region_cluster_data;
    c_visibility_collection * camera_collection = get_global_camera_collection();
    structure_cluster const * structure_bsp_cluster;
    structure_bsp const * bsp;

    region = camera_collection->get_region();

#line 79
    assert_tag_debug_untracked_jul_11_2011(79, region_cluster_index>=0 && region_cluster_index<region->cluster_count);

    region_cluster_data = &reinterpret_cast<s_visibility_cluster_debug_view const *>(region->clusters)[region_cluster_index];
    bsp = global_structure_bsp_get(region_cluster_data->bsp_index);
    structure_bsp_cluster = static_cast<structure_cluster const *>(
        tag_block_get_element_with_size(&bsp->clusters, region_cluster_data->cluster_index, sizeof(structure_cluster)));

    rasterizer_globals =
        (scenario_get_game_globals()->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals const *>(
                  tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index))
            : NULL;

    c_rasterizer_samplers::set_sampler_texture(0, rasterizer_globals->get_default_texture_rasterizer_texture_ref(0));
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
    c_rasterizer_states::set_cull_mode(_cull_mode_off);

    for (long i = 0; i < structure_bsp_cluster->portal_indices.count; i++)
    {
        short portal_index = *static_cast<short const *>(
            tag_block_get_element_with_size(&structure_bsp_cluster->portal_indices, i, sizeof(short)));
        if (!only_visible || camera_collection->get_bsp_portal_visible(region_cluster_data->bsp_index, portal_index))
        {
            render_structure_cluster_portal(bsp, portal_index, alpha);
        }
    }

    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_visibility_collection_render::render_visible_portals(void)
{
    float alpha = 0.2f;

    if (visibility_debug_portals_3d || visibility_debug_visible_cluster_portals_3d)
    {
        c_visibility_collection * collection = get_global_camera_collection();
        s_visibility_region const * region = collection->get_region();

        for (long i = 0; i < region->cluster_count; i++)
        {
            render_region_cluster_portals(i, alpha, !visibility_debug_visible_cluster_portals_3d);
        }
    }

    if (visibility_debug_all_portals_3d)
    {
        short active_bsp_mask;
        scenario * global_scenario = global_scenario_get();
        active_bsp_mask = static_cast<short>(global_structure_bsp_active_mask_get());

        for (long bsp_index = 0; bsp_index < global_scenario->structure_bsp_references.count; bsp_index++)
        {
            if (active_bsp_mask & (1 << bsp_index))
            {
                long bsp_tag_index = global_structure_bsp_tag_index_get(global_scenario, bsp_index);
                if (bsp_tag_index != NONE)
                {
                    structure_bsp const * bsp = static_cast<structure_bsp const *>(
                        tag_get(STRUCTURE_BSP_TAG, bsp_tag_index));
                    for (long portal_index = 0; portal_index < bsp->cluster_portals.count; portal_index++)
                    {
                        render_structure_cluster_portal(bsp, static_cast<short>(portal_index), alpha);
                    }
                }
            }
        }
    }
}

void c_visibility_collection_render::render_debug_visibility_region(s_visibility_region const * region)
{
    if (visibility_debug_region_projections)
    {
        if (!VALID_COUNT(region->projection_count, 6u) &&
            !assert_handle("VALID_COUNT(region->projection_count, NUMBEROF(region->projections))", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 157))
        {
            do
            {
                if (assert_is_debugger_present())
                {
                    __debugbreak();
                }
                else
                {
                    assert_halt();
                }
            } while (0);
        }

        for (long projection_index = 0; projection_index < region->projection_count; projection_index++)
        {
            visibility_region_projection const * projection =
                &reinterpret_cast<s_visibility_region_debug_view const *>(region)->projections[projection_index];
            long const slice_count = 15;
            long slice_index;

            for (slice_index = 0; slice_index < slice_count; slice_index++)
            {
                real_point3d world_points[4];
                float z_t;
                float distance;
                long vertex_index;

                z_t = static_cast<float>(slice_index) / static_cast<float>(slice_count - 1);
                distance = z_t * (projection->far_distance - projection->near_distance) + projection->near_distance;

                for (vertex_index = 0; vertex_index < projection->point_count; vertex_index++)
                {
                    real_point3d local_point;
                    local_point.x = projection->points[vertex_index].x * distance;
                    local_point.y = projection->points[vertex_index].y * distance;
                    local_point.z = -distance;
                    matrix4x3_transform_point(&projection->basis_to_world, &local_point, &world_points[vertex_index]);
                }

                render_debug_polygon_edges(world_points, static_cast<short>(projection->point_count), global_real_argb_cyan);
            }
        }
    }

    if (visibility_debug_region_volumes)
    {
        for (long volume_index = 0; volume_index < reinterpret_cast<s_visibility_region_debug_view const *>(region)->volume_count; volume_index++)
        {
            visibility_region_volume const * volume =
                &reinterpret_cast<s_visibility_region_debug_view const *>(region)->volumes[volume_index];
            bool draw_volume = true;

            if (draw_volume)
            {
                render_debug_line(true, &volume->world_vertices[0], &volume->world_vertices[1], global_real_argb_lightblue);
                render_debug_line(true, &volume->world_vertices[1], &volume->world_vertices[3], global_real_argb_lightblue);
                render_debug_line(true, &volume->world_vertices[3], &volume->world_vertices[2], global_real_argb_lightblue);
                render_debug_line(true, &volume->world_vertices[2], &volume->world_vertices[0], global_real_argb_lightblue);
                render_debug_line(true, &volume->world_vertices[0], &volume->world_vertices[4], global_real_argb_lightblue);
                render_debug_line(true, &volume->world_vertices[1], &volume->world_vertices[4], global_real_argb_lightblue);
                render_debug_line(true, &volume->world_vertices[2], &volume->world_vertices[4], global_real_argb_lightblue);
                render_debug_line(true, &volume->world_vertices[3], &volume->world_vertices[4], global_real_argb_lightblue);
            }
        }
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
