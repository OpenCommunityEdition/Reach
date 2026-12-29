/* ---------- headers */

#include "omaha\render\imposters\imposter_snapshot_object.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "graphicslib\imposter_snapshot.h"
#include "graphicslib\render_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_events.h"
#include "omaha\cseries\formatted_output.h"
#include "omaha\cseries\location.h"
#include "omaha\game\game_globals.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\main\main_screenshot.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\math\real_value_compression.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\model_skinning.h"
#include "omaha\models\models.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\networking\tools\telnet_console.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_geometry.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_mesh.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\tag_groups.h"

#include <stdio.h>
#include <string.h>

/* ---------- constants */

static char const k_imposter_snapshot_source_file[] =
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\imposters\\imposter_snapshot_object.cpp";

static long const k_snapshot_camera_count = 6;
static long const k_snapshot_view_light_count = 4;
static long const k_snapshot_additional_per_camera_maps_count = 2;
static long const k_snapshot_object_image_size = 128;
static long const k_maximum_thumbnail_regions = 128;
static long const k_maximum_object_skinning_matrices = 70;

/* ---------- globals */

static long g_debug_pass_index;
static long g_debug_view_index;
static long g_debug_permutation_index;
static long g_debug_region_index;
static bool g_debug_single_snapshot;
static unsigned long g_object_change_colors[4];
static long g_debug_light_index = 1;

/* ---------- prototypes */

extern s_file_reference * create_report_file_reference(s_file_reference * reference, char const * filename, bool use_reports_directory);

void setup_state(void);
void restore_state(void);
bool check_render_model_validity(long render_model_index, char * error_message);
void clear_shadow_mask_texture_as_white(void);
void render_object_mesh_part(
    s_render_geometry const * render_geometry,
    geometry_material const * materials,
    s_mesh const * mesh,
    s_part const * part,
    e_pass pass,
    bool first_part);
void uncompress_position3d(
    s_compression_info const * compression_info,
    real_point3d const * compressed_position,
    real_point3d * uncompressed_position);
float uncompress_byte_to_real_normalized(unsigned char value);
long mesh_get_vertex_buffer_index_safe(s_mesh const * mesh, long usage_index);
long set_max_min(float value, float & max_value, float & min_value);

/* ---------- public code */

bool check_render_model_validity(long render_model_index, char * error_message)
{
    if (render_model_index == NONE)
    {
        return false;
    }

    render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', render_model_index));
    assert_decomp(render_model, k_imposter_snapshot_source_file, 94);

    {
        s_render_geometry const * render_geometry = &render_model->render_geometry;
        if (render_geometry->compression_infos.count <= 0)
        {
            if (error_message != NULL)
            {
                sprintf(error_message, "no compression information in object!");
            }
            return false;
        }
    }

    if (render_model->regions.count <= 0)
    {
        if (error_message != NULL)
        {
            sprintf(error_message, "invalid region count!");
        }
        return false;
    }

    return true;
}

