/* ---------- headers */

#include "omaha\sky_atm\atmosphere.h"

#include <xtl.h>
#include <d3d9.h>
#include <stdio.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effects.h"
#include "omaha\game\game.h"
#include "omaha\interface\interface.h"
#include "omaha\main\main_render.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\models.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_projection.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_dumplings.h"
#include "omaha\sky_atm\atmosphere_control.h"
#include "omaha\sky_atm\atmosphere_definition.h"
#include "omaha\sky_atm\atmosphere_globals.h"
#include "omaha\sky_atm\sky_atm_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structures.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_files.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\font_cache.h"

/* ---------- constants */

#ifndef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sky_atm\\atmosphere.cpp"
#endif

enum
{
    k_atmosphere_effect_slot_count = 128,
    k_maximum_cluster_blend_debug_entries = 16,
    k_atmosphere_fog_lut_surface = 86,
};

static e_entry_point const k_atmosphere_fog_entry_points[k_atmosphere_fog_type_count] =
{
    _entry_point_default,
    _entry_point_default,
    _entry_point_static_lighting_sh,
};

/* ---------- definitions */

struct s_rasterizer_game_states
{
    bool planar_fog_enabled;
    bool patchy_fog_enabled;
    bool atmosphere_fog_enabled;
    unsigned char state_padding[5];
    long weather_effect_indices[k_atmosphere_effect_slot_count];
};

struct s_cluster_blend_debug_entry
{
    long dumpling_index;
    long atmosphere_index;
    float weight;
};

struct s_cluster_blending_debug_data
{
    real_point3d eye_point;
    s_cluster_blend_debug_entry entries[k_maximum_cluster_blend_debug_entries];
    long entry_count;
    long cluster_index;
    long cluster_atmosphere_index;
    float cluster_weight;
    float default_weight;
    float atmosphere_weights[k_maximum_atmosphere_weights];
};

struct s_atmosphere_underwater_setting_entry
{
    long name;
    float attenuation;
    real_rgb_color color;
};

/* ---------- globals */

extern __declspec(thread) s_rasterizer_game_states * g_rasterizer_game_states;

bool c_atmosphere_fog_interface::m_use_local_pvs = true;
s_atmosphere_parameters const c_atmosphere_fog_interface::g_disabled_atmosphere(true);

bool g_render_atmosphere_cluster_blend_data = false;
bool g_render_fog_only = false;
s_cluster_blending_debug_data g_cluster_blending_debug_data;

static real_point2d g_cluster_blend_debug_text_origin = { 50.0f, 40.0f };
static long g_screen_fog_primitive_count = 64;
static e_z_buffer_mode g_screen_fog_z_buffer_mode = _z_buffer_mode_read;

/* ---------- public code */

s_atmosphere_parameters::s_atmosphere_parameters(bool disabled)
{
    memset(this, 0, sizeof(*this));
    total_weight = 1.0f;
    normalize();
    precalculate_runtime_constants(global_origin3d);
}

void get_sun_constants_from_sky(long sky_index, real_linear_rgb_color * out_color, vector3d * out_direction)
{
    out_color->blue = 1.0f;
    out_color->green = 1.0f;
    out_color->red = 1.0f;
    *out_direction = *global_down3d;

    scenario * current_scenario = global_scenario_get();
    if (sky_index >= 0 && sky_index < current_scenario->sky_references.count)
    {
        s_scenario_sky_reference * sky_ref = static_cast<s_scenario_sky_reference *>(
            tag_block_get_element_with_size(&current_scenario->sky_references, sky_index, sizeof(s_scenario_sky_reference)));
        if (sky_ref->sky.index != NONE)
        {
            object_definition * scenery_def = static_cast<object_definition *>(tag_get('scen', sky_ref->sky.index));
            if (scenery_def->object.model.index != NONE)
            {
                s_model_definition * model_def = static_cast<s_model_definition *>(tag_get('hlmt', scenery_def->object.model.index));
                if (model_def->render_model.index != NONE)
                {
                    render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', model_def->render_model.index));
                    if (render_model->sky_sun_data.count > 0)
                    {
                        set_real_linear_rgb_color(out_color, render_model->sun_color.red, render_model->sun_color.green, render_model->sun_color.blue);
                        *out_direction = render_model->sun_direction;
                    }
                }
            }
        }
    }
}

