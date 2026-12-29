/* ---------- headers */

#include "omaha\render\imposters\imposter_snapshot_structure.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "graphicslib\imposter_snapshot.h"
#include "graphicslib\render_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_events.h"
#include "omaha\cseries\formatted_output.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\main\main.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\tools\telnet_console.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_structure.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sky_atm\atmosphere.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\tag_groups.h"

#include <limits.h>
#include <stddef.h>

/* ---------- constants */

static long const k_imposter_snapshot_tile_size = 160;
static long const k_imposter_snapshot_view_count = 3;
static long const k_imposter_snapshot_direction_count = 6;
static char const k_imposter_cache_root[] = "imposter_cache\\";
static char const k_imposter_snapshot_source_file[] = "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\imposters\\imposter_snapshot_structure.cpp";

/* ---------- definitions */

/* ---------- prototypes */

extern char * csnzprintf(char * buffer, unsigned int buffer_size, char const * format, ...);
extern long get_structure_instance_snapshot_bsp_index(void);
extern void clear_snapshot_settings(void);
extern void submit_albedo_and_normal_buffers(void);
extern void render_method_submit_extern_texture_static(e_render_method_extern extern_type);
extern char const * tag_get_name(long tag_index);
extern char const * string_id_get_string_const(long string_id);

extern bool g_render_cloud_texture;
extern bool g_render_screen_effects;
extern bool render_lightmap_shadows_enabled;

bool switch_to_zone_set_containing_bsp(long bsp_index);
void setup_state(void);
void restore_state(void);
long find_instance_group_index_slow(structure_bsp const * bsp, long instance_index);

/* ---------- globals */

static bool g_save_instance_snapshots = true;
static long g_instance_snapshot_skip_target_index = -1;
static long g_instance_snapshot_skip_trigger_index = -1;

static long g_debug_instance_view_index = 0;
static long g_debug_instance_direction_index = 0;
static bool g_debug_single_instance_capture = false;

/* ---------- public code */