void c_imposter_snapshot::generate_object_snapshots(void)
{
    long snapshot_tag;
    char tag_name[256];
    char model_file[256];
    char error_text[256];
    bool saved_shadow_state = render_lightmap_shadows_enabled;
    long state = 0;

    screenshot_get_object_imposter_settings(&snapshot_tag, tag_name, model_file);
    if (NONE == snapshot_tag)
    {
        return;
    }

    s_model_definition * object_model = static_cast<s_model_definition *>(tag_get('hlmt', snapshot_tag));
    long model_tag_id = object_model->render_model.index;
    if (check_render_model_validity(model_tag_id, error_text))
    {
        g_imposter_capturing = true;
        render_lightmap_shadows_enabled = false;
        render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', model_tag_id));
        setup_state();

        long image_size = 128;
        for (long region_index = 0; region_index < render_model->regions.count; region_index++)
        {
            render_model_region * region = static_cast<render_model_region *>(
                tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
            for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
            {
                char snapshot_filename[256];
                csnzprintf(
                    snapshot_filename,
                    sizeof(snapshot_filename),
                    "%s%s_%02d_%02d",
                    "imposter_cache\\",
                    model_file,
                    region_index,
                    permutation_index);

                bool include_extra_maps = true;
                long columns = ((include_extra_maps ? 6 : 1) * 4) + 2;
                long tile_rows = k_snapshot_camera_count;

                if (!g_debug_single_snapshot)
                {
                    if (!open_snapshot_file(snapshot_filename, columns, tile_rows, 128, 128))
                    {
                        sprintf(error_text, "fail to create tiff: %s", snapshot_filename);
                        goto cleanup;
                    }
                }

                for (long camera_index = 0; camera_index < k_snapshot_camera_count; camera_index++)
                {
                    long column_index = 0;
                    for (long light_index = 0; light_index < k_snapshot_camera_count; light_index++)
                    {
                        long special_snapshot_count = (0 == light_index) * 2;
                        long pass_count = special_snapshot_count + k_snapshot_view_light_count;
                        for (long snapshot_index = 0; snapshot_index < pass_count; snapshot_index++)
                        {
                            bool is_special_pass = false;
                            bool depth_pass = false;
                            long view_light_index = snapshot_index - special_snapshot_count;

                            if (snapshot_index < special_snapshot_count)
                            {
                                assert_decomp(
                                    c_imposter_snapshot::k_snapshot_additional_per_camera_maps_count == special_snapshot_count,
                                    k_imposter_snapshot_source_file,
                                    201);
                                assert_decomp(
                                    special_snapshot_count > snapshot_index,
                                    k_imposter_snapshot_source_file,
                                    202);
                                if (snapshot_index == 0)
                                {
                                    is_special_pass = false;
                                    depth_pass = true;
                                    view_light_index = 0;
                                }
                                else if (snapshot_index == 1)
                                {
                                    is_special_pass = true;
                                    depth_pass = false;
                                    view_light_index = 0;
                                }
                                else
                                {
                                    assert_decomp(false, k_imposter_snapshot_source_file, 217);
                                }
                            }

                            bool begin_frame = (snapshot_index == special_snapshot_count && light_index == 0);
                            if (g_debug_single_snapshot)
                            {
                                region_index = g_debug_region_index;
                                permutation_index = g_debug_permutation_index;
                                camera_index = g_debug_view_index;
                                light_index = g_debug_light_index;
                                view_light_index = g_debug_pass_index;
                                snapshot_index = 1;
                                begin_frame = true;
                            }

                            setup_object_camera(model_tag_id, camera_index, 128, 128);
                            c_view_stack::begin(get_view_stack_element(), render_setup);
                            if (begin_frame)
                            {
                                c_rasterizer::begin_frame();
                            }

                            capture_object(
                                model_tag_id,
                                region_index,
                                permutation_index,
                                light_index,
                                camera_index,
                                view_light_index,
                                is_special_pass);

                            if (!g_debug_single_snapshot)
                            {
                                if (!add_snapshot_tile(camera_index, column_index, 128, 128, depth_pass))
                                {
                                    sprintf(error_text, "fail to add tile into tiff: %s", snapshot_filename);
                                    goto cleanup;
                                }
                            }

                            column_index++;
                            if (begin_frame)
                            {
                                c_rasterizer::end_frame();
                            }
                            c_view_stack::end();
                        }
                    }
                }

                if (!g_debug_single_snapshot)
                {
                    if (!close_snapshot_file())
                    {
                        sprintf(error_text, "fail to close tiff: %s", snapshot_filename);
                        goto cleanup;
                    }
                }
            }
        }

        char model_base[256];
        sprintf(model_base, "%s%s", "imposter_cache\\", model_file);
        if (!save_object_snapshot_settings(model_base, tag_name, model_tag_id, 128, 128, error_text))
        {
            goto cleanup;
        }
        if (!save_object_skinning_info(model_base, model_tag_id, error_text))
        {
            goto cleanup;
        }

        g_imposter_capturing = false;
        state = 1;
    }
    else
    {
        state = 2;
    }

cleanup:
    if (state == 1)
    {
        telnet_console_printf("imposters:object_snapshot: TASK SUCCEEDED : %s <%s>", model_file, tag_name);
    }
    else if (state == 0)
    {
        telnet_console_printf("imposters:object_snapshot: TASK FAILED : %s <%s> %s", model_file, tag_name, error_text);
        generate_event(_event_warning, "imposter fail %s %s\n", tag_name, error_text);
    }
    else if (state == 2)
    {
        telnet_console_printf("imposters:object_snapshot: TASK SKIPPED : %s <%s> %s", model_file, tag_name, error_text);
        generate_event(_event_warning, "imposter fail %s %s\n", tag_name, error_text);
    }
    else
    {
        assert_decomp(false, k_imposter_snapshot_source_file, 326);
    }

    if (!g_debug_single_snapshot)
    {
        clear_snapshot_settings();
    }
    render_lightmap_shadows_enabled = saved_shadow_state;
    restore_state();
}

void setup_state(void)
{
    g_rasterizer_game_states->atmosphere_fog_enabled = false;
    g_render_cloud_texture = false;
}

void restore_state(void)
{
    g_rasterizer_game_states->atmosphere_fog_enabled = true;
    g_render_cloud_texture = true;
}

void c_imposter_snapshot::setup_object_camera(long object_index, long view_index, long width, long height)
{
    float radius;
    {
        real_point3d center;
        get_object_boundings(object_index, &center, &radius);
        setup_camera_internal(&center, radius, &global_identity4x3->matrix3x3, view_index, width, height);
    }
}

long c_imposter_snapshot::get_target_model_index_from_name(char * tag_name)
{
    long tag_index = NONE;
    char * extension = strchr(tag_name, '.');
    if (extension != NULL)
    {
        *extension = '\0';
    }

    tag_index = tag_load('hlmt', tag_name, 0);
    if (tag_index == NONE)
    {
        generate_event(_event_critical, "cannot find tag (%s)\n", tag_name);
    }

    return tag_index;
}

long c_imposter_snapshot::get_target_object_index_from_tag(unsigned long group_tag, char const * tag_name)
{
    long tag_index = NONE;
    random_seed_allow_use();
    char const * group_name = tag_group_get_name(group_tag);
    tag_index = scenario_tag_load(group_tag, tag_name);
    random_seed_disallow_use();
    return tag_index;
}

void c_imposter_snapshot::capture_object(
    long object_index,
    long region_index,
    long permutation_index,
    long view_index,
    long light_index,
    long pass_index,
    bool is_special)
{
    c_view_stack * top_view;
    real_rectangle2d destination_bounds;
    {
        real_rectangle2d bounds;
        bool unused_result;
        {
            bool albedo_succeeded = false;
        g_object_change_colors[0] =
            g_object_change_colors[1] =
            g_object_change_colors[2] =
            g_object_change_colors[3] = 0x00FFFFFF;

        if (view_index == 5)
        {
            g_object_change_colors[0] =
                g_object_change_colors[1] =
                g_object_change_colors[2] =
                g_object_change_colors[3] = 0x00000000;
        }
        else if (view_index == 1)
        {
            g_object_change_colors[0] = 0x00000000;
        }
        else if (view_index == 2)
        {
            g_object_change_colors[1] = 0x00000000;
        }
        else if (view_index == 3)
        {
            g_object_change_colors[2] = 0x00000000;
        }
        else if (view_index == 4)
        {
            g_object_change_colors[3] = 0x00000000;
        }

        {
            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_texaccum], "albedo");
            rasterizer_profile_start_element_timer(_rasterizer_profile_element_texaccum);
            c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
            c_rasterizer_states::setup_and_clear_initial_targets(false, 0);
            c_rasterizer::clear(17, 0, 1.0f, 0);
            c_rasterizer::clear(18, 0, 1.0f, 0);
            c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
            c_render_globals::set_skinning_constants_owned(true);
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
            c_rasterizer_states::set_color_write_enable(0, 15);
            c_rasterizer_states::set_color_write_enable(1, 15);
            c_rasterizer_states::set_cull_mode(_cull_mode_off);
            render_object_mesh(object_index, region_index, permutation_index, _pass_albedo, false);
            c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
            c_render_globals::set_skinning_constants_owned(false);
            c_surface::set_all(_surface_depth_stencil, _surface_albedo, _surface_normal, _surface_disable, _surface_disable);
            c_rasterizer_states::restore_last_viewport();
            c_rasterizer_states::restore_last_scissor_rect();
            top_view = c_view_stack::top();
            albedo_succeeded = c_rasterizer::end_albedo(&top_view->get_rasterizer_camera()->window_pixel_bounds, false, unused_result);
            rasterizer_profile_stop_element_timer(_rasterizer_profile_element_texaccum);
            RASTERIZER_PIX_END_EVENT();
        }

        bool saved_lightmap_shadows = render_lightmap_shadows_enabled;
        render_lightmap_shadows_enabled = false;
        {
            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_static_lighting], "static_lighting");
            rasterizer_profile_start_element_timer(_rasterizer_profile_element_static_lighting);
            c_rasterizer_states::setup_targets_static_lighting(1.0f, 1.0f, 0.0f, true);
            if (is_special)
            {
                c_rasterizer::clear(17, 0xFF202020, 1.0f, 0);
            }
            else
            {
                c_rasterizer::clear(17, 0xFF080808, 1.0f, 0);
            }
            setup_capture_view_light(pass_index);
            submit_albedo_and_normal_buffers();
            c_lights_view::submit_light_draw_list_to_shader(NULL, 0);
            c_rasterizer_states::end_high_quality_blend();
            c_rasterizer_shaders::set_gprs_allocation(_gpr_allocation_static_lighting);
            c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
            c_render_globals::set_skinning_constants_owned(true);
            clear_shadow_mask_texture_as_white();
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
            c_rasterizer_states::set_color_write_enable(0, 7);
            c_rasterizer_states::set_cull_mode(_cull_mode_off);
            render_object_mesh(object_index, region_index, permutation_index, _pass_static_lighting, false);
            c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
            c_render_globals::set_skinning_constants_owned(false);
            rasterizer_profile_stop_element_timer(_rasterizer_profile_element_static_lighting);
            RASTERIZER_PIX_END_EVENT();
        }

        render_method_submit_extern_texture_static(_render_method_extern_texture_lightmap_indirect);
        render_method_submit_extern_texture_static(_render_method_extern_texture_shadow_mask);
        {
            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_transparents], "transparent");
            rasterizer_profile_start_element_timer(_rasterizer_profile_element_transparents);
            c_rasterizer_states::setup_targets_static_lighting_alpha_blend(false);
            setup_capture_view_light(pass_index);
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
            c_rasterizer_states::set_color_write_enable(0, 7);
            c_rasterizer_states::set_color_write_enable(1, 7);
            c_rasterizer_states::set_cull_mode(_cull_mode_off);
            render_object_mesh(object_index, region_index, permutation_index, _pass_static_lighting, true);
            rasterizer_profile_stop_element_timer(_rasterizer_profile_element_transparents);
            RASTERIZER_PIX_END_EVENT();
        }

        render_lightmap_shadows_enabled = saved_lightmap_shadows;
        c_surface::resolve(_surface_accum_LDR, 0);
        c_screen_postprocess::setup_rasterizer_for_postprocess(false);

        bounds.x0 = 0.0f;
        bounds.x1 = 1.0f;
        bounds.y0 = 0.0f;
        bounds.y1 = 1.0f;
        destination_bounds = bounds;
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
            &destination_bounds,
            &bounds);
        albedo_succeeded = true;
        }
    }
}

