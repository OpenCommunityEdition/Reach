/* ---------- headers */

#include <stdio.h>
#include <string.h>

#include "omaha\render\imposters\render_imposter.h"

#include "graphicslib\render_cloud.h"
#include "omaha\big_battle_squad\render_bbsquad.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\game\game_globals.h"
#include "omaha\math\real_math.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_stipple.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\render_blurs.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_information.h"
#include "omaha\render\render_mesh.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\views\render_view.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\scenario\scenario.h"
#include "omaha\visibility\visibility_collection_items.h"

/* ---------- constants */

enum
{
    k_maximum_imposter_cubemap_samples = 4,
    k_instance_imposter_definition_tag = 'iimz',
    k_imposter_instance_shader_index = 117,
    k_imposter_object_shader_index = 116,
    k_imposter_instance_vertex_type = 26,
    k_imposter_object_vertex_type = 27,
    k_imposter_stipple_stencil_ref = 160,
    k_profiler_flag_render = 5,
    k_event_name_buffer_size = 260,
};

/* ---------- prototypes */

extern bool rasterizer_force_default_lighting(void);
extern bool g_render_cloud_texture;
extern long render_debug_toggle_default_lightmaps_texaccum;

bool local_submit_atlas_texture_and_constants(s_instance_imposter_definition const * definition);
void imposter_submit_dynamic_cubemap(long sampler_index, long cubemap_bitmap_index, long bsp_index, long reference_index);
void imposter_update_cubemaps(long player_window_index, real_point3d const * position);
bool set_texture_by_bitmap_group(long sampler_index, long bitmap_tag_index, long bitmap_index);

/* ---------- globals */

static c_dynamic_cubemap_sample * g_current_imposter_cubemap_sample;
static c_dynamic_cubemap_sample g_imposter_cubemap_samples[k_maximum_imposter_cubemap_samples];
static real_point3d g_imposter_cubemap_positions[k_maximum_imposter_cubemap_samples];
bool render_debug_instance_imposter_hide_rainbows;

/* ---------- helpers */

/* ---------- public code */

void c_imposter_renderer::initialize(void)
{
    for (long index = 0; index < k_maximum_imposter_cubemap_samples; index++)
    {
        g_imposter_cubemap_samples[index].set_defaults();
        g_imposter_cubemap_positions[index] = *global_origin3d;
    }
}

void c_imposter_renderer::dispose(void)
{
}

void c_imposter_renderer::initialize_for_new_map(void)
{
    for (long index = 0; index < k_maximum_imposter_cubemap_samples; index++)
    {
        g_imposter_cubemap_samples[index].set_defaults();
        g_imposter_cubemap_positions[index] = *global_origin3d;
    }
}

void c_imposter_renderer::set_performance_throttles(void)
{
}

void c_imposter_renderer::dispose_from_old_map(void)
{
    for (long index = 0; index < k_maximum_imposter_cubemap_samples; index++)
    {
        g_imposter_cubemap_samples[index].set_defaults();
        g_imposter_cubemap_positions[index] = *global_origin3d;
    }
}

void c_imposter_renderer::game_update(void)
{
}

s_instance_imposter_definition * s_instance_imposter_definition::get(long tag_index)
{
    return (s_instance_imposter_definition *)tag_get(k_instance_imposter_definition_tag, tag_index);
}

