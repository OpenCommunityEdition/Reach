/* ---------- headers */

#include "omaha\render\lighting_interface.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\cutscene\cinematic_lighting.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\cutscene\new_cinematic_sh_lighting.h"
#include "omaha\game\game_globals.h"
#include "omaha\geometry\geometry_sampling.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\math\real_math.inl"
#include "omaha\models\model_definitions.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\lights.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\render\chocalate_mountain_definitions.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_objects.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\render\lightmap_sample.h"
#include "omaha\render\render.h"
#include "omaha\render\render_frame_memory.h"
#include "omaha\render\render_objects_static_lighting.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_lighting_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\visibility\visibility_collection_items.h"

#include <math.h>
#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\lighting_interface.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool get_max_light_definition_and_instance(
    long unique_id,
    s_structure_lighting_generic_light_instance ** out_instance,
    s_structure_lighting_generic_light_definition ** out_definition);
void render_method_submit_set_gel_texture(long bitmap_tag_index, e_sampler_address_mode address_mode);
bool update_current_gel_texture(long uber_light_index);
void get_test_lightmap_sample(s_lightmap_sample * sample, int index);

/* ---------- globals */

bool render_debug_analytical_lightmap_light_enabled = true;
bool render_debug_vmf_lightmap_light_enabled = true;
bool render_debug_bounce_light_enabled = true;
bool g_render_cloud_texture = true;

long c_lighting_interface::m_last_analytical_light_index = NONE;
long c_lighting_interface::m_last_gel_texture_index = INVALID_UBER_LIGHT_ID;
cached_analytical_lights c_lighting_interface::m_cached_lights[k_maximum_cached_lights];
long c_lighting_interface::m_render_debug_lightprobes = 0;
long c_lighting_interface::m_cached_light_stack_top = 0;

/* ---------- public code */

void c_lighting_interface::setup_structure_bounce_lighting_for_pass(e_pass pass)
{
    if (pass == _pass_shadow_generate || render_lightmap_debug_mode > 0 || pass == _pass_static_lighting)
    {
        s_analytical_light bounce_light;
        bounce_light.clear();
        set_lightmap_bounce_light_constants(&bounce_light, 1.0f);
    }
}

void c_lighting_interface::setup_structure_lighting_for_pass(e_pass pass, long analytical_light_index, bool set_sky_vmf)
{
    if (analytical_light_index != m_last_analytical_light_index)
    {
        s_dual_vmf_basis vmf_basis;
        s_analytical_light analytical_light;

        if (set_sky_vmf)
        {
            get_0th_scenario_sky_light(
                NULL,
                &vmf_basis,
                (analytical_light_index == NOT_AN_UBER_LIGHT_ID) ? 0 : (analytical_light_index & 0xFF));
            set_lightmap_vmf_constants(&vmf_basis, 1.0f);
        }

        get_lightmap_analytical_light(&analytical_light, analytical_light_index);
        set_lightmap_analytical_light_constants(&analytical_light, true, 1.0f, NULL);
    }
}

bool get_max_light_definition_and_instance(
    long unique_id,
    s_structure_lighting_generic_light_instance ** out_instance,
    s_structure_lighting_generic_light_definition ** out_definition)
{
    long light_index;
    scenario * current_scenario = global_scenario_get();
    long encoded_id = unique_id;
    long bsp_index;
    decode_max_light_unique_id(&bsp_index, &light_index, encoded_id);

    if (bsp_index < current_scenario->structure_bsp_references.count)
    {
        s_structure_lighting_info * lighting_info = scenario_structure_lighting_info_get(current_scenario, bsp_index);
        if (lighting_info != NULL && light_index < lighting_info->generic_light_instances.count)
        {
            *out_instance = static_cast<s_structure_lighting_generic_light_instance *>(
                tag_block_get_element_with_size(
                    &lighting_info->generic_light_instances,
                    light_index,
                    sizeof(s_structure_lighting_generic_light_instance)));
            if (out_definition != NULL)
            {
                *out_definition = static_cast<s_structure_lighting_generic_light_definition *>(
                    tag_block_get_element_with_size(
                        &lighting_info->generic_light_definitions,
                        (*out_instance)->definition_index,
                        sizeof(s_structure_lighting_generic_light_definition)));
            }
            return true;
        }
    }

    return false;
}