void clear_shadow_mask_texture_as_white(void)
{
    long sampler_index = 15;
    c_rasterizer_samplers::set_sampler_address_mode(15, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(15, _sampler_filter_point);

    c_rasterizer_globals * rasterizer_globals =
        (scenario_get_game_globals()->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals *>(tag_get('rasg', scenario_get_game_globals()->rasterizer_globals.index))
            : NULL;
    c_rasterizer_samplers::set_sampler_texture(15, rasterizer_globals->get_default_texture_rasterizer_texture_ref(0));
}

bool c_imposter_snapshot::get_object_region_info(long object_index, long * out_region_count, long * out_permutation_counts)
{
    render_model_definition * render_model;
    {
        bool succeeded = false;
        render_model = static_cast<render_model_definition *>(tag_get('mode', object_index));
        *out_region_count = render_model->regions.count;
        for (long region_index = 0; region_index < render_model->regions.count; region_index++)
        {
            render_model_region * region = static_cast<render_model_region *>(
                tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
            out_permutation_counts[region_index] = region->permutations.count;
        }
        succeeded = true;
        return succeeded;
    }
}

bool c_imposter_snapshot::render_object_mesh(long object_index, long region_index, long permutation_index, e_pass pass, bool render_transparent)
{
    bool result = false;
    render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', object_index));
    s_render_geometry const * geometry = &render_model->render_geometry;
    bool b_first_part = true;
    if (render_model->materials.count <= 0)
    {
        goto cleanup;
    }

    geometry_material const * materials = static_cast<geometry_material const *>(
        tag_block_get_element_with_size(&render_model->materials, 0, sizeof(geometry_material)));
    render_model_region * region = static_cast<render_model_region *>(
        tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
    render_model_permutation * permutation = static_cast<render_model_permutation *>(
        tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(render_model_permutation)));

    long mesh_index = permutation->mesh_index;
    if (NONE == mesh_index)
    {
        goto cleanup;
    }

    assert_decomp(mesh_index >= 0, k_imposter_snapshot_source_file, 626);
    if (mesh_index != k_render_model_section_invalid)
    {
        s_mesh const * mesh = static_cast<s_mesh const *>(
            tag_block_get_element_with_size(&geometry->meshes, mesh_index, sizeof(s_mesh)));
        for (long part_index = 0; part_index < mesh->parts.count; part_index++)
        {
            s_part const * part = static_cast<s_part const *>(
                tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part)));
            if (part->render_method_index == NONE ||
                materials[part->render_method_index].render_method.index == NONE ||
                part->specialized_render == 5)
            {
                continue;
            }

            if (part->render_method_index != NONE)
            {
                assert_decomp(
                    part->render_method_index >= 0 && part->render_method_index<render_model->materials.count,
                    k_imposter_snapshot_source_file,
                    644);
                if (materials[part->render_method_index].render_method.index != NONE)
                {
                    assert_decomp(
                        part->render_method_index>=0 && part->render_method_index<render_model->materials.count,
                        k_imposter_snapshot_source_file,
                        648);
                    bool transparent = c_render_method::get_is_transparent_for_rendering(
                        materials[part->render_method_index].render_method.index);
                    bool decal = c_render_method::get_is_decal(
                        materials[part->render_method_index].render_method.index);
                    transparent = transparent & !decal;

                    bool draw = false;
                    if (render_transparent && transparent)
                    {
                        draw = true;
                    }
                    else if (!render_transparent && !transparent)
                    {
                        draw = true;
                    }

                    if (draw)
                    {
                        bool skip_setup = !b_first_part;
                        render_object_mesh_part(geometry, materials, mesh, part, pass, skip_setup);
                        b_first_part = false;
                    }
                }
            }
        }
    }

cleanup:
    return result;
}

void render_object_mesh_part(
    s_render_geometry const * render_geometry,
    geometry_material const * materials,
    s_mesh const * mesh,
    s_part const * part,
    e_pass pass,
    bool skip_setup)
{
    s_compression_info const * compression_info = static_cast<s_compression_info const *>(
        tag_block_get_element_with_size(&render_geometry->compression_infos, 0, sizeof(s_compression_info)));
    render_mesh_submit_compression(compression_info);

    s_cluster_reference cluster_ref;
    {
        s_model_skinning_matrix identity_matrix;
        s_model_skinning_matrix identity_matrices[k_maximum_object_skinning_matrices];
        {
            long matrix_count = 70;
            set_real_vector4d(&identity_matrix.x, 1.0f, 0.0f, 0.0f, 0.0f);
            set_real_vector4d(&identity_matrix.y, 0.0f, 1.0f, 0.0f, 0.0f);
            set_real_vector4d(&identity_matrix.z, 0.0f, 0.0f, 1.0f, 0.0f);
            for (long matrix_index = 0; matrix_index < k_maximum_object_skinning_matrices; matrix_index++)
            {
                identity_matrices[matrix_index] = identity_matrix;
            }
            render_mesh_submit_skinning(identity_matrices, k_maximum_object_skinning_matrices);
        }
    }

    cluster_ref.bsp_index = NONE;
    cluster_ref.cluster_index = 0xFF;
    render_method_submit_data(true, NONE, cluster_ref, NONE, 0.0f, g_object_change_colors, NONE, NULL);

    {
        static long profiler_definition_index = profiler_add_new_definition("render_object_mesh_part", 5, k_imposter_snapshot_source_file, 724);
        c_profile_instance profile_instance(profiler_definition_index);
        if (g_profiler_collection_enabled)
        {
            profile_instance.begin();
        }

        render_mesh_part(
            render_geometry,
            mesh,
            part,
            pass,
            NULL,
            &materials[part->render_method_index].render_method,
            _lightmap_availability_default,
            _lighting_policy_modifier_default,
            true,
            false,
            NONE);
    }

    render_method_submit_valid(false);
}

bool c_imposter_snapshot::save_object_skinning_info(char const * base_filename, long object_index, char * error_message)
{
    render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', object_index));
    s_render_geometry const * model_geom = &render_model->render_geometry;
    s_compression_info const * compression_info = static_cast<s_compression_info const *>(
        tag_block_get_element_with_size(&model_geom->compression_infos, 0, sizeof(s_compression_info)));
    assert_decomp(compression_info!=NULL, k_imposter_snapshot_source_file, 779);

    bool file_opened;
    unsigned long open_error;
    s_file_reference file_ref;
    {
        bool succeeded;
        {
            char filename[256];
            csnzprintf(filename, sizeof(filename), "%s.osk", base_filename);

            create_report_file_reference(&file_ref, filename, false);
            if (!file_create(&file_ref))
            {
                if (error_message != NULL)
                {
                    sprintf(error_message, "fail to create osk file %s", filename);
                }
                succeeded = false;
                goto cleanup;
            }

            file_opened = file_open(&file_ref, 2, &open_error);
            if (file_opened)
            {
                unsigned char identity_node_map[255];
                {
                    c_file_formatted_output output(&file_ref);
        for (long node_index = 0; node_index < MAXIMUM_NODES_PER_MODEL; node_index++)
        {
            identity_node_map[node_index] = static_cast<unsigned char>(node_index);
        }

        for (long region_index = 0; region_index < render_model->regions.count; region_index++)
        {
            render_model_region * region = static_cast<render_model_region *>(
                tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
            for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
            {
                render_model_permutation * permutation = static_cast<render_model_permutation *>(
                    tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(render_model_permutation)));
                long mesh_index = permutation->mesh_index;
                bool wrote_mesh = false;

                if (mesh_index != NONE)
                {
                    unsigned char const * node_map = NULL;
                    if (render_model != NULL && (render_model->flags & FLAG(_render_model_has_node_maps_bit)))
                    {
                        s_render_geometry const * geometry = &render_model->render_geometry;
                        if (geometry->per_mesh_node_map.count > mesh_index)
                        {
                            s_per_mesh_node_map const * mesh_node_map = static_cast<s_per_mesh_node_map const *>(
                                tag_block_get_element_with_size(&geometry->per_mesh_node_map, mesh_index, sizeof(s_per_mesh_node_map)));
                            node_map = static_cast<unsigned char const *>(mesh_node_map->node_map.address);
                        }
                    }
                    else
                    {
                        node_map = identity_node_map;
                    }

                    s_mesh const * mesh = static_cast<s_mesh const *>(
                        tag_block_get_element_with_size(&model_geom->meshes, mesh_index, sizeof(s_mesh)));
                    long buffer_index = mesh_get_vertex_buffer_index_safe(mesh, _vertex_buffer_usage_standard);
                    if (buffer_index != NONE)
                    {
                        c_rasterizer_vertex_buffer * vertex_buffer = (buffer_index != NONE)
                            ? render_geometry_get_vertex_buffer(model_geom, buffer_index)
                            : NULL;
                        long index_buffer_index;
                        bool has_valid_vertex =
                            (mesh->vertex_type == _vertex_type_rigid ||
                            mesh->vertex_type == _vertex_type_rigid_compressed_position ||
                            mesh->vertex_type == _vertex_type_skinned ||
                            mesh->vertex_type == _vertex_type_skinned_compressed_position) ? true : false;

                        index_buffer_index = static_cast<unsigned short>(mesh->index_buffer_index);
                        c_rasterizer_index_buffer * index_buffer = (index_buffer_index != NONE)
                            ? render_geometry_get_index_buffer(model_geom, index_buffer_index)
                            : NULL;
                        e_primitive_type primitive_type = index_buffer
                            ? index_buffer->get_primitive_type()
                            : static_cast<e_primitive_type>(NONE);
                        bool has_valid_primitive =
                            (primitive_type == _primitive_type_triangle_list ||
                            primitive_type == _primitive_type_triangle_strip) ? true : false;

                        if (vertex_buffer != NULL && index_buffer != NULL && has_valid_primitive && has_valid_vertex)
                        {
                            long vertex_count = vertex_buffer->get_vertex_count();
                            long triangle_count = 0;
                            for (long part_index = 0; part_index < mesh->parts.count; part_index++)
                            {
                                s_part const * part = static_cast<s_part const *>(
                                    tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part)));
                                long tris = (primitive_type == _primitive_type_triangle_list)
                                    ? (part->index_count / 3)
                                    : (part->index_count - 2);
                                tris = (tris > 0) ? tris : 0;
                                triangle_count += tris;
                            }

                            output.printf(
                                "region %d   permutation %d    vertex_count %d    vertex_type  %s\ttriangle_count %d\r\n",
                                region_index,
                                permutation_index,
                                vertex_count,
                                (mesh->vertex_type == _vertex_type_skinned || mesh->vertex_type == _vertex_type_skinned_compressed_position)
                                    ? "skinned"
                                    : "rigid",
                                triangle_count);

                            if (mesh->vertex_type == _vertex_type_skinned || mesh->vertex_type == _vertex_type_skinned_compressed_position)
                            {
                                void const * vertex_data = vertex_buffer->read_lock(true);
                                for (long vertex_index = 0; vertex_index < vertex_count; vertex_index++)
                                {
                                    if (mesh->vertex_type == _vertex_type_skinned)
                                    {
                                        s_skinned_vertex_uncompressed const * vert =
                                            reinterpret_cast<s_skinned_vertex_uncompressed const *>(vertex_data) + vertex_index;
                                        real_point3d normalized_pos;
                                        real_point3d position;
                                        normalized_pos.x = uncompress_word_to_real_normalized(vert->position[0]);
                                        normalized_pos.y = uncompress_word_to_real_normalized(vert->position[1]);
                                        normalized_pos.z = uncompress_word_to_real_normalized(vert->position[2]);
                                        uncompress_position3d(compression_info, &normalized_pos, &position);

                                        output.printf(
                                            "v %5d    pos %8.3f %8.3f %8.3f    node_idx %3d %3d %3d %3d    node_wgt %5.3f %5.3f %5.3f %5.3f\r\n",
                                            vertex_index,
                                            position.x,
                                            position.y,
                                            position.z,
                                            node_map[vert->node_indices[0]],
                                            node_map[vert->node_indices[1]],
                                            node_map[vert->node_indices[2]],
                                            node_map[vert->node_indices[3]],
                                            uncompress_byte_to_real_normalized(vert->node_weights[0]),
                                            uncompress_byte_to_real_normalized(vert->node_weights[1]),
                                            uncompress_byte_to_real_normalized(vert->node_weights[2]),
                                            uncompress_byte_to_real_normalized(vert->node_weights[3]));
                                    }
                                    else
                                    {
                                        assert_decomp(
                                            mesh->vertex_type==_vertex_type_skinned_compressed_position,
                                            k_imposter_snapshot_source_file,
                                            904);
                                        s_skinned_vertex_compressed const * vert =
                                            reinterpret_cast<s_skinned_vertex_compressed const *>(vertex_data) + vertex_index;
                                        vector4d normalized_pos;
                                        real_point3d position;
                                        uncompress_UDec4_to_real_vector4d_normalized(vert->compressed_position, &normalized_pos);
                                        uncompress_position3d(
                                            compression_info,
                                            reinterpret_cast<real_point3d const *>(&normalized_pos),
                                            &position);

                                        output.printf(
                                            "v %5d    pos %8.3f %8.3f %8.3f    node_idx %3d %3d %3d %3d    node_wgt %5.3f %5.3f %5.3f %5.3f\r\n",
                                            vertex_index,
                                            position.x,
                                            position.y,
                                            position.z,
                                            node_map[vert->node_indices[0]],
                                            node_map[vert->node_indices[1]],
                                            node_map[vert->node_indices[2]],
                                            node_map[vert->node_indices[3]],
                                            uncompress_byte_to_real_normalized(vert->node_weights[0]),
                                            uncompress_byte_to_real_normalized(vert->node_weights[1]),
                                            uncompress_byte_to_real_normalized(vert->node_weights[2]),
                                            uncompress_byte_to_real_normalized(vert->node_weights[3]));
                                    }
                                }
                                vertex_buffer->unlock();
                            }
                            else if (mesh->vertex_type == _vertex_type_rigid || mesh->vertex_type == _vertex_type_rigid_compressed_position)
                            {
                                void const * data = vertex_buffer->read_lock(true);
                                long rigid_node_index = mesh->rigid_node_index;
                                assert_decomp(rigid_node_index != NONE, k_imposter_snapshot_source_file, 933);
                                for (long vertex_index = 0; vertex_index < vertex_count; vertex_index++)
                                {
                                    if (mesh->vertex_type == _vertex_type_rigid)
                                    {
                                        s_rigid_vertex_uncompressed const * vert =
                                            reinterpret_cast<s_rigid_vertex_uncompressed const *>(data) + vertex_index;
                                        real_point3d normalized_pos;
                                        real_point3d position;
                                        normalized_pos.x = uncompress_word_to_real_normalized(vert->position[0]);
                                        normalized_pos.y = uncompress_word_to_real_normalized(vert->position[1]);
                                        normalized_pos.z = uncompress_word_to_real_normalized(vert->position[2]);
                                        uncompress_position3d(compression_info, &normalized_pos, &position);

                                        output.printf(
                                            "v %5d    pos %8.3f %8.3f %8.3f    node_idx %3d %3d %3d %3d    node_wgt %5.3f %5.3f %5.3f %5.3f\r\n",
                                            vertex_index,
                                            position.x,
                                            position.y,
                                            position.z,
                                            rigid_node_index,
                                            0,
                                            0,
                                            0,
                                            1.0,
                                            0.0,
                                            0.0,
                                            0.0);
                                    }
                                    else
                                    {
                                        assert_decomp(
                                            mesh->vertex_type==_vertex_type_rigid_compressed_position,
                                            k_imposter_snapshot_source_file,
                                            958);
                                        s_rigid_vertex_compressed const * vert =
                                            reinterpret_cast<s_rigid_vertex_compressed const *>(data) + vertex_index;
                                        vector4d normalized_pos;
                                        real_point3d position;
                                        uncompress_UDec4_to_real_vector4d_normalized(vert->compressed_position, &normalized_pos);
                                        uncompress_position3d(
                                            compression_info,
                                            reinterpret_cast<real_point3d const *>(&normalized_pos),
                                            &position);

                                        output.printf(
                                            "v %5d    pos %8.3f %8.3f %8.3f    node_idx %3d %3d %3d %3d    node_wgt %5.3f %5.3f %5.3f %5.3f\r\n",
                                            vertex_index,
                                            position.x,
                                            position.y,
                                            position.z,
                                            rigid_node_index,
                                            0,
                                            0,
                                            0,
                                            1.0,
                                            0.0,
                                            0.0,
                                            0.0);
                                    }
                                }
                                vertex_buffer->unlock();
                            }
                            else
                            {
                                assert_decomp(false, k_imposter_snapshot_source_file, 978);
                            }

                            {
                            long triangle_count_checker = 0;
                            unsigned short * indices = index_buffer->write_lock();
                            for (long part_index = 0; part_index < mesh->parts.count; part_index++)
                            {
                                s_part const * part = static_cast<s_part const *>(
                                    tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part)));
                                if (primitive_type == _primitive_type_triangle_list)
                                {
                                    for (long tri_index = 0; tri_index < part->index_count / 3; tri_index++)
                                    {
                                        unsigned short * tri = &indices[part->index_start + tri_index * 3];
                                        output.printf(
                                            "f %5d\t%8d\t%8d\t%8d\r\n",
                                            tri_index,
                                            tri[0],
                                            tri[1],
                                            tri[2]);
                                        triangle_count_checker++;
                                    }
                                }
                                else if (primitive_type == _primitive_type_triangle_strip)
                                {
                                    for (long tri_index = 0; tri_index < part->index_count - 2; tri_index++)
                                    {
                                        unsigned short * tri = &indices[part->index_start + tri_index];
                                        if ((tri_index % 2) == 0)
                                        {
                                            output.printf(
                                                "f %5d\t\t%6d %6d %6d\r\n",
                                                tri_index,
                                                tri[0],
                                                tri[1],
                                                tri[2]);
                                        }
                                        else
                                        {
                                            output.printf(
                                                "f %5d\t\t%6d %6d %6d\r\n",
                                                tri_index,
                                                tri[0],
                                                tri[2],
                                                tri[1]);
                                        }
                                        triangle_count_checker++;
                                    }
                                }
                                else
                                {
                                    assert_decomp(false, k_imposter_snapshot_source_file, 1020);
                                }
                            }
                            index_buffer->unlock();
                            assert_decomp(triangle_count_checker == triangle_count, k_imposter_snapshot_source_file, 1023);
                            }
                            wrote_mesh = true;
                        }
                    }
                }

                if (!wrote_mesh)
                {
                    output.printf(
                        "region %d   permutation %d    vertex_count -1    vertex_type  unknown\ttriangle_count -1\r\n",
                        region_index,
                        permutation_index);
                }
                output.printf("\r\n\r\n");
            }
                output.printf("\r\n\r\n");
                }
            }
        }
    }

    if (file_opened)
    {
        file_close(&file_ref);
        succeeded = true;
    }
    else
    {
        succeeded = false;
    }