void get_vmf_constants_from_sky(long sky_index, vector4d * out_constants)
{
    scenario * current_scenario = global_scenario_get();
    if (sky_index >= 0 && sky_index < current_scenario->sky_references.count)
    {
        s_scenario_sky_reference * sky_ref = static_cast<s_scenario_sky_reference *>(
            tag_block_get_element_with_size(&current_scenario->sky_references, sky_index, sizeof(s_scenario_sky_reference)));
        if (sky_ref->sky.index != NONE)
        {
            object_definition * scenery_def = static_cast<object_definition *>(tag_get('scen', sky_ref->sky.index));
            if (scenery_def->object.model.index != NONE)
            {
                s_model_definition * model_def = static_cast<s_model_definition *>(tag_get('hlmt', scenery_def->object.model.index));
                if (model_def->render_model.index != NONE)
                {
                    render_model_definition * render_model = static_cast<render_model_definition *>(tag_get('mode', model_def->render_model.index));
                    memcpy(out_constants, render_model->vmf_constants, sizeof(render_model->vmf_constants));
                }
            }
        }
    }
}

void c_atmosphere_fog_interface::get_sun_parameters(s_cluster_reference cluster_reference, real_linear_rgb_color * out_color, vector3d * out_direction)
{
    scenario * current_scenario = global_scenario_get();
    if (cluster_reference.bsp_index != NONE)
    {
        scenario_structure_bsp_reference * bsp_ref = static_cast<scenario_structure_bsp_reference *>(
            tag_block_get_element_with_size(&current_scenario->structure_bsp_references, cluster_reference.bsp_index, sizeof(scenario_structure_bsp_reference)));
        get_sun_constants_from_sky(bsp_ref->default_sky_index, out_color, out_direction);
    }
}

void render_string(real_point2d position, char const * text, argb_color const * color)
{
    c_rasterizer_draw_string draw_string;
    c_font_cache_mt_safe font_cache;
    short_rectangle2d bounds;

    bounds.x0 = static_cast<short>(position.x);
    bounds.y0 = static_cast<short>(position.y);
    bounds.x1 = 32767;
    bounds.y1 = 32767;

    interface_set_bitmap_text_draw_mode(&draw_string, _font_terminal, static_cast<e_text_style>(-1), _text_justification_left, 0, 5, 0);
    draw_string.set_color(color);
    draw_string.set_bounds(&bounds);
    draw_string.draw(&font_cache, text);
}

void render_debug_cluster_blend_info(void)
{
    real_point2d position;
    scenario * current_scenario;
    if (g_render_atmosphere_cluster_blend_data)
    {
        current_scenario = global_scenario_get();
        position = g_cluster_blend_debug_text_origin;
        static argb_color const text_color = *global_real_argb_white;

        char line_buffer[1000];
        {
        sprintf(line_buffer, "eye point: %f %f %f",
            g_cluster_blending_debug_data.eye_point.x,
            g_cluster_blending_debug_data.eye_point.y,
            g_cluster_blending_debug_data.eye_point.z);
        render_string(position, line_buffer, &text_color);
        position.y += 20.0f;

        for (long entry_index = 0; entry_index < g_cluster_blending_debug_data.entry_count; entry_index++)
        {
            long atmosphere_index = g_cluster_blending_debug_data.entries[entry_index].atmosphere_index;
            sprintf(line_buffer, "atmosphere %3d (%32s)  weight: %1.3f  (dumpling %d)",
                atmosphere_index,
                (atmosphere_index == NONE)
                    ? "NONE"
                    : tag_get_name(static_cast<s_scenario_atmosphere_palette_entry *>(
                        tag_block_get_element_with_size(&current_scenario->atmosphere, atmosphere_index, sizeof(s_scenario_atmosphere_palette_entry)))->atmosphere_definition.index),
                g_cluster_blending_debug_data.entries[entry_index].weight,
                g_cluster_blending_debug_data.entries[entry_index].dumpling_index);
            render_string(position, line_buffer, &text_color);
            position.y += 20.0f;
        }

        if (g_cluster_blending_debug_data.cluster_weight > 0.0f)
        {
            long atmosphere_index = g_cluster_blending_debug_data.cluster_atmosphere_index;
            sprintf(line_buffer, "atmosphere %3d (%32s)  weight: %1.3f  (cluster %d)",
                atmosphere_index,
                (atmosphere_index == NONE)
                    ? "NONE"
                    : tag_get_name(static_cast<s_scenario_atmosphere_palette_entry *>(
                        tag_block_get_element_with_size(&current_scenario->atmosphere, atmosphere_index, sizeof(s_scenario_atmosphere_palette_entry)))->atmosphere_definition.index),
                g_cluster_blending_debug_data.cluster_weight,
                g_cluster_blending_debug_data.cluster_index);
            render_string(position, line_buffer, &text_color);
            position.y += 20.0f;
        }

        if (g_cluster_blending_debug_data.default_weight > 0.0f)
        {
            long atmosphere_index = 0;
            sprintf(line_buffer, "atmosphere %3d (%32s)  weight: %1.3f  (default)",
                atmosphere_index,
                (atmosphere_index == NONE)
                    ? "NONE"
                    : tag_get_name(static_cast<s_scenario_atmosphere_palette_entry *>(
                        tag_block_get_element_with_size(&current_scenario->atmosphere, atmosphere_index, sizeof(s_scenario_atmosphere_palette_entry)))->atmosphere_definition.index),
                g_cluster_blending_debug_data.default_weight);
            render_string(position, line_buffer, &text_color);
            position.y += 20.0f;
        }

        position.y += 20.0f;
        sprintf(line_buffer, "results:  atmosphere(weight)");
        render_string(position, line_buffer, &text_color);
        position.y += 20.0f;

        for (long atmosphere_index = 0; atmosphere_index < k_maximum_atmosphere_weights; atmosphere_index++)
        {
            if (g_cluster_blending_debug_data.atmosphere_weights[atmosphere_index] > 0.0f)
            {
                sprintf(line_buffer, "%d(%1.3f)", atmosphere_index, g_cluster_blending_debug_data.atmosphere_weights[atmosphere_index]);
                render_string(position, line_buffer, &text_color);
                position.x += 150.0f;
            }
        }
        }
    }
}