bool c_lighting_interface::setup_object_lighting_for_pass(render_lighting const * lighting, float scale, e_pass pass)
{
    bool result = false;

    if (pass == _pass_static_lighting || render_lightmap_debug_mode > 0 || pass == _pass_shadow_generate)
    {
        render_lighting const * final_lighting = NULL;
        bool is_cinematics = s_cinematic_sh_lighting_interface::get_final_render_lighting(lighting, &final_lighting);

        if (final_lighting != NULL)
        {
            if (!rasterizer_force_default_lighting() && !is_cinematics)
            {
                s_lightmap_sample sample;
                sample = final_lighting->lightprobe_sample.lightmap_sample;

                s_analytical_light light;
                convert_light_for_object_lighting(
                    &light,
                    final_lighting->lightprobe_sample.lightmap_sample.m_analytical_light.unique_id,
                    &final_lighting->lightprobe_sample.lightmap_sample.m_directional_analytical_light);
                float const sh_scale =
                    final_lighting->lightprobe_sample.lightmap_sample.construct_analytical_light_from_dualvmf(&light);

#line 383
                assert_tag_debug_untracked_jul_11_2011(383, light.analytical_light_index!=NOT_AN_UBER_LIGHT_ID);

                set_lightmap_analytical_light_constants(
                    &light,
                    false,
                    1.0f,
                    &final_lighting->lightprobe_sample.lightmap_sample.m_analytical_light);

                sample.m_dual_vmf.lights[0].analytical_mask = 1.0f;
                sample.m_dual_vmf.lights[1].analytical_mask = sh_scale;
                float chocolate_mountain_scale = 1.0f;
                if (render_debug_use_cholocate_mountain)
                {
                    c_chocolate_mountain::apply_chocolate_mountain(
                        final_lighting->lightprobe_sample.object_type,
                        scale,
                        &sample,
                        &chocolate_mountain_scale);
                }

                set_lightmap_sample_constants(&sample, chocolate_mountain_scale, true);
            }
            else if (is_cinematics)
            {
                s_cinematic_light_globals * lighting_globals = get_cinematic_light_globals();
                s_cinematic_light_globals::s_sh_light_state * sh_light_state =
                    lighting_globals->get_sh_light_state(lighting->cinematic_sh_light_index);
                s_lightmap_sample const * sample_data = &final_lighting->lightprobe_sample.lightmap_sample;

                set_lightmap_vmf_constants(&sample_data->m_dual_vmf, sh_light_state->direct_specular_scale);
                set_lightmap_bounce_light_constants(&sample_data->m_secondary_analytical_light, 1.0f);

                s_analytical_light light = sample_data->m_analytical_light;
                light.unique_id = sample_data->m_analytical_light.unique_id;
                set_lightmap_analytical_light_constants(&light, false, sh_light_state->indirect_specular_scale, NULL);
            }
            result = true;
        }
    }

    return result;
}

void c_lighting_interface::set_lightmap_vmf_constants(s_dual_vmf_basis const * vmf, float scale)
{
    if (!render_debug_vmf_lightmap_light_enabled)
    {
        scale = 0.0f;
    }

    s_dual_vmf_basis scaled_vmf;
    memcpy(&scaled_vmf, vmf, sizeof(scaled_vmf));
    scale_real_rgb_color(&scaled_vmf.lights[0].color, scale, &scaled_vmf.lights[0].color);
    scale_real_rgb_color(reinterpret_cast<rgb_color const *>(reinterpret_cast<unsigned char const *>(&scaled_vmf) + 48), scale, reinterpret_cast<rgb_color *>(reinterpret_cast<unsigned char *>(&scaled_vmf) + 48));

    int use_imposter_light = 0;
    c_rasterizer_shaders::set_pixel_shader_constant_bool(122, 1, &use_imposter_light);
    c_rasterizer_shaders::set_pixel_shader_constant(1, 4, reinterpret_cast<vector4d const *>(&scaled_vmf));
    c_rasterizer_shaders::set_vertex_shader_constant(240, 4, reinterpret_cast<vector4d const *>(&scaled_vmf));
}

void render_method_submit_set_gel_texture(long bitmap_tag_index, e_sampler_address_mode address_mode)
{
    bool set_default_texture = true;

    if (g_render_cloud_texture && bitmap_tag_index != NONE)
    {
        bool success = render_method_submit_set_texture(9, bitmap_tag_index, 0);
        if (success)
        {
            set_default_texture = false;
        }
        else
        {
            generate_event(_event_warning, "cloud texture failed to be set ");
        }
    }

    if (set_default_texture)
    {
        s_game_globals * globals = scenario_get_game_globals();
        c_rasterizer_globals * rasterizer_globals = (globals->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, globals->rasterizer_globals.index))
            : NULL;
        c_rasterizer_samplers::set_sampler_texture(
            9,
            rasterizer_globals->get_default_texture_rasterizer_texture_ref(0));
    }

    c_rasterizer_samplers::set_sampler_address_mode(9, address_mode);
    c_rasterizer_samplers::set_sampler_filter_mode(9, _sampler_filter_bilinear);
}