bool local_submit_atlas_texture_and_constants(s_instance_imposter_definition const * definition)
{
    bool result = false;
    s_instance_imposter_atlas_info const * atlas_info = &definition->atlas_info;
    long bitmap_tag_index = atlas_info->bitmap_tag_index;

    if (bitmap_tag_index != NONE)
    {
        c_rasterizer_texture_ref texture_ref;
        if (bitmap_group_get_bitmap_hardware_format(bitmap_tag_index, 0, &texture_ref))
        {
            c_rasterizer_samplers::set_sampler_texture(2, texture_ref);
            c_rasterizer_samplers::set_sampler_address_mode(2, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(2, _sampler_filter_trilinear);

            vector4d atlas_constants;
            atlas_constants.i = 256.0f / (float)(atlas_info->tiles_x * atlas_info->tile_size);
            atlas_constants.j = 256.0f / (float)(atlas_info->tiles_y * atlas_info->tile_size);
            atlas_constants.k = 0.0f;
            atlas_constants.l = 0.0f;
            c_rasterizer_shaders::set_vertex_shader_constant(252, 1, &atlas_constants);
            result = true;
        }
    }

    return result;
}

void c_imposter_renderer::setup_shader(long render_mode)
{
    e_entry_point entry_point = _entry_point_default;
    if (render_mode == 2)
    {
        entry_point = _entry_point_albedo;
    }

    c_rasterizer_shaders::set_explicit_shaders(
        k_imposter_object_shader_index,
        (e_vertex_type)k_imposter_object_vertex_type,
        _transfer_vertex_none,
        entry_point);
    c_vertex_declaration_table::set(
        (e_vertex_type)k_imposter_object_vertex_type,
        _transfer_vertex_none,
        0);
}

void c_imposter_renderer::set_object_imposter_adjustments(float adjustment)
{
    vector4d constants;
    constants.i = 1.0f + adjustment;
    constants.j = constants.k = constants.l = 0.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(182, 1, &constants);
}

void imposter_submit_dynamic_cubemap(long sampler_index, long cubemap_bitmap_index, long bsp_index, long reference_index)
{
    bool submitted = false;

    if (cubemap_bitmap_index != NONE &&
        bsp_index != NONE &&
        global_structure_bsp_is_active(bsp_index))
    {
        scenario * current_scenario = global_scenario_get();
        scenario_structure_bsp_reference * bsp_reference =
            (scenario_structure_bsp_reference *)tag_block_get_element_with_size(
                &current_scenario->structure_bsp_references,
                bsp_index,
                sizeof(scenario_structure_bsp_reference));
        s_tag_reference const * bsp_tag_reference = global_structure_bsp_tag_reference_get(current_scenario, bsp_index);

        if (bsp_tag_reference->index != NONE &&
            bsp_reference->cubemap_bitmap_group_reference.index != NONE)
        {
            long bitmap_group_index = bsp_reference->cubemap_bitmap_group_reference.index;
            bitmap_group * bitmaps = (bitmap_group *)tag_get(BITMAP_GROUP_TAG, bitmap_group_index);
            if (cubemap_bitmap_index >= 0 && cubemap_bitmap_index < bitmaps->bitmaps.count)
            {
                if (render_method_submit_set_texture(sampler_index, bitmap_group_index, cubemap_bitmap_index))
                {
                    submitted = true;
                }
            }
        }
    }

    if (!submitted)
    {
        c_rasterizer_globals * rasterizer_globals = (scenario_get_game_globals()->rasterizer_globals.index != NONE)
            ? (c_rasterizer_globals *)tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index)
            : NULL;
        assert_decomp(
            rasterizer_globals,
            "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\imposters\\render_imposter.cpp",
            169);
        c_rasterizer_samplers::set_sampler_texture(
            sampler_index,
            rasterizer_globals->get_default_texture_rasterizer_texture_ref(2));
    }

    c_rasterizer_samplers::set_sampler_address_mode(sampler_index, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(sampler_index, _sampler_filter_trilinear);
}

void imposter_update_cubemaps(long player_window_index, real_point3d const * position)
{
    if (!((player_window_index >= 0 && player_window_index < k_maximum_imposter_cubemap_samples) ? 1 : 0))
    {
        return;
    }

    real_point3d * last_position = &g_imposter_cubemap_positions[player_window_index];
    float distance = distance3d(last_position, position);
    if (distance > 0.1f)
    {
        c_dynamic_cubemap_sample * sample = &g_imposter_cubemap_samples[player_window_index];
        sample->search_for_cubemap_sample(position, 0.1f);
        sample->update_cubemap_sample(distance * 0.5f);
        *last_position = *position;
    }
}

bool set_texture_by_bitmap_group(long sampler_index, long bitmap_tag_index, long bitmap_index)
{
    bool result = false;
    if (bitmap_tag_index != NONE && bitmap_index != NONE)
    {
        c_rasterizer_texture_ref texture_ref;
        if (bitmap_group_get_bitmap_hardware_format(bitmap_tag_index, bitmap_index, &texture_ref))
        {
            c_rasterizer_samplers::set_sampler_texture(sampler_index, texture_ref);
            result = true;
        }
    }
    return result;
}

void c_imposter_renderer::render_instances(void)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "instance imposters");

    c_render_information::set_attribution(
        c_render_information::_attribution_instance_imposter,
        c_render_information::_modifier_single_pass);
    c_rasterizer::primitive_reset_enable(true);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
    c_rasterizer_states::set_color_write_enable(0, 15);
    c_rasterizer_states::set_color_write_enable(1, 15);

    c_view_stack * stack;
    render_projection const * render_projection_ptr;
    render_camera const * cam;
    float pixel_dx;
    float pix_height;
    float area;
    vector3d right;
    vector4d view_constants[3];
    s_visible_instance_imposter_group * group_ref;

    stack = c_view_stack::top();
    render_projection_ptr = stack->get_rasterizer_projection();
    cam = stack->get_rasterizer_camera();

    pixel_dx = (render_projection_ptr->projection_bounds.x1 - render_projection_ptr->projection_bounds.x0) /
        (float)(cam->window_pixel_bounds.x1 - cam->window_pixel_bounds.x0);
    pix_height = (render_projection_ptr->projection_bounds.y1 - render_projection_ptr->projection_bounds.y0) /
        (float)(cam->window_pixel_bounds.y1 - cam->window_pixel_bounds.y0);
    area = -pixel_dx * pix_height;

    cross_product3d(&cam->up, &cam->forward, &right);
    normalize3d(&right);

    set_real_vector4d(&view_constants[0], pix_height * right.i, pix_height * right.j, pix_height * right.k, pixel_dx);
    set_real_vector4d(&view_constants[1], pixel_dx * cam->up.i, pixel_dx * cam->up.j, pixel_dx * cam->up.k, pix_height);
    set_real_vector4d(&view_constants[2], area * cam->forward.i, area * cam->forward.j, area * cam->forward.k, area);
    c_rasterizer_shaders::set_pixel_shader_constant(150, 3, view_constants);

    c_blur::setup_imposter_constants();

    c_rasterizer_globals * rasterizer_globals = (scenario_get_game_globals()->rasterizer_globals.index != NONE)
        ? (c_rasterizer_globals *)tag_get(RASTERIZER_GLOBALS_TAG, scenario_get_game_globals()->rasterizer_globals.index)
        : NULL;
    c_rasterizer_samplers::set_sampler_texture(3, rasterizer_globals->get_default_texture_rasterizer_texture_ref(5));
    c_rasterizer_samplers::set_sampler_address_mode(3, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(3, _sampler_filter_trilinear);

    if (c_rasterizer_shaders::set_explicit_shaders(
            k_imposter_instance_shader_index,
            (e_vertex_type)k_imposter_instance_vertex_type,
            _transfer_vertex_none,
            _entry_point_default))
    {
        c_rasterizer_states::set_stencil_mode(_stencil_mode_9);
        if (render_debug_instance_imposters)
        {
            char event_name[k_event_name_buffer_size] = "";
            {
                long group_iterator;
                for (group_ref = c_visible_items::get_global_items().imposter_groups.list_iterator_new(&group_iterator);
                    group_ref != NULL;
                    group_ref = c_visible_items::get_global_items().imposter_groups.list_iterator_next(&group_iterator))
                {
                    if ((((s_visible_instance_imposter_group_fields const *)group_ref)->flags & 2) != 0)
                    {
                        s_instance_imposter_definition * definition =
                            s_instance_imposter_definition::get(((s_visible_instance_imposter_group_fields const *)group_ref)->definition_tag_index);
                        if (((s_visible_instance_imposter_group_fields const *)group_ref)->mesh_index >= 0 &&
                            ((s_visible_instance_imposter_group_fields const *)group_ref)->mesh_index < definition->render_geometry.meshes.count)
                        {
                            s_mesh * mesh = (s_mesh *)tag_block_get_element_with_size(
                                &definition->render_geometry.meshes,
                                ((s_visible_instance_imposter_group_fields const *)group_ref)->mesh_index,
                                sizeof(s_mesh));
                            s_compression_optimized_info * compression = (s_compression_optimized_info *)tag_block_get_element_with_size(
                                &definition->render_geometry.compression_infos,
                                ((s_visible_instance_imposter_group_fields const *)group_ref)->mesh_index,
                                sizeof(s_compression_info));
                            render_mesh_submit_compression_instance_optimized(compression);
                            s_part * part = (s_part *)tag_block_get_element_with_size(
                                &mesh->parts,
                                1,
                                sizeof(s_part));
                            if (render_debug_pix_events)
                            {
                                sprintf_s(event_name, sizeof(event_name), "group %d", ((s_visible_instance_imposter_group_fields const *)group_ref)->mesh_index);
                                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], event_name);
                            }
                            render_mesh_part_instance_imposter(&definition->render_geometry, mesh, part);
                            RASTERIZER_PIX_END_EVENT();
                        }
                    }
                }
            }

            {
                s_mesh * cur_mesh = NULL;
                long bound_mesh_index = NONE;
                long last_definition_index = NONE;
                long previous_fade = NONE;
                long imposter_iterator;
                s_visible_instance_imposter * imposter_item;
                for (imposter_item = c_visible_items::get_global_items().imposters.list_iterator_new(&imposter_iterator);
                    imposter_item != NULL;
                    imposter_item = c_visible_items::get_global_items().imposters.list_iterator_next(&imposter_iterator))
                {
                    if ((((s_visible_instance_imposter_fields const *)imposter_item)->flags & 1) == 0 &&
                        (!render_debug_instance_imposter_hide_rainbows || (((s_visible_instance_imposter_fields const *)imposter_item)->flags & 4) == 0))
                    {
                        s_instance_imposter_definition * definition =
                            s_instance_imposter_definition::get(((s_visible_instance_imposter_fields const *)imposter_item)->definition_tag_index);
                        if (((s_visible_instance_imposter_fields const *)imposter_item)->element_index >= 0 &&
                            ((s_visible_instance_imposter_fields const *)imposter_item)->element_index < definition->subpart_infos.count)
                        {
                            s_instance_imposter_subpart_info * subpart_info =
                                (s_instance_imposter_subpart_info *)tag_block_get_element_with_size(
                                    &definition->subpart_infos,
                                    ((s_visible_instance_imposter_fields const *)imposter_item)->element_index,
                                    sizeof(s_instance_imposter_subpart_info));
                            if (subpart_info->mesh_index != NONE)
                            {
                                if (((s_visible_instance_imposter_fields const *)imposter_item)->definition_tag_index != last_definition_index)
                                {
                                    last_definition_index = ((s_visible_instance_imposter_fields const *)imposter_item)->definition_tag_index;
                                    bound_mesh_index = NONE;
                                }
                                if (subpart_info->mesh_index != bound_mesh_index)
                                {
                                    cur_mesh = (s_mesh *)tag_block_get_element_with_size(
                                        &definition->render_geometry.meshes,
                                        subpart_info->mesh_index,
                                        sizeof(s_mesh));
                                    s_compression_optimized_info * compression =
                                        (s_compression_optimized_info *)tag_block_get_element_with_size(
                                            &definition->render_geometry.compression_infos,
                                            subpart_info->mesh_index,
                                            sizeof(s_compression_info));
                                    render_mesh_submit_compression_instance_optimized(compression);
                                    bound_mesh_index = subpart_info->mesh_index;
                                }
                                if (previous_fade != ((s_visible_instance_imposter_fields const *)imposter_item)->fade_byte)
                                {
                                    rasterizer_stipple_set_fade_byte(((s_visible_instance_imposter_fields const *)imposter_item)->fade_byte, k_imposter_stipple_stencil_ref, true);
                                    previous_fade = ((s_visible_instance_imposter_fields const *)imposter_item)->fade_byte;
                                }
                                s_subpart * subpart = (s_subpart *)tag_block_get_element_with_size(
                                    &cur_mesh->subparts,
                                    subpart_info->subpart_index,
                                    sizeof(s_subpart));
                                if (render_debug_pix_events)
                                {
                                    sprintf_s(event_name, sizeof(event_name), "poop %d", ((s_visible_instance_imposter_fields const *)imposter_item)->element_index);
                                    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], event_name);
                                }
                                render_mesh_subpart_instance_imposter(&definition->render_geometry, cur_mesh, subpart);
                                RASTERIZER_PIX_END_EVENT();
                            }
                        }
                    }
                }
            }
        }
    }

    if (c_rasterizer_shaders::set_explicit_shaders(
            k_imposter_instance_shader_index,
            (e_vertex_type)k_imposter_instance_vertex_type,
            _transfer_vertex_none,
            _entry_point_albedo))
    {
        c_rasterizer_states::set_stencil_mode(_stencil_mode_9);
        if (render_debug_instance_imposters)
        {
            {
                long last_atlas_definition_index = NONE;
                long iter;
                s_visible_instance_imposter_group * atlas_group_entry;
                for (atlas_group_entry = c_visible_items::get_global_items().imposter_groups.list_iterator_new(&iter);
                    atlas_group_entry != NULL;
                    atlas_group_entry = c_visible_items::get_global_items().imposter_groups.list_iterator_next(&iter))
                {
                    if ((((s_visible_instance_imposter_group_fields const *)atlas_group_entry)->flags & 1) != 0)
                    {
                        s_instance_imposter_definition * definition =
                            s_instance_imposter_definition::get(((s_visible_instance_imposter_group_fields const *)atlas_group_entry)->definition_tag_index);
                        if (((s_visible_instance_imposter_group_fields const *)atlas_group_entry)->mesh_index >= 0 &&
                            ((s_visible_instance_imposter_group_fields const *)atlas_group_entry)->mesh_index < definition->render_geometry.meshes.count)
                        {
                            s_mesh * mesh = (s_mesh *)tag_block_get_element_with_size(
                                &definition->render_geometry.meshes,
                                ((s_visible_instance_imposter_group_fields const *)atlas_group_entry)->mesh_index,
                                sizeof(s_mesh));
                            s_compression_optimized_info * compression =
                                (s_compression_optimized_info *)tag_block_get_element_with_size(
                                    &definition->render_geometry.compression_infos,
                                    ((s_visible_instance_imposter_group_fields const *)atlas_group_entry)->mesh_index,
                                    sizeof(s_compression_info));
                            render_mesh_submit_compression_instance_optimized(compression);
                            if (((s_visible_instance_imposter_group_fields const *)atlas_group_entry)->definition_tag_index != last_atlas_definition_index)
                            {
                                local_submit_atlas_texture_and_constants(definition);
                                last_atlas_definition_index = ((s_visible_instance_imposter_group_fields const *)atlas_group_entry)->definition_tag_index;
                            }
                            s_part * part = (s_part *)tag_block_get_element_with_size(
                                &mesh->parts,
                                0,
                                sizeof(s_part));
                            render_mesh_part_instance_imposter(&definition->render_geometry, mesh, part);
                        }
                    }
                }

                {
                    long cur_mesh_index = NONE;
                    s_mesh * current_atlas_mesh = NULL;
                    long atlas_imposter_iterator;
                    for (s_visible_instance_imposter * item = c_visible_items::get_global_items().imposters.list_iterator_new(&atlas_imposter_iterator);
                        item != NULL;
                        item = c_visible_items::get_global_items().imposters.list_iterator_next(&atlas_imposter_iterator))
                    {
                        if ((((s_visible_instance_imposter_fields const *)item)->flags & 1) != 0 &&
                            (!render_debug_instance_imposter_hide_rainbows || (((s_visible_instance_imposter_fields const *)item)->flags & 4) == 0))
                        {
                            s_instance_imposter_definition * definition =
                                s_instance_imposter_definition::get(((s_visible_instance_imposter_fields const *)item)->definition_tag_index);
                            if (((s_visible_instance_imposter_fields const *)item)->element_index >= 0 &&
                                ((s_visible_instance_imposter_fields const *)item)->element_index < definition->subpart_infos.count)
                            {
                                s_instance_imposter_subpart_info * subpart_info =
                                    (s_instance_imposter_subpart_info *)tag_block_get_element_with_size(
                                        &definition->subpart_infos,
                                        ((s_visible_instance_imposter_fields const *)item)->element_index,
                                        sizeof(s_instance_imposter_subpart_info));
                                if (subpart_info->mesh_index != NONE)
                                {
                                    if (((s_visible_instance_imposter_fields const *)item)->definition_tag_index != last_atlas_definition_index)
                                    {
                                        local_submit_atlas_texture_and_constants(definition);
                                        last_atlas_definition_index = ((s_visible_instance_imposter_fields const *)item)->definition_tag_index;
                                        cur_mesh_index = NONE;
                                    }
                                    if (subpart_info->mesh_index != cur_mesh_index)
                                    {
                                        current_atlas_mesh = (s_mesh *)tag_block_get_element_with_size(
                                            &definition->render_geometry.meshes,
                                            subpart_info->mesh_index,
                                            sizeof(s_mesh));
                                        s_compression_optimized_info * compression =
                                            (s_compression_optimized_info *)tag_block_get_element_with_size(
                                                &definition->render_geometry.compression_infos,
                                                subpart_info->mesh_index,
                                                sizeof(s_compression_info));
                                        render_mesh_submit_compression_instance_optimized(compression);
                                        cur_mesh_index = subpart_info->mesh_index;
                                    }
                                    rasterizer_stipple_set_fade_byte(((s_visible_instance_imposter_fields const *)item)->fade_byte, k_imposter_stipple_stencil_ref, true);
                                    s_subpart * subpart = (s_subpart *)tag_block_get_element_with_size(
                                        &current_atlas_mesh->subparts,
                                        subpart_info->subpart_index,
                                        sizeof(s_subpart));
                                    render_mesh_subpart_instance_imposter(&definition->render_geometry, current_atlas_mesh, subpart);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    c_rasterizer::primitive_reset_enable(false);
    c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
    RASTERIZER_PIX_END_EVENT();
}

void c_imposter_renderer::render_object_imposters_begin(long player_window_index, long render_mode)
{
    static long s_profile_definition_index = profiler_add_new_definition(
        "render_object_imposters",
        k_profiler_flag_render,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\imposters\\render_imposter.cpp",
        573);
    c_profile_instance profile_instance(s_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    c_render_information::set_attribution(
        c_render_information::_attribution_object_imposter,
        c_render_information::_modifier_single_pass);
    c_rasterizer_shaders::set_gprs_allocation((e_gpr_allocation)2);

    if (render_mode == 2)
    {
        c_rasterizer_states::set_color_write_enable(0, 0);
        c_rasterizer_states::set_color_write_enable(0, 7);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
    }
    else
    {
        c_rasterizer_states::set_color_write_enable(0, 15);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_write);
    }

    c_rasterizer_states::set_stencil_mode(_stencil_mode_9);
    c_imposter_renderer::setup_shader(render_mode);

    float cloud_move_direction;
    float cloud_tile_scale;
    float cloud_texture_speed;
    vector4d cloud_constant;

    bool use_default_cloud = true;
    scenario * current_scenario = global_scenario_get();
    assert_decomp(
        current_scenario,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\imposters\\render_imposter.cpp",
        600);
    if (current_scenario->sky_references.count > 0)
    {
        s_scenario_sky_reference * sky_reference =
            (s_scenario_sky_reference *)tag_block_get_element_with_size(
                &current_scenario->sky_references,
                0,
                sizeof(s_scenario_sky_reference));
        if (sky_reference != NULL)
        {
            long cloud_bitmap_tag_index = *(long const *)((unsigned char const *)sky_reference + 0x28);
            if (g_render_cloud_texture && cloud_bitmap_tag_index != NONE)
            {
                set_texture_by_bitmap_group(1, cloud_bitmap_tag_index, 0);
                use_default_cloud = false;
            }
        }
    }

    if (use_default_cloud)
    {
        s_game_globals * game_globals = scenario_get_game_globals();
        c_rasterizer_globals * rasterizer_globals = (game_globals->rasterizer_globals.index != NONE)
            ? (c_rasterizer_globals *)tag_get(RASTERIZER_GLOBALS_TAG, game_globals->rasterizer_globals.index)
            : NULL;
        c_rasterizer_samplers::set_sampler_texture(1, rasterizer_globals->get_default_texture_rasterizer_texture_ref(0));
    }

    c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_wrap);
    c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_bilinear);

    get_analytical_light_cloud_texture_parameter(&cloud_tile_scale, &cloud_texture_speed, &cloud_move_direction);
    fill_analytical_light_cloud_constant(&cloud_constant, cloud_tile_scale, cloud_texture_speed, cloud_move_direction);
    c_rasterizer_shaders::set_pixel_shader_constant(74, 1, &cloud_constant);

    {
        s_game_globals * game_globals = scenario_get_game_globals();
        c_rasterizer_globals * rasterizer_globals = (game_globals->rasterizer_globals.index != NONE)
            ? (c_rasterizer_globals *)tag_get(RASTERIZER_GLOBALS_TAG, game_globals->rasterizer_globals.index)
            : NULL;
        long imposter_default_index =
            rasterizer_globals->get_material_texture_ref(c_rasterizer_globals::_material_texture_imposter_default)->index;
        set_texture_by_bitmap_group(0, imposter_default_index, 0);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_bilinear);

        render_camera const * camera = c_view_stack::top()->get_render_camera();
        imposter_update_cubemaps(player_window_index, &camera->position);
        g_current_imposter_cubemap_sample = &g_imposter_cubemap_samples[player_window_index];

        imposter_submit_dynamic_cubemap(
            2,
            *(short const *)((unsigned char const *)g_current_imposter_cubemap_sample + 0x06),
            *(char const *)((unsigned char const *)g_current_imposter_cubemap_sample + 0x00),
            *(unsigned char const *)((unsigned char const *)g_current_imposter_cubemap_sample + 0x01));
        imposter_submit_dynamic_cubemap(
            3,
            *(short const *)((unsigned char const *)g_current_imposter_cubemap_sample + 0x0E),
            *(char const *)((unsigned char const *)g_current_imposter_cubemap_sample + 0x08),
            *(unsigned char const *)((unsigned char const *)g_current_imposter_cubemap_sample + 0x09));

        vector4d cubemap_constant;
        cubemap_constant.i = 1.0f - *(float const *)((unsigned char const *)g_current_imposter_cubemap_sample + 0x10);
        cubemap_constant.j = cubemap_constant.k = cubemap_constant.l = 0.0f;
        c_rasterizer_shaders::set_pixel_shader_constant(180, 1, &cubemap_constant);

        c_rasterizer_states::begin_high_quality_blend();
        if (render_mode == 2)
        {
            c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_overdraw_apply);
        }
    }
}

void c_imposter_renderer::render_object_imposters_end(void)
{
    c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    c_rasterizer_states::end_high_quality_blend();
}

void c_imposter_renderer::render(long player_window_index, long render_mode)
{
    if (rasterizer_force_default_lighting())
    {
        c_lighting_interface::setup_default_lighting();
    }

    bool render_objects = true;
    bool render_instances = true;
    bool render_bbsquads = true;

    if (render_debug_toggle_default_lightmaps_texaccum != 0)
    {
        render_objects = false;
        render_instances = false;
        render_bbsquads = false;
    }

    if (render_mode != 6)
    {
        render_instances = false;
        render_bbsquads = false;
    }

    c_rasterizer_states::set_cull_mode(_cull_mode_cw);

    if (render_instances)
    {
        c_imposter_renderer::render_instances();
    }

    if (render_objects)
    {
        c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
        entry_points.clear();
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "object imposters");
        c_imposter_renderer::render_object_imposters_begin(player_window_index, render_mode);
        if (render_debug_object_imposter)
        {
            c_object_renderer::render_imposters(entry_points, render_mode);
        }
        c_imposter_renderer::render_object_imposters_end();
        RASTERIZER_PIX_END_EVENT();
    }

    if (render_bbsquads)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "big battle");
        c_bbsquad_renderer::render(player_window_index);
        RASTERIZER_PIX_END_EVENT();
    }
}