void c_atmosphere_fog_interface::enable_atmosphere(e_atmosphere_constants_type type, int enable)
{
    if (type == _atmosphere_constants_type_none)
    {
        if (!g_default_atmosphere->fog_enabled)
        {
            enable = 0;
        }
        c_rasterizer_shaders::set_vertex_shader_constant_bool(7, 1, &enable);
    }
    else
    {
        if (!("This funtion only be able to disable fog for transparents"))
        {
            if (!assert_handle("\"This funtion only be able to disable fog for transparents\"", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 323))
            {
                if (assert_is_debugger_present())
                {
                    __debugbreak();
                }
                else
                {
                    assert_halt();
                }
            }
        }
    }
}

float c_atmosphere_fog_interface::get_cluster_weight_for_effects(s_cluster_reference cluster_reference)
{
    return 1.0f;
}

void c_atmosphere_fog_interface::initialize_for_new_map(void)
{
    memset(g_rasterizer_game_states->weather_effect_indices, -1, sizeof(g_rasterizer_game_states->weather_effect_indices));
}

void c_atmosphere_fog_interface::initialize_for_new_structure_bsp(unsigned long bsp_mask)
{
    s_game_cluster_bit_vectors empty_pvs;
    game_clusters_fill(&empty_pvs, false);
    change_pvs(&empty_pvs, m_use_local_pvs ? game_get_cluster_pvs_local() : game_get_cluster_pvs(), m_use_local_pvs);
}