bool update_current_gel_texture(long uber_light_index)
{
    long gel_texture_index = NONE;
    e_sampler_address_mode address_mode = _sampler_address_wrap;

#line 479
    assert_tag_debug_untracked_jul_11_2011(479, NOT_AN_UBER_LIGHT_ID!=uber_light_index);

    if ((uber_light_index & SKY_UBER_LIGHT_ID) == SKY_UBER_LIGHT_ID)
    {
        scenario * current_scenario = global_scenario_get();
#line 484
        assert_tag_debug_untracked_jul_11_2011(484, current_scenario);

        if (current_scenario->sky_references.count > 0)
        {
            s_scenario_sky_reference * sky_reference = static_cast<s_scenario_sky_reference *>(
                tag_block_get_element_with_size(
                    &current_scenario->sky_references,
                    (uber_light_index & 0xFF) % current_scenario->sky_references.count,
                    sizeof(s_scenario_sky_reference)));
            gel_texture_index = sky_reference->cloud_texture.index;
        }
    }
    else if (uber_light_index == FAKED_OBJECT_UBER_LIGHT_ID)
    {
        gel_texture_index = NONE;
    }
    else
    {
        s_structure_lighting_generic_light_definition * light_definition;
        s_structure_lighting_generic_light_instance * light_instance;
        if (get_max_light_definition_and_instance(uber_light_index, &light_instance, &light_definition))
        {
            gel_texture_index = light_instance->gel_bitmap.index;
            if (light_definition->type == 1u)
            {
                address_mode = _sampler_address_clamp;
            }
        }
        else
        {
            static long warning_count = 0;
            if (warning_count++ < 100)
            {
                generate_event(_event_warning, "render: failed to get uber light %x", uber_light_index);
            }
        }
    }

    if (c_lighting_interface::m_last_gel_texture_index != gel_texture_index)
    {
        render_method_submit_set_gel_texture(gel_texture_index, address_mode);
        c_lighting_interface::m_last_gel_texture_index = gel_texture_index;
    }

    return gel_texture_index != NONE;
}

bool c_lighting_interface::convert_light_for_object_lighting(
    s_analytical_light * out_light,
    long uber_light_index,
    s_analytical_light const * directional_light)
{
    light_datum * light = NULL;
    if (uber_light_index != NOT_AN_UBER_LIGHT_ID)
    {
        light = animated_uber_light(uber_light_index);
    }

    out_light->unique_id = FAKED_OBJECT_UBER_LIGHT_ID;
    if (light != NULL)
    {
        out_light->color.red = light->animated_color.red;
        out_light->color.green = light->animated_color.green;
        out_light->color.blue = light->animated_color.blue;
    }
    else
    {
        out_light->color = directional_light->color;
    }

    out_light->direction = directional_light->direction;
    out_light->is_directional_light = true;

#line 550
    assert_tag_debug_untracked_jul_11_2011(550, directional_light->is_directional_light);
    return true;
}