bool switch_to_zone_set_containing_bsp(long bsp_index)
{
    bool switched = false;
    long selected_zone_set = NONE;
    long best_bsp_count = INT_MAX;
    scenario * active_scenario = global_scenario_get();

    for (long zone_set_index = 0; zone_set_index < active_scenario->zone_sets.count; zone_set_index++)
    {
        s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(
            tag_block_get_element_with_size(&active_scenario->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
        long bsp_count = count_bits(zone_set->bsp_zone_flags);

        if ((zone_set->bsp_zone_flags & (1 << bsp_index)) != 0 && bsp_count < best_bsp_count)
        {
            selected_zone_set = zone_set_index;
            best_bsp_count = bsp_count;
        }
    }

    if (selected_zone_set != NONE)
    {
        main_switch_zone_set(selected_zone_set);
        switched = true;
    }

    return switched;
}

void c_imposter_snapshot::generate_instance_snapshot(long bsp_index, long instance_index)
{
    structure_bsp const * bsp = global_structure_bsp_get(bsp_index);
    structure_instanced_geometry_instance const * instance = static_cast<structure_instanced_geometry_instance const *>(
        tag_block_get_element_with_size(
            &bsp->instanced_geometry_instances,
            instance_index,
            sizeof(structure_instanced_geometry_instance)));
    long light_count = k_imposter_snapshot_view_count;

    if (g_save_instance_snapshots)
    {
        char filename[256];
        csnzprintf(
            filename,
            sizeof(filename),
            "%sbsp%02d\\%02d\\instance_%02d_%05d",
            k_imposter_cache_root,
            bsp_index,
            instance_index / 1000,
            bsp_index,
            instance_index);

        {
            long columns = light_count;
            long rows = k_imposter_snapshot_direction_count;
            open_snapshot_file(
                filename,
                columns,
                rows,
                k_imposter_snapshot_tile_size,
                k_imposter_snapshot_tile_size);
        }

        save_structure_snapshot_settings(
            filename,
            bsp_index,
            instance_index,
            instance->bounding_sphere_center,
            instance->bounding_sphere_radius,
            k_imposter_snapshot_tile_size,
            k_imposter_snapshot_tile_size);
    }

    for (long direction_index = 0; direction_index < k_imposter_snapshot_direction_count; direction_index++)
    {
        if (g_debug_single_instance_capture)
        {
            direction_index = g_debug_instance_direction_index;
        }

        setup_camera_internal(
            &instance->bounding_sphere_center,
            instance->bounding_sphere_radius,
            reinterpret_cast<matrix3x3 const *>(instance->unknown_00 + sizeof(float)),
            direction_index,
            k_imposter_snapshot_tile_size,
            k_imposter_snapshot_tile_size);

        c_view_stack::begin(get_view_stack_element(), render_setup);

        long tile_col = 0;
        for (long view_index = 0; view_index < light_count; view_index++)
        {
            bool first_view = (0 == view_index);
            if (g_debug_single_instance_capture)
            {
                view_index = g_debug_instance_view_index;
                first_view = true;
                g_save_instance_snapshots = false;
            }

            if (first_view)
            {
                c_rasterizer::begin_frame();
            }

            bool is_albedo = (view_index == 0);
            bool use_ambient = (view_index == 1);
            capture_instance(bsp_index, instance_index, direction_index, use_ambient);

            if (g_save_instance_snapshots)
            {
                add_snapshot_tile(
                    direction_index,
                    tile_col,
                    k_imposter_snapshot_tile_size,
                    k_imposter_snapshot_tile_size,
                    is_albedo);
            }

            tile_col++;
            if (first_view)
            {
                c_rasterizer::end_frame();
            }
        }

        c_view_stack::end();
    }

    if (g_save_instance_snapshots)
    {
        close_snapshot_file();
    }
}

void c_imposter_snapshot::generate_structure_snapshots(void)
{
    long bsp_index = get_structure_instance_snapshot_bsp_index();
    if (bsp_index != NONE)
    {
        bool no_instances;
        bool succeeded;
        bool not_active;
        bool no_lightmap;
        succeeded = false;
        no_instances = false;
        not_active = false;
        no_lightmap = false;

        setup_state();

        unsigned long active_bsp_mask = global_structure_bsp_active_mask_get();
        if ((active_bsp_mask & (1 << bsp_index)) != 0)
        {
            if (c_structure_renderer::lightmaps_available(bsp_index))
            {
                structure_bsp const * bsp = global_structure_bsp_get(bsp_index);
                telnet_console_printf("imposters:structure_instance_snapshot: GENERATING BSP %d", bsp_index);

                for (long instance_index = 0; instance_index < bsp->instanced_geometry_instances.count; instance_index++)
                {
                    telnet_console_printf(
                        "imposters:structure_instance_snapshot: RENDERING INSTANCE %d/%d",
                        instance_index,
                        bsp->instanced_geometry_instances.count);
                    generate_instance_snapshot(bsp_index, instance_index);

                    if (instance_index == g_instance_snapshot_skip_trigger_index)
                    {
                        instance_index = g_instance_snapshot_skip_target_index - 1;
                    }
                }

                succeeded = true;
                if (bsp->instanced_geometry_instances.count == 0)
                {
                    no_instances = true;
                }
            }
            else
            {
                no_lightmap = true;
            }
        }
        else
        {
            not_active = true;
        }

        restore_state();
        clear_snapshot_settings();

        if (no_instances)
        {
            telnet_console_printf("imposters:structure_instance_snapshot: WARNING: BSP doesn't contain any instances");
            telnet_console_printf("imposters:structure_instance_snapshot: SKIPPED");
        }
        else if (not_active)
        {
            telnet_console_printf("imposters:structure_instance_snapshot: WARNING: BSP can't be found in any zone set");
            telnet_console_printf("imposters:structure_instance_snapshot: SKIPPED");
        }
        else if (succeeded)
        {
            telnet_console_printf("imposters:structure_instance_snapshot: TASK SUCCEEDED");
        }
        else if (no_lightmap)
        {
            telnet_console_printf("imposters:structure_instance_snapshot: TASK FAILEDno lightmap for this BSP");
            telnet_console_printf("imposters:structure_instance_snapshot: TASK FAILED");
        }
        else
        {
            telnet_console_printf("imposters:structure_instance_snapshot: TASK FAILED");
        }
    }
}

void setup_state(void)
{
    g_rasterizer_game_states->atmosphere_fog_enabled = false;
    g_render_cloud_texture = false;
    g_render_screen_effects = false;
    render_lightmap_shadows_enabled = false;
}

void restore_state(void)
{
    g_rasterizer_game_states->atmosphere_fog_enabled = true;
    g_render_cloud_texture = true;
    g_render_screen_effects = true;
    render_lightmap_shadows_enabled = true;
}

void c_imposter_snapshot::capture_instance(long bsp_index, long instance_index, long view_index, bool clear_alpha)
{
    c_view_stack * current_view;
    bool albedo_unused;
    bool needs_clear = false;
    c_structure_renderer::reset();

    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_texaccum], "albedo");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_texaccum);

        c_rasterizer_states::setup_and_clear_initial_targets(false, 0);
        c_rasterizer::clear(17, 0, 1.0f, 0);
        c_rasterizer::clear(18, 0, 1.0f, 0);

        c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(true);

        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
        c_rasterizer_states::set_color_write_enable(0, 15);
        c_rasterizer_states::set_color_write_enable(1, 15);

        c_structure_renderer::render_instance_direct(bsp_index, instance_index, static_cast<e_pass>(0), false);

        c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(false);

        c_surface::set_all(_surface_depth_stencil, _surface_albedo, _surface_normal, _surface_disable, _surface_disable);
        c_rasterizer_states::restore_last_viewport();
        c_rasterizer_states::restore_last_scissor_rect();

        current_view = c_view_stack::top();
        needs_clear = c_rasterizer::end_albedo(
            &current_view->get_rasterizer_camera()->window_pixel_bounds,
            false,
            albedo_unused);

        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_texaccum);
        RASTERIZER_PIX_END_EVENT();
    }

    c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame = true;

    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_static_lighting], "static_lighting");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_static_lighting);

        c_rasterizer_states::setup_targets_static_lighting(1.0f, 1.0f, 0.0f, false);
        c_rasterizer::clear(17, clear_alpha ? 0x00101010u : 0x00000000u, 1.0f, 0);

        submit_albedo_and_normal_buffers();
        render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(4));

        c_lights_view::submit_light_draw_list_to_shader(NULL, 0);
        c_rasterizer_states::end_high_quality_blend();
        c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(2));

        c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(true);

        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
        c_rasterizer_states::set_color_write_enable(0, 15);

        c_lighting_interface::clear_cached_states();
        c_lighting_interface::clear_cache_per_frame();

        c_structure_renderer::render_instance_direct(bsp_index, instance_index, static_cast<e_pass>(6), false);
        c_structure_renderer::render_instance_direct(bsp_index, instance_index, static_cast<e_pass>(2), false);

        c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(false);

        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_static_lighting);
        RASTERIZER_PIX_END_EVENT();
    }

    render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(3));
    render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(27));

    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_transparents], "transparent");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_transparents);

        c_atmosphere_fog_interface::submit_default_atmosphere(_atmosphere_constants_type_none);
        c_atmosphere_fog_interface::enable_atmosphere(_atmosphere_constants_type_none, 0);
        c_rasterizer_states::setup_targets_static_lighting_alpha_blend(false);

        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_color_write_enable(0, 7);

        c_structure_renderer::render_instance_direct(bsp_index, instance_index, static_cast<e_pass>(2), true);

        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_transparents);
        RASTERIZER_PIX_END_EVENT();
    }

    c_surface::resolve(_surface_accum_LDR, 0);
    c_screen_postprocess::setup_rasterizer_for_postprocess(false);

    real_rectangle2d destination_bounds;
    destination_bounds.x0 = 0.0f;
    destination_bounds.x1 = 1.0f;
    destination_bounds.y0 = 0.0f;
    destination_bounds.y1 = 1.0f;
    real_rectangle2d source_bounds = destination_bounds;

    c_screen_postprocess::blit(
        7,
        _surface_accum_LDR,
        _surface_display,
        _sampler_filter_point,
        _sampler_address_clamp,
        1.0f,
        1.0f,
        1.0f,
        1.0f,
        &source_bounds,
        &destination_bounds);

    needs_clear = true;
}