void c_atmosphere_fog_interface::change_pvs(s_game_cluster_bit_vectors const * old_pvs, s_game_cluster_bit_vectors const * new_pvs, bool local_pvs)
{
    if (m_use_local_pvs == local_pvs)
    {
        scenario * current_scenario = global_scenario_try_and_get();
        if (!current_scenario)
        {
            generate_event(_event_critical, "atmosphere:Couldn't handle call to c_atmosphere_fog_interface::change_pvs!");
            return;
        }

        long active_window_count = c_performance_throttles::get_active_player_window_count();
        if (active_window_count == 1 && current_scenario->atmosphere_globals.index != NONE)
        {
            long active_bsp_mask;
            {
                c_big_flags<16> active_atmosphere_indices;
                active_bsp_mask = static_cast<long>(global_structure_bsp_active_mask_get());

                for (long bsp_index = 0; bsp_index < current_scenario->structure_bsp_references.count; bsp_index++)
                {
                    if (active_bsp_mask & (1 << bsp_index))
                    {
                        structure_bsp const * bsp = global_structure_bsp_get(bsp_index);
                        for (short cluster_index = 0; cluster_index < bsp->clusters.count; cluster_index++)
                        {
                            bool cluster_visible = new_pvs->bit_vectors.element(bsp_index).test(cluster_index);
                            if (cluster_visible)
                            {
                                structure_cluster * cluster = static_cast<structure_cluster *>(
                                    tag_block_get_element_with_size(&bsp->clusters, cluster_index, sizeof(structure_cluster)));
                                long atmosphere_index = cluster->atmosphere_index;
                                if (atmosphere_index != NONE)
                                {
                                    active_atmosphere_indices.set(atmosphere_index, true);
                                    s_scenario_atmosphere_palette_entry * palette_entry = static_cast<s_scenario_atmosphere_palette_entry *>(
                                        tag_block_get_element_with_size(&current_scenario->atmosphere, atmosphere_index, sizeof(s_scenario_atmosphere_palette_entry)));
                                    if (palette_entry->atmosphere_definition.index != NONE)
                                    {
                                        s_atmosphere_definition const * atmosphere_def = s_atmosphere_definition::get(palette_entry->atmosphere_definition.index);
                                        c_tag_index weather_tag_index(atmosphere_def->patchy_fog_texture.index);
                                        if (weather_tag_index != NONE)
                                        {
                                            if (g_rasterizer_game_states->weather_effect_indices[atmosphere_index] == NONE)
                                            {
                                                g_rasterizer_game_states->weather_effect_indices[atmosphere_index] = effect_new_weather(weather_tag_index);
                                            }
                                            if (g_rasterizer_game_states->weather_effect_indices[atmosphere_index] != NONE)
                                            {
                                                s_cluster_reference cluster_ref;
                                                cluster_reference_set(&cluster_ref, bsp_index, cluster_index);
                                                effect_refresh_location(g_rasterizer_game_states->weather_effect_indices[atmosphere_index], &cluster_ref);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                for (long atmosphere_index = 0; atmosphere_index < k_maximum_atmosphere_weights; atmosphere_index++)
                {
                    if (!active_atmosphere_indices.test(atmosphere_index) && g_rasterizer_game_states->weather_effect_indices[atmosphere_index] != NONE)
                    {
                        effect_handle_deleted_atmosphere(g_rasterizer_game_states->weather_effect_indices[atmosphere_index]);
                        g_rasterizer_game_states->weather_effect_indices[atmosphere_index] = NONE;
                    }
                }
            }
        }
    }
}

void c_atmosphere_fog_interface::compute_scattering(
    s_atmosphere_parameters const * parameters,
    real_point3d const & camera_position,
    real_point3d const & target_position,
    float distance,
    real_linear_rgb_color * out_transmittance,
    real_linear_rgb_color * out_inscatter)
{
    out_transmittance->blue = 1.0f;
    out_transmittance->green = 1.0f;
    out_transmittance->red = 1.0f;
    out_inscatter->blue = 0.0f;
    out_inscatter->green = 0.0f;
    out_inscatter->red = 0.0f;
}

void c_atmosphere_fog_interface::render_screen_atm_fog(e_atmosphere_fog_type current_fog_type)
{
    if (!(current_fog_type != _atmosphere_fog_type_none))
    {
        if (!assert_handle("current_fog_type != _atmosphere_fog_type_none", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 480))
        {
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
            else
            {
                assert_halt();
            }
        }
    }

    e_gpr_allocation previous_gpr_allocation = c_rasterizer_shaders::get_gprs_allocation(NULL);
    c_rasterizer_shaders::set_gprs_allocation(_gpr_allocation_screen_fog);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer_states::set_color_write_enable(0, 15);
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);

    c_rasterizer_shaders::set_vertex_shader_constant(250, 1, &g_player_window_constants);
    c_rasterizer_shaders::set_pixel_shader_constant(213, 4, reinterpret_cast<vector4d const *>(&reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480)->m_pixel_to_world));
    c_rasterizer_shaders::set_pixel_shader_constant(16, 1, reinterpret_cast<vector4d const *>(reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480)->get_camera_position()));

    c_surface::set_all(_surface_disable, static_cast<e_surface>(k_atmosphere_fog_lut_surface), _surface_disable, _surface_disable, _surface_disable);
    if (c_rasterizer_shaders::set_explicit_shaders(128, static_cast<e_vertex_type>(7), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_albedo))
    {
        c_rasterizer::draw_primitive(_primitive_type_quad_list, 0, 1);
    }

    c_surface::resolve(static_cast<e_surface>(k_atmosphere_fog_lut_surface), 0);
    c_surface::set_surface_as_texture(3, static_cast<e_surface>(k_atmosphere_fog_lut_surface));
    c_rasterizer_samplers::set_sampler_address_mode(3, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(3, _sampler_filter_bilinear);

    c_rasterizer_states::begin_high_quality_blend();
    if (g_render_fog_only)
    {
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    }
    else
    {
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_overdraw_apply);
    }

    if (!(current_fog_type >= 0 && current_fog_type < k_atmosphere_fog_type_count))
    {
        if (!assert_handle("VALID_INDEX(current_fog_type, k_atmosphere_fog_type_count)", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 553))
        {
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
            else
            {
                assert_halt();
            }
        }
    }

    e_entry_point entry_point = k_atmosphere_fog_entry_points[current_fog_type];

    c_surface::set_surface_as_texture(1, _surface_depth_stencil);
    c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
    c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_bilinear);

    c_surface::set_all(_surface_depth_stencil, _surface_accum_LDR, _surface_disable, _surface_disable, _surface_disable);
    c_rasterizer_states::restore_last_viewport();
    c_rasterizer_states::restore_last_scissor_rect();
    c_rasterizer_states::set_z_buffer_mode(g_screen_fog_z_buffer_mode);
    c_rasterizer_states::set_color_write_enable(0, 7);

    c_rasterizer_shaders::set_vertex_shader_constant(16, 4, reinterpret_cast<vector4d const *>(&reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480)->m_camera_to_world));
    c_rasterizer_shaders::set_vertex_shader_constant(20, 4, reinterpret_cast<vector4d const *>(&reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480)->m_projective_to_world));
    c_rasterizer_shaders::set_vertex_shader_constant(24, 4, reinterpret_cast<vector4d const *>(&reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480)->m_camera_to_projective));
    c_rasterizer_shaders::set_vertex_shader_constant(28, 4, reinterpret_cast<vector4d const *>(&reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480)->m_world_to_projective));

    submit_default_atmosphere(_atmosphere_constants_type_vertex);
    if (c_rasterizer_shaders::set_explicit_shaders(128, static_cast<e_vertex_type>(7), static_cast<e_transfer_vector_vertex_types>(0), entry_point))
    {
        c_rasterizer::draw_primitive(_primitive_type_quad_list, 0, g_screen_fog_primitive_count);
    }

    c_rasterizer_states::end_high_quality_blend();
    c_rasterizer_states::set_color_write_enable(0, 15);
    c_rasterizer_shaders::set_gprs_allocation(previous_gpr_allocation);
}