cleanup:
    return succeeded;
    }
}

void uncompress_position3d(
    s_compression_info const * compression_info,
    real_point3d const * compressed_position,
    real_point3d * uncompressed_position)
{
    real_point3d size;
    size.x = compression_info->position_bounds.x1 - compression_info->position_bounds.x0;
    size.y = compression_info->position_bounds.y1 - compression_info->position_bounds.y0;
    size.z = compression_info->position_bounds.z1 - compression_info->position_bounds.z0;
    uncompressed_position->x = compression_info->position_bounds.x0 + size.x * (compressed_position->x);
    uncompressed_position->y = compression_info->position_bounds.y0 + size.y * (compressed_position->y);
    uncompressed_position->z = compression_info->position_bounds.z0 + size.z * (compressed_position->z);
}

float uncompress_byte_to_real_normalized(unsigned char value)
{
    return static_cast<float>(value) / 255.0f;
}

long mesh_get_vertex_buffer_index_safe(s_mesh const * mesh, long usage_index)
{
    long result = NONE;
    if (usage_index >= 0 && static_cast<unsigned long>(usage_index) < k_maximum_vertex_buffer_usages && mesh->vertex_buffer_indices[usage_index] != 0xFFFF)
    {
        result = mesh->vertex_buffer_indices[usage_index];
    }
    return result;
}