void c_lighting_interface::set_lightmap_analytical_light_constants(
    s_analytical_light const * light,
    bool use_cache,
    float scale,
    s_analytical_light const * fallback_light)
{
    if (!render_debug_analytical_lightmap_light_enabled)
    {
        scale = 0.0f;
    }

    if (light->unique_id == FAKED_OBJECT_UBER_LIGHT_ID)
    {
        use_cache = false;
    }

    if (!use_cache || m_last_analytical_light_index != light->unique_id)
    {
        if (light->unique_id != NOT_AN_UBER_LIGHT_ID)
        {
            analytical_light_constants * constants = NULL;
            if (use_cache && light->unique_id != FAKED_OBJECT_UBER_LIGHT_ID)
            {
                constants = find_cached_lights(light->unique_id);
            }

            analytical_light_constants local_constants;
            if (constants != NULL)
            {
                update_current_gel_texture(constants->uber_light_index);
            }
            else
            {
                local_constants.direction_and_cone.i = light->direction.i;
                local_constants.direction_and_cone.j = light->direction.j;
                local_constants.direction_and_cone.k = light->direction.k;

                s_rain_parameters const & rain = c_player_view::g_current_view_rain_parameters;
                scale *= rain.light_scale;

                if (light->unique_id != FAKED_OBJECT_UBER_LIGHT_ID)
                {
                    light_datum * animated_light = animated_uber_light(light->unique_id);
                    if (animated_light == NULL)
                    {
                        local_constants.color_and_falloff.i = light->color.red * scale;
                        local_constants.color_and_falloff.j = light->color.green * scale;
                        local_constants.color_and_falloff.k = light->color.blue * scale;
                    }
                    else
                    {
                        local_constants.color_and_falloff.i = animated_light->animated_color.red * scale;
                        local_constants.color_and_falloff.j = animated_light->animated_color.green * scale;
                        local_constants.color_and_falloff.k = animated_light->animated_color.blue * scale;
                    }
                }
                else
                {
                    local_constants.color_and_falloff.i = light->color.red * scale;
                    local_constants.color_and_falloff.j = light->color.green * scale;
                    local_constants.color_and_falloff.k = light->color.blue * scale;
                }

                local_constants.is_directional_light = light->is_directional_light;
                local_constants.uber_light_index = light->unique_id;
                local_constants.has_gel_texture = update_current_gel_texture(local_constants.uber_light_index);

                if (local_constants.has_gel_texture)
                {
                    s_structure_lighting_generic_light_definition * light_definition;
                    s_structure_lighting_generic_light_instance * light_instance;

                    if ((light->unique_id & SKY_UBER_LIGHT_ID) == SKY_UBER_LIGHT_ID)
                    {
                        float cloud_rot;
                        float scale = 1.0f;
                        float speed;
                        scenario * current_scenario = global_scenario_get();

                        if (current_scenario->sky_references.count > 0)
                        {
                            long sky_index = 0;
                            s_scenario_sky_reference * sky_reference = static_cast<s_scenario_sky_reference *>(
                                tag_block_get_element_with_size(
                                    &current_scenario->sky_references,
                                    sky_index,
                                    sizeof(s_scenario_sky_reference)));
                            scale = sky_reference->cloud_texture_scale;
                            speed = sky_reference->cloud_texture_speed;
                            cloud_rot = sky_reference->cloud_texture_direction;
                        }
                        else
                        {
                            scale = 1.0f;
                            speed = 0.0f;
                            cloud_rot = 0.0f;
                        }

                        float inv_cloud_scale = 1.0f / real_max(1.0f, scale);
                        float elapsed = g_render_time.total_time_seconds;
                        float scroll = elapsed * speed;

                        if (fallback_light == NULL)
                        {
                            fallback_light = light;
                        }

                        float z_scale = (fabs(fallback_light->direction.k) > k_real_epsilon)
                            ? (1.0f / fallback_light->direction.k)
                            : (static_cast<float>((fallback_light->direction.k != 0.0f) ? ((fallback_light->direction.k < 0.0f) ? -1 : 1) : 0) * (1.0f / k_real_epsilon));

                        local_constants.gel_projection[0].i = inv_cloud_scale;
                        local_constants.gel_projection[0].j = 0.0f;
                        local_constants.gel_projection[0].k = (-inv_cloud_scale) * fallback_light->direction.i * z_scale;
                        local_constants.gel_projection[0].l = (scroll * cos(cloud_rot * k_degrees_to_radians)) * inv_cloud_scale;

                        local_constants.gel_projection[1].i = 0.0f;
                        local_constants.gel_projection[1].j = inv_cloud_scale;
                        local_constants.gel_projection[1].k = (-inv_cloud_scale) * fallback_light->direction.j * z_scale;
                        local_constants.gel_projection[1].l = (scroll * sin(cloud_rot * k_degrees_to_radians)) * inv_cloud_scale;

                        local_constants.gel_projection[2].i =
                            local_constants.gel_projection[2].j =
                            local_constants.gel_projection[2].k = 0.0f;
                        local_constants.gel_projection[2].l = 1.0f;
                    }
                    else if (local_constants.uber_light_index == FAKED_OBJECT_UBER_LIGHT_ID)
                    {
                    }
                    else
                    {
                        if (get_max_light_definition_and_instance(
                                local_constants.uber_light_index,
                                &light_instance,
                                &light_definition))
                            {
                                vector3d axes[3];
                                scale_vector3d(&light_instance->forward, -1.0f, &axes[0]);
                                axes[2] = light_instance->up;
                                cross_product3d(&axes[0], &axes[2], &axes[1]);
                                normalize3d(&axes[1]);

                                float scale_x;
                                float scale_y;
                                if (light_definition->type == 1u)
                                {
                                    float sqrt_distance = sqrtf(light_definition->near_clip_distance);
                                    scale_x = ((1.0f / tan((light_definition->field_of_view * k_degrees_to_radians) / 2.0f)) / 2.0f) / sqrt_distance;
                                    scale_y = scale_x * light_definition->near_clip_distance;
                                }
                                else
                                {
                                    scale_y = 1.0f;
                                    scale_x = scale_y;
                                }

                                scale_vector3d(&axes[0], scale_x, &axes[0]);
                                scale_vector3d(&axes[1], scale_y, &axes[1]);

                                float offsets[3];
                                offsets[0] = -dot_product3d(&light_instance->position, &axes[0]);
                                offsets[1] = -dot_product3d(&light_instance->position, &axes[1]);
                                offsets[2] = -dot_product3d(&light_instance->position, &axes[2]);

                                for (long axis_index = 0; axis_index < 3; axis_index++)
                                {
                                    set_real_vector4d(
                                        &local_constants.gel_projection[axis_index],
                                        axes[axis_index].i,
                                        axes[axis_index].j,
                                        axes[axis_index].k,
                                        offsets[axis_index]);
                                }

                                if (light_definition->type == 1u)
                                {
                                    offset_vector4d(&local_constants.gel_projection[0], &local_constants.gel_projection[2], 0.5f, &local_constants.gel_projection[0]);
                                    offset_vector4d(&local_constants.gel_projection[1], &local_constants.gel_projection[2], 0.5f, &local_constants.gel_projection[1]);
                                }
                            }
                        else
                        {
                            static long warning_count = 0;
                            if (warning_count++ < 100)
                            {
                                generate_event(_event_warning, "render: failed to get uber light %x", local_constants.uber_light_index);
                            }
                        }
                    }
                }

                constants = &local_constants;
                if (use_cache && light->unique_id != FAKED_OBJECT_UBER_LIGHT_ID)
                {
                    cache_light(light->unique_id, &local_constants);
                }
            }

            c_rasterizer_shaders::set_pixel_shader_constant(12, 2, &constants->direction_and_cone);
            c_rasterizer_shaders::set_vertex_shader_constant(244, 2, &constants->direction_and_cone);
            c_rasterizer_shaders::set_pixel_shader_constant_bool(1, 1, &constants->is_directional_light);
            if (constants->has_gel_texture)
            {
                c_rasterizer_shaders::set_pixel_shader_constant(69, 3, constants->gel_projection);
            }
        }
        else
        {
            vector4d empty_light;
            empty_light.i = 0.0f;
            empty_light.j = 0.0f;
            empty_light.k = 0.0f;
            empty_light.l = 9876.0f;
            c_rasterizer_shaders::set_pixel_shader_constant(13, 1, &empty_light);
            c_rasterizer_shaders::set_vertex_shader_constant(245, 1, &empty_light);
        }
    }

    if (use_cache)
    {
        m_last_analytical_light_index = light->unique_id;
    }
    else
    {
        clear_cached_states();
    }
}