e_atmosphere_fog_type c_atmosphere_fog_interface::submit_default_atmosphere(e_atmosphere_constants_type type)
{
    return set_constants_internal(g_default_atmosphere, type);
}

void c_atmosphere_fog_interface::sample_atmosphere(s_cluster_reference cluster_reference, real_point3d const * eye_point, s_atmosphere_parameters * out_parameters)
{
    out_parameters->reset();

    if (g_render_atmosphere_cluster_blend_data)
    {
        memset(&g_cluster_blending_debug_data, 0, sizeof(g_cluster_blending_debug_data));
        g_cluster_blending_debug_data.eye_point = *eye_point;
    }

    if (g_rasterizer_game_states->atmosphere_fog_enabled)
    {
        scenario * current_scenario = global_scenario_get();
        if (current_scenario->atmosphere_globals.index != NONE && current_scenario->atmosphere.count > 0)
        {
            scenario * scenario_for_count = global_scenario_get();
            if (scenario_for_count->atmosphere.count == 1)
            {
                out_parameters->accum(0, 1.0f);
            }
            else
            {
                for (long dumpling_index = 0; dumpling_index < current_scenario->atmosphere_dumplings.count; dumpling_index++)
                {
                    s_scenario_dumpling * dumpling = static_cast<s_scenario_dumpling *>(
                        tag_block_get_element_with_size(&current_scenario->atmosphere_dumplings, dumpling_index, sizeof(s_scenario_dumpling)));
                    {
                        float weight = 0.0f;
                        scenario_dumpling_test_point(*dumpling, *eye_point, &weight);
                        if (weight > 0.0f)
                        {
                            out_parameters->accum(dumpling->atmosphere_index, weight);
                            if (g_render_atmosphere_cluster_blend_data && g_cluster_blending_debug_data.entry_count < k_maximum_cluster_blend_debug_entries)
                            {
                                g_cluster_blending_debug_data.entries[g_cluster_blending_debug_data.entry_count].dumpling_index = dumpling_index;
                                g_cluster_blending_debug_data.entries[g_cluster_blending_debug_data.entry_count].atmosphere_index = dumpling->atmosphere_index;
                                g_cluster_blending_debug_data.entries[g_cluster_blending_debug_data.entry_count].weight = weight;
                                g_cluster_blending_debug_data.entry_count++;
                            }
                        }
                    }
                }

                if (out_parameters->total_weight < 1.0f)
                {
                    structure_bsp const * bsp = global_structure_bsp_get(cluster_reference.bsp_index);
                    if (cluster_reference.cluster_index >= 0 && cluster_reference.cluster_index < bsp->clusters.count)
                    {
                        structure_cluster * cluster = static_cast<structure_cluster *>(
                            tag_block_get_element_with_size(&bsp->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)));
                        float remaining_weight = (1.0f - out_parameters->total_weight) + k_real_epsilon;
                        out_parameters->accum(cluster->atmosphere_index, remaining_weight);
                        if (g_render_atmosphere_cluster_blend_data)
                        {
                            g_cluster_blending_debug_data.cluster_index = cluster_reference.cluster_index;
                            g_cluster_blending_debug_data.cluster_atmosphere_index = cluster->atmosphere_index;
                            g_cluster_blending_debug_data.cluster_weight = remaining_weight;
                        }
                    }
                }

                if (out_parameters->total_weight < 1.0f)
                {
                    float remaining_weight = (1.0f - out_parameters->total_weight) + k_real_epsilon;
                    out_parameters->accum(0, remaining_weight);
                    if (g_render_atmosphere_cluster_blend_data)
                    {
                        g_cluster_blending_debug_data.default_weight = remaining_weight;
                    }
                }
            }
        }
    }

    out_parameters->normalize();
    if (g_render_atmosphere_cluster_blend_data)
    {
        memcpy(g_cluster_blending_debug_data.atmosphere_weights, out_parameters->atmosphere_weights, sizeof(out_parameters->atmosphere_weights));
    }
    out_parameters->precalculate_runtime_constants(reinterpret_cast<s_rasterizer_projection const *>(reinterpret_cast<unsigned char const *>(c_player_view::get_current()) + 0x480)->get_camera_position());
}