#define structure_bsp_get_additional_resources(structure_ptr) (structure_ptr)

long find_instance_group_index_slow(structure_bsp const * structure, long instance_index)
{
    long result_group_index = NONE;

    assert_decomp(
        structure->instance_groups.count == structure_bsp_get_additional_resources(structure)->instance_group_to_instance_mopps.count,
        k_imposter_snapshot_source_file,
        446);

    for (long group_index = 0; group_index < structure->instance_groups.count; group_index++)
    {
        s_structure_instance_group * group = static_cast<s_structure_instance_group *>(
            tag_block_get_element_with_size(&structure->instance_groups, group_index, sizeof(s_structure_instance_group)));

        for (long member_index = 0; member_index < group->get_instance_index_count(); member_index++)
        {
            long member_instance_index = *group->get_instance_index(member_index);
            if (member_instance_index == instance_index)
            {
                result_group_index = group_index;
                goto done;
            }
        }
    }

done:
    return result_group_index;
}

bool c_imposter_snapshot::save_structure_snapshot_settings(
    char const * filename,
    long bsp_index,
    long instance_index,
    real_point3d center,
    float radius,
    long width,
    long height)
{
    unsigned long file_error;
    s_file_reference file_ref;
    {
        bool succeeded;
        {
            char settings_path[256];
            csnzprintf(settings_path, sizeof(settings_path), "%s.oss", filename);
            create_report_file_reference(&file_ref, settings_path, false);
            if (!file_create(&file_ref))
            {
                succeeded = false;
                goto cleanup;
            }
            if (file_open(&file_ref, 2, &file_error))
            {
                {
                    s_tag_reference const * bsp_ref = global_structure_bsp_tag_reference_get(global_scenario_get(), bsp_index);
                    structure_bsp const * bsp = global_structure_bsp_get(bsp_index);
                    structure_instanced_geometry_instance const * instance = static_cast<structure_instanced_geometry_instance const *>(
                        tag_block_get_element_with_size(
                            &bsp->instanced_geometry_instances,
                            instance_index,
                            sizeof(structure_instanced_geometry_instance)));
                    structure_instanced_geometry_definition const * definition = static_cast<structure_instanced_geometry_definition const *>(
                        tag_block_get_element_with_size(
                            &bsp->resource_interface.get_resources()->instanced_geometry_definitions,
                            instance->definition_index,
                            sizeof(structure_instanced_geometry_definition)));
                    s_mesh const * mesh = static_cast<s_mesh const *>(
                        tag_block_get_element_with_size(&bsp->meshes, definition->mesh_index, sizeof(s_mesh)));
                    c_file_formatted_output output(&file_ref);
                    output.printf("snapshot_type instance\r\n");
                    output.printf("width %d        height %d\r\n", width, height);
                    output.printf("camera %d        light %d\r\n", 6, 1);

                    vector3d center_offset;
                    center_offset.i = center.x - reinterpret_cast<real_point3d const *>(instance->unknown_00 + 0x28)->x;
                    center_offset.j = center.y - reinterpret_cast<real_point3d const *>(instance->unknown_00 + 0x28)->y;
                    center_offset.k = center.z - reinterpret_cast<real_point3d const *>(instance->unknown_00 + 0x28)->z;

                    vector3d local_space_center;
                    matrix3x3_inverse_transform_vector(
                        reinterpret_cast<matrix3x3 const *>(instance->unknown_00 + sizeof(float)),
                        &center_offset,
                        &local_space_center);

                    output.printf("object_center %f %f %f        radius %f\r\n",
                        local_space_center.i,
                        local_space_center.j,
                        local_space_center.k,
                        radius);
                    output.printf("\r\n");

                    output.printf("bsp_index %d      instance_index %d\r\n", bsp_index, instance_index);
                    output.printf("bsp_name %s\r\n", tag_get_name(bsp_ref->index));
                    output.printf("bsp_checksum %d\r\n", bsp->checksum);
                    output.printf("instance_name %s\r\n", string_id_get_string_const(structure_bsp_get_instance_name(bsp, instance_index)));

                    long total_vertex_count = 0;
                    long total_index_count = 0;
                    for (long part_index = 0; part_index < mesh->parts.count; part_index++)
                    {
                        s_part const * part = static_cast<s_part const *>(
                            tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part)));
                        total_vertex_count += part->budget_vertex_count;
                        total_index_count += part->index_count;
                    }

                    output.printf("instance_vert_count %d\r\n", (total_vertex_count > 10000) ? 10000 : total_vertex_count);
                    output.printf("instance_index_count %d\r\n", total_index_count);

                    output.printf("instance_import_checksum %d\r\n", *reinterpret_cast<long const *>(definition->unknown_00));
                    output.printf("instance_transform_checksum %d\r\n", *reinterpret_cast<long const *>(instance->unknown_74 + 4));

                    output.printf("instance_transform");
                    for (long float_index = 0; float_index < 13; float_index++)
                    {
                        output.printf(" %f", reinterpret_cast<float const *>(instance->unknown_00)[float_index]);
                    }
                    output.printf("\r\n");

                    output.printf("instance_position_compression");
                    s_compression_info const * compression_info = static_cast<s_compression_info const *>(
                        tag_block_get_element_with_size(
                            reinterpret_cast<s_tag_block const *>(bsp->unknown_458),
                            static_cast<unsigned short>(definition->compression_index),
                            sizeof(s_compression_info)));
                    real_rectangle3d const * bounds_ptr = &compression_info->position_bounds;
                    output.printf(" %f %f     %f %f      %f %f\r\n",
                        bounds_ptr->x0,
                        bounds_ptr->x1,
                        bounds_ptr->y0,
                        bounds_ptr->y1,
                        bounds_ptr->z0,
                        bounds_ptr->z1);

                    long instance_group_id = find_instance_group_index_slow(bsp, instance_index);
                    output.printf("instance_group_index %d\r\n", instance_group_id);

                    assert_decomp(
                        bsp->instance_groups.count == structure_bsp_get_additional_resources(bsp)->instance_group_to_instance_mopps.count,
                        k_imposter_snapshot_source_file,
                        601);
                    output.printf("instance_group_count %d\r\n", bsp->instance_group_to_instance_mopps.count);

                    for (long camera_index = 0; camera_index < k_imposter_snapshot_direction_count; camera_index++)
                    {
                        float const * camera = k_snapshot_camera_settings[camera_index];
                        vector3d forward;
                        vector3d up;
                        matrix3x3_transform_vector(
                            reinterpret_cast<matrix3x3 const *>(instance->unknown_00 + sizeof(float)),
                            reinterpret_cast<vector3d const *>(camera),
                            &forward);
                        matrix3x3_transform_vector(
                            reinterpret_cast<matrix3x3 const *>(instance->unknown_00 + sizeof(float)),
                            reinterpret_cast<vector3d const *>(camera + 3),
                            &up);

                        output.printf("camera_%02d        forward %f %f %f        up %f %f %f\r\n",
                            camera_index,
                            forward.i,
                            forward.j,
                            forward.k,
                            up.i,
                            up.j,
                            up.k);
                    }
                    output.printf("\r\n");
                }
                file_close(&file_ref);
                succeeded = true;
            }
            else
            {
                succeeded = false;
            }
        }
    cleanup:
        return succeeded;
    }
}

/* ---------- private code */