void c_lighting_interface::set_lightmap_bounce_light_constants(s_analytical_light const * light, float scale)
{
    if (!render_debug_bounce_light_enabled)
    {
        scale = 0.0f;
    }

    vector4d constant;
    constant.i = light->direction.i;
    constant.j = light->direction.j;
    constant.k = light->direction.k;
    constant.l = 1.0f / real_max(constant.k, k_valid_real_epsilon);
    c_rasterizer_shaders::set_pixel_shader_constant(58, 1, &constant);

    s_rain_parameters const & rain = c_player_view::g_current_view_rain_parameters;
    scale *= rain.light_scale;
    constant.i = light->color.red * scale;
    constant.j = light->color.green * scale;
    constant.k = light->color.blue * scale;
    constant.l = 1.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(59, 1, &constant);
}

void get_test_lightmap_sample(s_lightmap_sample * sample, int index)
{
    sample->m_analytical_light.is_directional_light = true;
    sample->m_analytical_light.unique_id = NOT_AN_UBER_LIGHT_ID;

    switch (index)
    {
    case 1:
        set_real_vector3d(&sample->m_dual_vmf.lights[0].direction, -1.0f, 0.0f, 0.0f);
        set_real_vector3d(&sample->m_dual_vmf.lights[1].direction, 1.0f, 0.0f, 0.0f);
        sample->m_dual_vmf.lights[0].normalized_bandwidth = 1.0f;
        sample->m_dual_vmf.lights[1].normalized_bandwidth = 1.0f;
        sample->m_dual_vmf.lights[1].analytical_mask = 0.0f;
        sample->m_dual_vmf.lights[0].analytical_mask = 0.0f;
        set_real_rgb_color(&sample->m_dual_vmf.lights[0].color, 0.0f, 0.0f, 1.0f);
        set_real_rgb_color(&sample->m_dual_vmf.lights[1].color, 1.0f, 1.0f, 0.0f);
        set_real_vector3d(&sample->m_analytical_light.direction, 1.0f, 0.0f, 0.0f);
        set_real_rgb_color(&sample->m_analytical_light.color, 1.0f, 0.0f, 1.0f);
        break;
    case 2:
        set_real_vector3d(&sample->m_dual_vmf.lights[0].direction, 1.0f, 0.0f, 0.0f);
        set_real_vector3d(&sample->m_dual_vmf.lights[1].direction, sqrtf(3.0f), sqrtf(3.0f), sqrtf(3.0f));
        sample->m_dual_vmf.lights[0].normalized_bandwidth = 1.0f;
        sample->m_dual_vmf.lights[1].normalized_bandwidth = 1.0f;
        sample->m_dual_vmf.lights[1].analytical_mask = 0.0f;
        sample->m_dual_vmf.lights[0].analytical_mask = 0.0f;
        set_real_rgb_color(&sample->m_dual_vmf.lights[0].color, 0.0f, 0.0f, 0.0f);
        set_real_rgb_color(&sample->m_dual_vmf.lights[1].color, 0.0f, 0.0f, 0.0f);
        set_real_vector3d(&sample->m_analytical_light.direction, 1.0f, 0.0f, 0.0f);
        set_real_rgb_color(&sample->m_analytical_light.color, 0.0f, 0.0f, 0.0f);
        break;
    default:
        set_real_vector3d(&sample->m_dual_vmf.lights[0].direction, -sqrtf(2.0f), 0.0f, sqrtf(2.0f));
        set_real_vector3d(&sample->m_dual_vmf.lights[1].direction, sqrtf(2.0f), 0.0f, sqrtf(2.0f));
        sample->m_dual_vmf.lights[0].normalized_bandwidth = 1.0f;
        sample->m_dual_vmf.lights[1].normalized_bandwidth = 1.0f;
        sample->m_dual_vmf.lights[1].analytical_mask = 1.0f;
        sample->m_dual_vmf.lights[0].analytical_mask = 1.0f;
        set_real_rgb_color(&sample->m_dual_vmf.lights[0].color, 0.0f, 0.0f, 1.0f);
        set_real_rgb_color(&sample->m_dual_vmf.lights[1].color, 1.0f, 0.0f, 0.0f);
        set_real_vector3d(&sample->m_analytical_light.direction, 0.0f, 0.0f, 1.0f);
        set_real_rgb_color(&sample->m_analytical_light.color, 1.0f, 1.0f, 1.0f);
        break;
    }
}