s_atmosphere_parameters const * c_atmosphere_fog_interface::set_default_atmosphere(s_atmosphere_parameters const * parameters)
{
    s_atmosphere_parameters const * previous = g_default_atmosphere;
    const_cast<s_atmosphere_parameters const *&>(g_default_atmosphere) = parameters;
    return previous;
}

e_atmosphere_fog_type c_atmosphere_fog_interface::set_constants_internal(s_atmosphere_parameters const * parameters, e_atmosphere_constants_type type)
{
    if (!(parameters != NULL))
    {
        if (!assert_handle("parameters != NULL", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 724))
        {
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
            else
            {
                assert_halt();
            }
        }
    }

    vector4d const * constants = reinterpret_cast<vector4d const *>(&parameters->sky_fog_color);
    switch (type)
    {
    case _atmosphere_constants_type_none:
        if (parameters->fog_enabled)
        {
            c_rasterizer_shaders::set_vertex_shader_constant(232, 4, parameters->screen_fog_LUT_constants);
            c_rasterizer_shaders::set_vertex_shader_constant(236, 3, constants + 4);
            c_surface::set_surface_as_vertex_texture(2, static_cast<e_surface>(k_atmosphere_fog_lut_surface));
            c_rasterizer_samplers::set_sampler_address_mode(22, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(22, _sampler_filter_bilinear);
        }
        else
        {
            c_rasterizer_shaders::set_vertex_shader_constant(232, 4, parameters->screen_fog_LUT_constants);
            c_rasterizer_shaders::set_vertex_shader_constant(236, 4, constants + 4);
        }
        break;
    case _atmosphere_constants_type_1:
        break;
    case _atmosphere_constants_type_pixel:
        c_rasterizer_shaders::set_pixel_shader_constant(200, 7, constants);
        if (parameters->fog_enabled)
        {
            set_screen_fog_LUT_constants(parameters);
        }
        break;
    case _atmosphere_constants_type_vertex:
        c_rasterizer_shaders::set_vertex_shader_constant(232, 7, constants);
        break;
    default:
        if (!assert_handle("unhandled atmosphere constant type", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 778))
        {
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
            else
            {
                assert_halt();
            }
        }
        break;
    }

    return static_cast<e_atmosphere_fog_type>(parameters->fog_mode);
}

void c_atmosphere_fog_interface::set_screen_fog_LUT_constants_for_cheap_particles(s_atmosphere_parameters const * parameters)
{
    c_rasterizer_shaders::set_vertex_shader_constant(240, 4, parameters->screen_fog_LUT_constants);
}

void c_atmosphere_fog_interface::set_screen_fog_LUT_constants(s_atmosphere_parameters const * parameters)
{
    c_rasterizer_shaders::set_pixel_shader_constant(232, 4, parameters->screen_fog_LUT_constants);
}

void scenario_fix_fog(char * * arguments)
{
    c_sky_atm_parameters * old;
    s_atmosphere_globals * globals;
    scenario * scenario_data;
    long scenario_index;
    char const * name = arguments[0];
    long new_globals_index;
    if (!tag_exists('scnr', name))
    {
        generate_event(_event_warning, "cannot find scenario (%s)", name);
        return;
    }
    else
    {
        if (tag_file_read_only('scnr', name))
        {
            generate_event(_event_warning, "scenario (%s) needs to be checked out!", name);
            return;
        }
        else
        {
            scenario_index = tag_load('scnr', name, 5);
            scenario_data = static_cast<scenario *>(tag_get('scnr', scenario_index));
            resolve_tag_reference(&scenario_data->old_atmosphere_globals);
            resolve_tag_reference(&scenario_data->atmosphere_globals);

            if (scenario_data->atmosphere_globals.index != NONE)
            {
                generate_event(_event_warning, "scenario (%s) already has a new atmosphere fog.  Remove the new reference if you want to re-convert.", name);
                return;
            }
            else
            {
                if (scenario_data->old_atmosphere_globals.index == NONE)
                {
                    generate_event(_event_warning, "scenario (%s) does not have a valid old atmosphere fog to convert", name);
                    return;
                }
                else
                {
                    new_globals_index = tag_new('atgf', tag_get_name(scenario_data->old_atmosphere_globals.index));
                    if (new_globals_index == NONE)
                    {
                        generate_event(_event_warning, "cannot create new atmosphere tag (%s)", tag_get_name(scenario_data->old_atmosphere_globals.index));
                        return;
                    }
                    else
                    {
                        old = static_cast<c_sky_atm_parameters *>(tag_get('skya', scenario_data->old_atmosphere_globals.index));
                        globals = s_atmosphere_globals::get_modifiable(new_globals_index);

                        assert_tag_debug_untracked_jul_11_2011(845, old);
                        assert_tag_debug_untracked_jul_11_2011(846, globals);

                        tag_reference_copy(reinterpret_cast<s_tag_reference const *>(old->unknown_00), &globals->fog_bitmap);
                        globals->texture_repeat_rate = old->texture_repeat_rate;
                        globals->distance_between_sheets = old->distance_between_sheets;
                        globals->depth_fade_factor = old->depth_fade_factor;
                        globals->transparent_sort_distance = old->distance_falloff;
                        globals->transparent_sort_layer = *reinterpret_cast<unsigned char const *>(&old->unknown_28);

                        tag_block_resize(&globals->underwater_settings, old->underwater_settings.count);
                        for (long underwater_index = 0; underwater_index < globals->underwater_settings.count; underwater_index++)
                        {
                            s_atmosphere_underwater_setting_entry * dst_setting = static_cast<s_atmosphere_underwater_setting_entry *>(
                                tag_block_get_element_with_size(&globals->underwater_settings, underwater_index, sizeof(s_atmosphere_underwater_setting_entry)));
                            {
                                s_atmosphere_underwater_setting_entry * src_setting = static_cast<s_atmosphere_underwater_setting_entry *>(
                                    tag_block_get_element_with_size(&old->underwater_settings, underwater_index, sizeof(s_atmosphere_underwater_setting_entry)));
                                dst_setting->name = src_setting->name;
                                dst_setting->attenuation = src_setting->attenuation;
                                memcpy(&dst_setting->color, &src_setting->color, sizeof(dst_setting->color));
                            }
                        }

                        tag_save(new_globals_index);
                        tag_reference_set(&scenario_data->atmosphere_globals, 'atgf', tag_get_name(new_globals_index));
                        generate_event(_event_warning, "New atmosphere_globals tag created (%s)", tag_get_name(new_globals_index));

                        if (scenario_data->atmosphere.count > 0)
                        {
                            for (long palette_index = 0; palette_index < scenario_data->atmosphere.count; palette_index++)
                            {
                                s_scenario_atmosphere_palette_entry * palette_entry = static_cast<s_scenario_atmosphere_palette_entry *>(
                                    tag_block_get_element_with_size(&scenario_data->atmosphere, palette_index, sizeof(s_scenario_atmosphere_palette_entry)));
                                {
                                    long old_fog_index = palette_index;
                                    if (palette_entry->old_atmosphere_index != NONE)
                                    {
                                        old_fog_index = palette_entry->old_atmosphere_index;
                                    }
                                    if (old_fog_index >= 0 && old_fog_index < old->atmosphere_settings.count)
                                    {
                                        s_atmosphere_definition * new_fog;
                                        char new_tag_name[1024];
                                        {
                                            c_atmosphere_setting * old_fog = static_cast<c_atmosphere_setting *>(
                                                tag_block_get_element_with_size(&old->atmosphere_settings, palette_entry->old_atmosphere_index, sizeof(c_atmosphere_setting)));
                                            assert_tag_debug_untracked_jul_11_2011(892, old_fog);
                                            csnzprintf(new_tag_name, sizeof(new_tag_name), "%s_%s", tag_get_name(new_globals_index), string_id_get_string_const(old_fog->name));
                                            {
                                                long new_fog_tag_index = tag_new('fogg', new_tag_name);
                                                if (new_fog_tag_index == NONE)
                                                {
                                                    generate_event(_event_warning, "cannot create new atmosphere tag (%s)", new_tag_name);
                                                    goto bail;
                                                }
                                                {
                                                    new_fog = s_atmosphere_definition::get_modifiable(new_fog_tag_index);
                                                    assert_tag_debug_untracked_jul_11_2011(906, new_fog);

                                                    new_fog->fog_flags = old_fog->flags;
                                                    new_fog->distance_bias = old_fog->distance_bias;

                                                    assert_tag_debug_untracked_jul_11_2011(910, sizeof(s_solo_fog_parameters) == sizeof(s_old_solo_fog_parameters));
                                                    memcpy(&new_fog->sky_fog, &old_fog->sky_fog, sizeof(s_solo_fog_parameters));
                                                    memcpy(&new_fog->ground_fog, &old_fog->ground_fog, sizeof(s_solo_fog_parameters));

                                                    assert_tag_debug_untracked_jul_11_2011(916, sizeof(s_fog_light_parameters) == sizeof(s_old_fog_light_parameters));
                                                    memcpy(&new_fog->fog_light, &old_fog->fog_light, sizeof(s_fog_light_parameters));

                                                    assert_tag_debug_untracked_jul_11_2011(922, sizeof(s_patchy_fog_parameters) == sizeof(s_old_patchy_fog_parameters));
                                                    memcpy(&new_fog->patchy_fog, &old_fog->patchy_fog, sizeof(s_patchy_fog_parameters));

                                                    tag_reference_copy(reinterpret_cast<s_tag_reference const *>(old_fog->unknown_94), &new_fog->patchy_fog_texture);
                                                    tag_save(new_fog_tag_index);
                                                    tag_reference_set(&palette_entry->atmosphere_definition, 'fogg', tag_get_name(new_fog_tag_index));
                                                    generate_event(_event_warning, "New atmosphere_fog tag created (%s)", tag_get_name(new_fog_tag_index));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        tag_save(scenario_index);
                        generate_event(_event_warning, "Scenario tag modified and saved (%s)", tag_get_name(scenario_index));
                    }
                }
            }
        }
    }
bail:
    return;
}

s_atmosphere_parameters const * const c_atmosphere_fog_interface::g_default_atmosphere = NULL;