bool c_imposter_snapshot::save_object_snapshot_settings(
    char const * base_filename,
    char const * model_filename,
    long object_index,
    long width,
    long height,
    char * error_message)
{
    unsigned long file_error;
    s_file_reference file_ref;
    {
        bool succeeded;
        {
            char filename[256];
            csnzprintf(filename, sizeof(filename), "%s.oss", base_filename);

            create_report_file_reference(&file_ref, filename, false);
            if (!file_create(&file_ref))
            {
                if (error_message != NULL)
                {
                    sprintf(error_message, "fail to create oss file %s", filename);
                }
                succeeded = false;
                goto cleanup;
            }

            if (file_open(&file_ref, 2, &file_error))
            {
                float radius;
                {
                    c_file_formatted_output output(&file_ref);
                    output.printf("snapshot_type object\r\n");
                    output.printf("width %d        height %d\r\n", width, height);
                    output.printf("camera %d        light %d\r\n", k_snapshot_camera_count, k_snapshot_view_light_count);

                    {
                        s_render_geometry const * geometry;
                        {
                            real_point3d object_center;
                            get_object_boundings(object_index, &object_center, &radius);
                            output.printf(
                                "object_center %f %f %f        radius %f\r\n",
                                object_center.x,
                                object_center.y,
                                object_center.z,
                                radius);
                        }
                        output.printf("\r\n");
                        output.printf("model_filename %s\r\n", model_filename);

                        render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', object_index));
                        {
                            geometry = &render_model->render_geometry;
                            output.printf("region_count %d\r\n", render_model->regions.count);

                for (long region_index = 0; region_index < render_model->regions.count; region_index++)
                {
                    render_model_region * region = static_cast<render_model_region *>(
                        tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
                    output.printf("permutation_count %d   meshes_index_and_vertex_count ", region->permutations.count);

                    for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
                    {
                        render_model_permutation * permutation = static_cast<render_model_permutation *>(
                            tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(render_model_permutation)));
                        long mesh_index = permutation->mesh_index;
                        if (NONE == mesh_index)
                        {
                            output.printf("    -1 -1 ");
                        }
                        else
                        {
                            s_mesh const * mesh = static_cast<s_mesh const *>(
                                tag_block_get_element_with_size(&geometry->meshes, mesh_index, sizeof(s_mesh)));
                            long vertex_buffer_index = mesh_get_vertex_buffer_index_safe(mesh, _vertex_buffer_usage_standard);
                            if (vertex_buffer_index != NONE)
                            {
                                c_rasterizer_vertex_buffer * vertex_buffer = render_geometry_get_vertex_buffer(geometry, vertex_buffer_index);
                                long vertex_count = vertex_buffer->get_vertex_count();
                                output.printf("    %2d %d ", mesh_index, vertex_count);
                            }
                            else
                            {
                                output.printf("    %2d %d ", mesh_index, 0);
                            }
                        }
                    }
                    output.printf("\r\n");
                }
                output.printf("\r\n");
                }
            }

            for (long camera_index = 0; camera_index < k_snapshot_camera_count; camera_index++)
            {
                float const * camera = k_snapshot_camera_settings[camera_index];
                output.printf(
                    "camera_%02d        forward %f %f %f        up %f %f %f\r\n",
                    camera_index,
                    camera[0],
                    camera[1],
                    camera[2],
                    camera[3],
                    camera[4],
                    camera[5]);
            }
            output.printf("\r\n");

            for (long light_index = 0; light_index < k_snapshot_view_light_count; light_index++)
            {
                float const * light = k_snapshot_view_light_directions[light_index];
                output.printf(
                    "view_light_%02d       view %f %f %f\t\tlight %f %f %f\r\n",
                    light_index,
                    light[0],
                    light[1],
                    light[2],
                    light[3],
                    light[4],
                    light[5]);
            }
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

bool c_imposter_snapshot::get_object_boundings(long object_index, real_point3d * center, float * radius)
{
    bool succeeded = false;
    bool first_vertex;
    static long cached_object_index = NONE;
    static real_point3d cached_center;
    static float cached_radius;

    if (object_index == cached_object_index)
    {
        *center = cached_center;
        *radius = cached_radius;
        succeeded = true;
    }
    else
    {
        s_compression_info const * compression_info;
        render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', object_index));
        {
            s_render_geometry const * render_geometry = &render_model->render_geometry;
            compression_info = static_cast<s_compression_info const *>(
                tag_block_get_element_with_size(&render_geometry->compression_infos, 0, sizeof(s_compression_info)));
            assert_decomp(compression_info!=NULL, k_imposter_snapshot_source_file, 1228);

            real_point3d max_pos = *global_origin3d;
            real_point3d min_pos = *global_origin3d;
            first_vertex = true;

        for (long region_index = 0; region_index < render_model->regions.count; region_index++)
        {
            render_model_region * region = static_cast<render_model_region *>(
                tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
            for (long permutation_index = 0; permutation_index < region->permutations.count; permutation_index++)
            {
                render_model_permutation * permutation = static_cast<render_model_permutation *>(
                    tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(render_model_permutation)));
                long mesh_index = permutation->mesh_index;
                if (mesh_index != NONE)
                {
                    s_mesh const * mesh = static_cast<s_mesh const *>(
                        tag_block_get_element_with_size(&render_geometry->meshes, mesh_index, sizeof(s_mesh)));
                    long vertex_buffer_index = mesh_get_vertex_buffer_index_safe(mesh, _vertex_buffer_usage_standard);
                    if (vertex_buffer_index != NONE)
                    {
                        long vertex_count;
                        c_rasterizer_vertex_buffer * vertex_buffer = render_geometry_get_vertex_buffer(render_geometry, vertex_buffer_index);
                        vertex_count = vertex_buffer->get_vertex_count();
                        if (mesh->vertex_type == _vertex_type_skinned || mesh->vertex_type == _vertex_type_skinned_compressed_position)
                        {
                            void const * vertex_data = vertex_buffer->read_lock(true);
                            for (long vertex_index = 0; vertex_index < vertex_count; vertex_index++)
                            {
                                s_skinned_vertex_uncompressed const * vertex =
                                    reinterpret_cast<s_skinned_vertex_uncompressed const *>(vertex_data) + vertex_index;
                                real_point3d pos;
                                {
                                    real_point3d normalized_pos;
                                    normalized_pos.x = uncompress_word_to_real_normalized(vertex->position[0]);
                                    normalized_pos.y = uncompress_word_to_real_normalized(vertex->position[1]);
                                    normalized_pos.z = uncompress_word_to_real_normalized(vertex->position[2]);
                                    uncompress_position3d(compression_info, &normalized_pos, &pos);
                                }

                                if (first_vertex)
                                {
                                    max_pos = pos;
                                    min_pos = pos;
                                    first_vertex = false;
                                }
                                else
                                {
                                    set_max_min(pos.x, max_pos.x, min_pos.x);
                                    set_max_min(pos.y, max_pos.y, min_pos.y);
                                    set_max_min(pos.z, max_pos.z, min_pos.z);
                                }
                            }
                            vertex_buffer->unlock();
                        }
                        else if (mesh->vertex_type == _vertex_type_rigid || mesh->vertex_type == _vertex_type_rigid_compressed_position)
                        {
                            void const * data = vertex_buffer->read_lock(true);
                            long rigid_node_index = mesh->rigid_node_index;
                            assert_decomp(rigid_node_index != NONE, k_imposter_snapshot_source_file, 1285);
                            for (long vertex_index = 0; vertex_index < vertex_count; vertex_index++)
                            {
                                s_rigid_vertex_uncompressed const * vertex =
                                    reinterpret_cast<s_rigid_vertex_uncompressed const *>(data) + vertex_index;
                                real_point3d pos;
                                {
                                    real_point3d normalized_pos;
                                    normalized_pos.x = uncompress_word_to_real_normalized(vertex->position[0]);
                                    normalized_pos.y = uncompress_word_to_real_normalized(vertex->position[1]);
                                    normalized_pos.z = uncompress_word_to_real_normalized(vertex->position[2]);
                                    uncompress_position3d(compression_info, &normalized_pos, &pos);
                                }

                                if (first_vertex)
                                {
                                    max_pos = pos;
                                    min_pos = pos;
                                    first_vertex = false;
                                }
                                else
                                {
                                    set_max_min(pos.x, max_pos.x, min_pos.x);
                                    set_max_min(pos.y, max_pos.y, min_pos.y);
                                    set_max_min(pos.z, max_pos.z, min_pos.z);
                                }
                            }
                            vertex_buffer->unlock();
                        }
                    }
                }
            }
        }

        set_real_point3d(
            center,
            0.5f * (max_pos.x + min_pos.x),
            0.5f * (max_pos.y + min_pos.y),
            0.5f * (max_pos.z + min_pos.z));

        vector3d object_size;
        object_size.i = max_pos.x - min_pos.x;
        object_size.j = max_pos.y - min_pos.y;
        object_size.k = max_pos.z - min_pos.z;
        assert_decomp(object_size.i>= 0, k_imposter_snapshot_source_file, 1333);
        assert_decomp(object_size.j>= 0, k_imposter_snapshot_source_file, 1334);
        assert_decomp(object_size.k>= 0, k_imposter_snapshot_source_file, 1335);

        float object_max = MAX(MAX(object_size.i, object_size.j), object_size.k);
        assert_decomp(object_max >= 0, k_imposter_snapshot_source_file, 1338);

        if (object_max < 0.0001f)
        {
            *radius = 0.001f;
        }
        else
        {
            *radius = (1.1f * object_max) / 2.0f;
        }

        succeeded = true;
        cached_object_index = object_index;
        cached_center = *center;
        cached_radius = *radius;
        }
    }

    return succeeded;
}

long set_max_min(float value, float & max_value, float & min_value)
{
    long result = 0;
    if (value > max_value)
    {
        max_value = value;
        result = 1;
    }
    if (value < min_value)
    {
        min_value = value;
        result = -1;
    }
    return result;
}

void c_imposter_snapshot::render_thumbnail_mesh(
    long object_index,
    long render_region_count,
    long const * region_indices,
    long const * permutation_indices,
    e_pass pass,
    bool render_transparent)
{
    render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', object_index));
    assert_decomp(render_model, k_imposter_snapshot_source_file, 1368);
    assert_decomp(render_region_count <= render_model->regions.count, k_imposter_snapshot_source_file, 1369);

    for (long index = 0; index < render_region_count; index++)
    {
        long region_index = region_indices[index];
        long permutation_index = permutation_indices[index];
        render_object_mesh(object_index, region_index, permutation_index, pass, render_transparent);
    }
}

void c_imposter_snapshot::generate_thumbnails(void)
{
    if (screenshot_should_render_object_thumbnails())
    {
        bool success = true;
        long model_id = NONE;
        char src_filename[256];
        char output_filename[256];

        screenshot_get_object_thumbnail_settings(&model_id, src_filename, output_filename);
        clear_snapshot_settings();

        vector3d cam_fwd;
        vector3d cam_up_dir;
        vector3d dir_light_vec;
        rgb_color dir_light_color;
        unsigned int bg_r_val;
        unsigned int green_val;
        unsigned int cb;
        unsigned long bk_color;
        unsigned int resolution;
        char error_message[256];
        FILE * file_ptr;

        s_file_reference config_file_ref;
        file_reference_create_from_path(&config_file_ref, src_filename, false);
        if (file_exists(&config_file_ref))
        {
            file_ptr = fopen(src_filename, "r");
            if (file_ptr != NULL)
            {
                fscanf(file_ptr, "%f %f %f\n", &cam_fwd.i, &cam_fwd.j, &cam_fwd.k);
                fscanf(file_ptr, "%f %f %f\n", &cam_up_dir.i, &cam_up_dir.j, &cam_up_dir.k);
                fscanf(file_ptr, "%f %f %f\n", &dir_light_vec.i, &dir_light_vec.j, &dir_light_vec.k);
                fscanf(file_ptr, "%f %f %f\n", &dir_light_color.red, &dir_light_color.green, &dir_light_color.blue);
                fscanf(file_ptr, "%u %u %u\n", &bg_r_val, &green_val, &cb);
                fscanf(file_ptr, "%u", &resolution);
                fclose(file_ptr);

                normalize3d(&cam_fwd);
                normalize3d(&cam_up_dir);
                normalize3d(&dir_light_vec);

                if (valid_real_vector3d_axes2(&cam_fwd, &cam_up_dir) &&
                    valid_real_vector3d(&dir_light_vec) &&
                    bg_r_val >= 0 && bg_r_val <= 255 &&
                    green_val >= 0 && green_val <= 255 &&
                    cb >= 0 && cb <= 255)
                {
                    bk_color = 0xFF000000 | (bg_r_val << 16) | (green_val << 8) | cb;
                }
                else
                {
                    generate_event(_event_error, "imposters:object_thumbnails: data in config file '%s' is invalid", src_filename);
                    success = false;
                }
            }
            else
            {
                generate_event(_event_error, "imposters:object_thumbnails: config file '%s' couldn't be opened", src_filename);
                success = false;
            }
        }
        else
        {
            generate_event(_event_error, "imposters:object_thumbnails: config file '%s' doesn't exist", src_filename);
            success = false;
        }

        if (success && model_id != NONE)
        {
            s_model_definition * model = static_cast<s_model_definition *>(tag_get('hlmt', model_id));
            long render_model_index = model->render_model.index;
            if (render_model_index != NONE)
            {
                long regions_count;
                long perm_count[k_maximum_thumbnail_regions];
                long region_indices[k_maximum_thumbnail_regions];
                long perm_idx[k_maximum_thumbnail_regions];
                get_object_region_info(render_model_index, &regions_count, perm_count);
                if (regions_count >= 1 && regions_count <= k_maximum_thumbnail_regions)
                {
                    for (long region_index = 0; region_index < regions_count; region_index++)
                    {
                        long current_region = region_index;
                        region_indices[region_index] = current_region;
                        perm_idx[region_index] = 0;
                    }

                    success = generate_object_thumbnail(
                        render_model_index,
                        regions_count,
                        region_indices,
                        perm_idx,
                        &cam_fwd,
                        &cam_up_dir,
                        &dir_light_vec,
                        &dir_light_color,
                        bk_color,
                        resolution,
                        output_filename,
                        error_message);
                    if (!success)
                    {
                        generate_event(_event_error, "imposters:object_thumbnails: generate_object_thumbnail() failed with message '%s'", error_message);
                    }
                }
                else
                {
                    generate_event(_event_error, "imposters:object_thumbnails: invalid region count '%i'", regions_count);
                    success = false;
                }
            }
            else
            {
                generate_event(_event_error, "imposters:object_thumbnails: tag file not loaded");
                success = false;
            }
        }

        telnet_console_printf("imposters:object_thumbnails: %s", success ? "TASK SUCCEEDED" : "TASK FAILED");
    }
}

bool c_imposter_snapshot::generate_object_thumbnail(
    long render_model_index,
    long render_region_count,
    long const * region_indices,
    long const * permutation_indices,
    vector3d const * camera_forward,
    vector3d const * camera_up,
    vector3d const * light_direction,
    rgb_color const * light_color,
    unsigned long clear_color,
    long image_size,
    char const * filename,
    char * error_message)
{
    c_view_stack * top_view;
    bool succeeded;
    render_model_definition * render_model;
    real_rectangle2d destination_bounds;
    {
        real_rectangle2d source_bounds;
        bool old_lightmap_shadows;
        bool unused_result;
        source_bounds.x0 = 0.0f;
        source_bounds.x1 = 1.0f;
        source_bounds.y0 = 0.0f;
        source_bounds.y1 = 1.0f;
        destination_bounds = source_bounds;
        succeeded = false;

    if (render_model_index == NONE)
    {
        sprintf(error_message, "no valid render model");
        goto cleanup;
    }

    render_model = static_cast<render_model_definition *>(tag_get('mode', render_model_index));
    assert_decomp(render_model, k_imposter_snapshot_source_file, 1540);

    if (render_region_count > render_model->regions.count)
    {
        sprintf(error_message, "render_region_count > render_model->regions.count");
        goto cleanup;
    }

    for (long index = 0; index < render_region_count; index++)
    {
        long region_index = region_indices[index];
        if (region_index < 0 || region_index > render_model->regions.count)
        {
            sprintf(error_message, "invalid region index");
            goto cleanup;
        }

        render_model_region * region = static_cast<render_model_region *>(
            tag_block_get_element_with_size(&render_model->regions, region_index, sizeof(render_model_region)));
        assert_decomp(region, k_imposter_snapshot_source_file, 1558);

        long permutation_index = permutation_indices[index];
        if (permutation_index < 0 || permutation_index > region->permutations.count)
        {
            sprintf(error_message, "invalid permutation index");
            goto cleanup;
        }
    }

    if (!open_snapshot_file(filename, 1, 1, image_size, image_size))
    {
        sprintf(error_message, "fail to create tiff: %s", filename);
        goto cleanup;
    }

    setup_state();
    setup_thumbnail_camera(render_model_index, camera_forward, camera_up, image_size);
    c_view_stack::begin(get_view_stack_element(), render_setup);
    c_rasterizer::begin_frame();

    g_object_change_colors[0] = 0x00FF0000;
    g_object_change_colors[1] = 0x0000FF00;
    g_object_change_colors[2] =
        g_object_change_colors[3] = 0x00000000;

    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_texaccum], "albedo");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_texaccum);
        c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
        c_rasterizer_states::setup_and_clear_initial_targets(false, 0);
        c_rasterizer::clear(17, 0, 1.0f, 0);
        c_rasterizer::clear(18, 0, 1.0f, 0);
        c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(true);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
        c_rasterizer_states::set_color_write_enable(0, 7);
        c_rasterizer_states::set_color_write_enable(1, 7);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        render_thumbnail_mesh(render_model_index, render_region_count, region_indices, permutation_indices, _pass_albedo, false);
        c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(false);
        c_surface::set_all(_surface_depth_stencil, _surface_albedo, _surface_normal, _surface_disable, _surface_disable);
        c_rasterizer_states::restore_last_viewport();
        c_rasterizer_states::restore_last_scissor_rect();
        top_view = c_view_stack::top();
        c_rasterizer::end_albedo(&top_view->get_rasterizer_camera()->window_pixel_bounds, false, unused_result);
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_texaccum);
        RASTERIZER_PIX_END_EVENT();
    }

    c_lighting_interface::clear_cached_states();
    c_lighting_interface::clear_cache_per_frame();
    c_lighting_interface::set_simple_directional_light(light_direction, light_color);

    old_lightmap_shadows = render_lightmap_shadows_enabled;
    render_lightmap_shadows_enabled = false;
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_static_lighting], "static_lighting");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_static_lighting);
        c_rasterizer_states::setup_targets_static_lighting(1.0f, 1.0f, 0.0f, true);
        c_rasterizer::clear(17, clear_color, 1.0f, 0);
        submit_albedo_and_normal_buffers();
        c_lights_view::submit_light_draw_list_to_shader(NULL, 0);
        c_rasterizer_states::end_high_quality_blend();
        c_rasterizer_shaders::set_gprs_allocation(_gpr_allocation_static_lighting);
        c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(true);
        clear_shadow_mask_texture_as_white();
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
        c_rasterizer_states::set_color_write_enable(0, 7);
        c_rasterizer_states::set_color_write_enable(1, 7);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        render_thumbnail_mesh(render_model_index, render_region_count, region_indices, permutation_indices, _pass_static_lighting, false);
        c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(false);
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_static_lighting);
        RASTERIZER_PIX_END_EVENT();
    }

    render_method_submit_extern_texture_static(_render_method_extern_texture_lightmap_indirect);
    render_method_submit_extern_texture_static(_render_method_extern_texture_shadow_mask);
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_transparents], "transparent");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_transparents);
        c_rasterizer_states::setup_targets_static_lighting_alpha_blend(false);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
        c_rasterizer_states::set_color_write_enable(0, 7);
        c_rasterizer_states::set_color_write_enable(1, 7);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        render_thumbnail_mesh(render_model_index, render_region_count, region_indices, permutation_indices, _pass_static_lighting, true);
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_transparents);
        RASTERIZER_PIX_END_EVENT();
    }

    render_lightmap_shadows_enabled = old_lightmap_shadows;
    c_surface::resolve(_surface_accum_LDR, 0);
    c_screen_postprocess::setup_rasterizer_for_postprocess(false);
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
        &destination_bounds,
        &source_bounds);

    if (!add_snapshot_tile(0, 0, image_size, image_size, false))
    {
        sprintf(error_message, "fail to add tile into tiff: %s", filename);
        goto cleanup;
    }

    c_rasterizer::end_frame();
    c_view_stack::end();
    if (!close_snapshot_file())
    {
        sprintf(error_message, "fail to close tiff: %s", filename);
        goto cleanup;
    }

    succeeded = true;

cleanup:
    return succeeded;
    }
}