void c_lighting_interface::set_lightmap_sample_constants(s_lightmap_sample const * sample, float scale, bool skip_analytical_light)
{
    if (m_render_debug_lightprobes == 0)
    {
        set_lightmap_vmf_constants(&sample->m_dual_vmf, scale);
        set_lightmap_bounce_light_constants(&sample->m_secondary_analytical_light, scale);
        if (!skip_analytical_light)
        {
            s_analytical_light analytical_light = sample->m_analytical_light;
            analytical_light.unique_id = sample->m_analytical_light.unique_id;
            set_lightmap_analytical_light_constants(&analytical_light, false, scale, NULL);
        }
    }
    else
    {
        s_lightmap_sample test_sample;
        get_test_lightmap_sample(&test_sample, m_render_debug_lightprobes);
        set_lightmap_bounce_light_constants(&test_sample.m_secondary_analytical_light, 0.0f);
        set_lightmap_vmf_constants(&test_sample.m_dual_vmf, 1.0f);
        set_lightmap_analytical_light_constants(&test_sample.m_analytical_light, false, 1.0f, NULL);
    }
}

void c_lighting_interface::setup_default_lighting(void)
{
    s_analytical_light analytical_light;
    s_dual_vmf_basis vmf_basis;

    get_0th_scenario_sky_light(&analytical_light, &vmf_basis, static_cast<s_location *>(NULL));
    set_lightmap_vmf_constants(&vmf_basis, 1.0f);
    set_lightmap_analytical_light_constants(&analytical_light, false, 1.0f, NULL);
    set_lightmap_bounce_light_constants(&analytical_light, 0.0f);
}

long c_lighting_interface::sky_index_at_point(s_location * location)
{
    long cluster_index = location->cluster_reference.cluster_index;
    long bsp_index = location->cluster_reference.bsp_index;
    long sky_index = 0;

    if (cluster_index != NONE && bsp_index != NONE)
    {
        long zone_set_index = scenario_zone_set_index_get();
        scenario * current_scenario = global_scenario_get();
        sky_index = scenario_zone_set_structure_bsp_cluster_visible_sky_index_get(
            current_scenario,
            zone_set_index,
            bsp_index,
            cluster_index);
    }

    if (NONE == sky_index)
    {
        sky_index = static_cast<scenario_structure_bsp_reference *>(
            tag_block_get_element_with_size(
                &global_scenario_get()->structure_bsp_references,
                bsp_index,
                sizeof(scenario_structure_bsp_reference)))->default_sky_index;
    }

    return sky_index;
}

void c_lighting_interface::get_lightmap_analytical_light(s_analytical_light * out_light, long uber_light_index)
{
    bool found = false;
    out_light->unique_id = uber_light_index;

    if ((uber_light_index & SKY_UBER_LIGHT_ID) == SKY_UBER_LIGHT_ID || uber_light_index == NOT_AN_UBER_LIGHT_ID)
    {
        get_0th_scenario_sky_light(out_light, NULL, uber_light_index & 0xFF);
        out_light->is_directional_light = true;
    }
    else
    {
        long encoded_light_index = uber_light_index;
        s_structure_lighting_generic_light_definition * light_definition;
        s_structure_lighting_generic_light_instance * light_instance;
        if (get_max_light_definition_and_instance(encoded_light_index, &light_instance, &light_definition))
        {
            color_degamma(&light_definition->color, reinterpret_cast<real_linear_rgb_color *>(&out_light->color));
            real_rgb_color_scale(&out_light->color, light_definition->intensity, &out_light->color);

            switch (light_definition->type)
            {
            case _structure_lighting_generic_light_type_directional:
                out_light->direction = light_instance->up;
                out_light->is_directional_light = true;
                break;
            case _structure_lighting_generic_light_type_spot:
                out_light->direction = light_instance->position;
                out_light->is_directional_light = false;
                break;
            default:
                out_light->direction = light_instance->position;
                out_light->is_directional_light = false;
                break;
            }
            found = true;
        }
        else
        {
            static long warning_count = 0;
            if (warning_count++ < 100)
            {
                generate_event(_event_warning, "render: cannot find max uberlight %d", uber_light_index);
            }
            get_0th_scenario_sky_light(out_light, NULL, uber_light_index & 0xFF);
            out_light->is_directional_light = true;
        }
    }
}

void c_lighting_interface::get_0th_scenario_sky_light(s_analytical_light * out_light, s_dual_vmf_basis * out_vmf, long sky_index)
{
    if (m_render_debug_lightprobes == 0)
    {
        bool use_default = true;
        if (sky_index >= 0)
        {
            scenario * current_scenario = global_scenario_get();
            if (current_scenario->sky_references.count > 0)
            {
                s_scenario_sky_reference * sky_reference = static_cast<s_scenario_sky_reference *>(
                    tag_block_get_element_with_size(
                        &current_scenario->sky_references,
                        sky_index % current_scenario->sky_references.count,
                        sizeof(s_scenario_sky_reference)));
                if (sky_reference->sky.index != NONE)
                {
                    object_definition * sky_object = static_cast<object_definition *>(
                        tag_get('scen', sky_reference->sky.index));
                    if (sky_object->object.model.index != NONE)
                    {
                        s_model_definition * model = static_cast<s_model_definition *>(
                            tag_get(MODEL_DEFINITION_TAG, sky_object->object.model.index));
                        if (model->render_model.index != NONE)
                        {
                            render_model_definition * render_model = static_cast<render_model_definition *>(
                                tag_get(RENDER_MODEL_DEFINITION_TAG, model->render_model.index));
                            use_default = false;

                            if (out_light != NULL)
                            {
                                set_real_vector3d(
                                    &out_light->direction,
                                    render_model->sun_direction.i,
                                    render_model->sun_direction.j,
                                    render_model->sun_direction.k);
                                set_real_rgb_color(
                                    &out_light->color,
                                    render_model->sun_color_rgb.red,
                                    render_model->sun_color_rgb.green,
                                    render_model->sun_color_rgb.blue);
                                out_light->is_directional_light = true;
                            }

                            if (out_vmf != NULL)
                            {
                                memcpy(out_vmf, &render_model->vmf_constants, sizeof(s_dual_vmf_basis));
                            }
                        }
                    }
                }
            }
            if (use_default)
            {
                static long error_count = 0;
                if (error_count++ < 100)
                {
                    generate_event(_event_error, "render: skies are missing");
                }
            }
        }

        if (use_default)
        {
            if (out_vmf != NULL)
            {
                memcpy(out_vmf, &c_geometry_sampler::m_default_lightprobe_sample.m_dual_vmf, sizeof(s_dual_vmf_basis));
            }
            if (out_light != NULL)
            {
                memcpy(out_light, &c_geometry_sampler::m_default_lightprobe_sample.m_analytical_light, sizeof(s_analytical_light));
            }
        }
    }
    else
    {
        s_lightmap_sample test_sample;
        get_test_lightmap_sample(&test_sample, m_render_debug_lightprobes);
        if (out_light != NULL)
        {
            memcpy(out_light, &test_sample.m_analytical_light, sizeof(s_analytical_light));
        }
        if (out_vmf != NULL)
        {
            memcpy(out_vmf, &test_sample.m_dual_vmf, sizeof(s_dual_vmf_basis));
        }
    }
}

void c_lighting_interface::get_0th_scenario_sky_light(s_analytical_light * out_light, s_dual_vmf_basis * out_vmf, s_location * location)
{
    long sky_index = 0;
    if (location != NULL)
    {
        sky_index = sky_index_at_point(location);
    }

    if (out_light != NULL)
    {
        out_light->unique_id = SKY_UBER_LIGHT_ID | (sky_index & 0xFF);
    }

    get_0th_scenario_sky_light(out_light, out_vmf, sky_index);
}

bool c_lighting_interface::get_default_sky_lightprobe(s_lightmap_sample * out_sample)
{
    bool success = false;
    long sky_count = c_visible_items::get_global_items().skies.get_count();
    if (sky_count > 0)
    {
        long sky_object_index = c_visible_items::get_global_items().skies[0];
        if (sky_object_index != NONE)
        {
            s_object_data * object = static_cast<s_object_data *>(
                object_try_and_get_and_verify_type(sky_object_index, NONE));
            if (object != NULL && object->definition_index != NONE)
            {
                object_definition * definition = static_cast<object_definition *>(
                    tag_get(OBJECT_DEFINITION_TAG, object->definition_index));
                if (definition->object.model.index != NONE)
                {
                    s_model_definition * model = static_cast<s_model_definition *>(
                        tag_get(MODEL_DEFINITION_TAG, definition->object.model.index));
                    if (model->render_model.index != NONE)
                    {
                        render_model_definition * render_model = static_cast<render_model_definition *>(
                            tag_get(RENDER_MODEL_DEFINITION_TAG, model->render_model.index));
                        memcpy(&out_sample->m_dual_vmf, &render_model->vmf_constants, sizeof(s_dual_vmf_basis));
                        out_sample->m_analytical_light.direction = render_model->sun_direction;
                        out_sample->m_analytical_light.color = render_model->sun_color_rgb;
                        out_sample->m_analytical_light.is_directional_light = true;
                        success = true;
                    }
                }
            }
        }
    }

    return success;
}

void c_lighting_interface::process_prt(long prt_memory_designator, long render_model_index)
{
    if (render_model_index != NONE)
    {
        render_model_definition * render_model = static_cast<render_model_definition *>(
            tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));
        if (render_model->render_geometry.user_data.count > 0)
        {
            for (long user_data_index = 0; user_data_index < render_model->render_geometry.user_data.count; user_data_index++)
            {
                s_render_geometry_user_data * user_data = static_cast<s_render_geometry_user_data *>(
                    tag_block_get_element_with_size(
                        &render_model->render_geometry.user_data,
                        user_data_index,
                        sizeof(s_render_geometry_user_data)));
                if (user_data->user_data_type == _user_data_prt_info)
                {
                    s_render_geometry_user_data_prt_info * prt_info =
                        static_cast<s_render_geometry_user_data_prt_info *>(user_data->data.address);
                    if (!TEST_BIT(prt_info->m_flags, s_render_geometry_user_data_prt_info::_compressed_bit))
                    {
                        unsigned char * prt_store = static_cast<unsigned char *>(
                            c_render_frame_memory::get(prt_memory_designator));
                        memcpy(prt_store, prt_info, prt_info->size_in_bytes());
                    }
                    break;
                }
            }
        }
    }
}

bool c_lighting_interface::set_simple_directional_light(vector3d const * direction, rgb_color const * color)
{
    s_analytical_light bounce_light;
    vector4d zero_constant;
    zero_constant.i = 0.0f;
    zero_constant.j = 0.0f;
    zero_constant.k = 0.0f;
    zero_constant.l = 1.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &zero_constant);
    c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &zero_constant);
    c_rasterizer_shaders::set_pixel_shader_constant(3, 1, &zero_constant);
    c_rasterizer_shaders::set_pixel_shader_constant(4, 1, &zero_constant);

    s_analytical_light analytical_light;
    analytical_light.direction = *direction;
    analytical_light.color = *color;
    analytical_light.is_directional_light = true;
    analytical_light.unique_id = FAKED_OBJECT_UBER_LIGHT_ID;
    set_lightmap_analytical_light_constants(&analytical_light, false, 1.0f, NULL);

    bounce_light.clear();
    set_lightmap_bounce_light_constants(&bounce_light, 1.0f);
    return true;
}

bool c_lighting_interface::set_imposter_capturing_light(
    vector3d const * vmf_direction,
    vector3d const * analytical_direction,
    float intensity,
    float vmf_intensity,
    vector4d const * vmf_color)
{
    s_analytical_light bounce_light;
    vector4d blank;
    vector4d diffuse_color;
    vector4d main_dir;
    s_analytical_light analytical_light;
    int is_imposter;

    blank.i = 0.0f;
    blank.j = 0.0f;
    blank.k = 0.0f;
    blank.l = 1.0f;

    is_imposter = 1;
    c_rasterizer_shaders::set_pixel_shader_constant_bool(122, 1, &is_imposter);

    main_dir.i = vmf_direction->i;
    main_dir.j = vmf_direction->j;
    main_dir.k = vmf_direction->k;
    main_dir.l = 1.0f;
    c_rasterizer_shaders::set_pixel_shader_constant(1, 1, &main_dir);

    set_real_vector4d(&diffuse_color, vmf_intensity, vmf_intensity, vmf_intensity, 0.0f);
    c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &diffuse_color);
    c_rasterizer_shaders::set_pixel_shader_constant(3, 1, vmf_color);
    c_rasterizer_shaders::set_pixel_shader_constant(4, 1, &blank);

    analytical_light.direction = *analytical_direction;
    analytical_light.color.red =
        analytical_light.color.blue =
        analytical_light.color.green = intensity;
    analytical_light.is_directional_light = true;
    analytical_light.unique_id = FAKED_OBJECT_UBER_LIGHT_ID;
    set_lightmap_analytical_light_constants(&analytical_light, false, 1.0f, NULL);

    bounce_light.clear();
    set_lightmap_bounce_light_constants(&bounce_light, 1.0f);
    return true;
}

void c_lighting_interface::clear_cached_states(void)
{
    m_last_analytical_light_index = INVALID_UBER_LIGHT_ID;
    m_last_gel_texture_index = INVALID_UBER_LIGHT_ID;
}

void c_lighting_interface::clear_cache_per_frame(void)
{
    m_cached_light_stack_top = 0;
}

analytical_light_constants * c_lighting_interface::find_cached_lights(long uber_light_index)
{
#line 1276
    assert_tag_debug_untracked_jul_11_2011(1276, uber_light_index!=FAKED_OBJECT_UBER_LIGHT_ID);

    for (long index = 0; index < m_cached_light_stack_top; index++)
    {
        if (m_cached_lights[index].uber_light_index == uber_light_index)
        {
            m_cached_lights[index].use_count++;
            return &m_cached_lights[index].constants;
        }
    }

    return NULL;
}

void c_lighting_interface::cache_light(long uber_light_index, analytical_light_constants * constants)
{
#line 1290
    assert_tag_debug_untracked_jul_11_2011(1290, uber_light_index!=FAKED_OBJECT_UBER_LIGHT_ID);

    if (m_cached_light_stack_top < k_maximum_cached_lights)
    {
        m_cached_lights[m_cached_light_stack_top].constants = *constants;
        m_cached_lights[m_cached_light_stack_top].use_count = 1;
        m_cached_lights[m_cached_light_stack_top].uber_light_index = uber_light_index;
        m_cached_light_stack_top++;
    }
    else
    {
        long min_use_count = NONE;
        long min_cached_light_index = 0;
        for (long index = 0; index < m_cached_light_stack_top; index++)
        {
            if (min_use_count < m_cached_lights[index].use_count)
            {
                min_cached_light_index = index;
                min_use_count = m_cached_lights[index].use_count;
            }
        }

#line 1311
        assert_tag_debug_untracked_jul_11_2011(1311, VALID_INDEX(min_cached_light_index, k_maximum_cached_lights));
        m_cached_lights[min_cached_light_index].uber_light_index = uber_light_index;
        m_cached_lights[min_cached_light_index].constants = *constants;
        m_cached_lights[min_cached_light_index].use_count = 1;
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
