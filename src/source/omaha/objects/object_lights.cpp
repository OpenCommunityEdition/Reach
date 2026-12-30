/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\object_lights.cpp"

#include "omaha\objects\object_lights.h"

#include <stdio.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "graphicslib\render_globals.h"
#include "omaha\creatures\creature_definitions.h"
#include "omaha\creatures\creatures.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\global_colors.h"
#include "omaha\cseries\location.h"
#include "omaha\geometry\geometry_sampling.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\models.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\scenery_group.h"
#include "omaha\physics\character_physics.h"
#include "omaha\physics\character_physics_definitions.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\lightmap_sample.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_lightmap_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"
#include "omaha\visibility\visibility_collection_items.h"

/* ---------- constants */

static long const k_distant_lighting_sample_offset_maximum = 16;
static long const k_airprobe_dynamic_fallback_index = 0xFFFA;

static argb_color const * const _object_lighting_source_colors[k_object_lighting_source_count] =
{
    global_real_argb_grey,
    global_real_argb_green,
    global_real_argb_green,
    global_real_argb_green,
    global_real_argb_yellow,
    global_real_argb_yellow,
    global_real_argb_blue,
    global_real_argb_blue,
    global_real_argb_magenta,
    global_real_argb_magenta,
    global_real_argb_red,
};

/* ---------- definitions */


/* ---------- globals */

bool object_light_interpolate = true;

/* ---------- public code */

s_object_lighting_source_info::s_object_lighting_source_info(void)
{
    m_source = _object_lighting_source_none;
    sprintf(m_debug_string, "");
}

bool s_dual_vmf_basis::has_analytical_light_contribution(void)
{
    return lights[0].analytical_mask > 0.0f;
}

bool lights_prepare_for_object_static_new(
    long object_index,
    bool does_not_have_valid_sample,
    s_geometry_sample * lighting_sample,
    bool has_valid_lighting_before,
    long * out_frame_index)
{
    bool lit = false;
    object_datum const * actor;
    bool is_sky_object;
    bool try_airprobe;
    object_header_datum const * object_header;
    object_definition const * definition;
    s_object_lighting_source_info source_info;

    actor = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    definition = static_cast<object_definition const *>(
        tag_get(OBJECT_DEFINITION_TAG, actor->object.definition_index));
    object_header = DATUM_GET(object_header_data, object_header_datum, object_index);

    is_sky_object = definition->object.model.index != NONE &&
        TEST_BIT(static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, definition->object.model.index))->flags, 2);
    try_airprobe = definition->object.model.index != NONE &&
        TEST_BIT(static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, definition->object.model.index))->flags, 4);

    if (is_sky_object)
    {
        if (lights_sky_lighting_at_point_new(&actor->object.position, lighting_sample, &source_info) == _distant_lighting_result_success)
        {
            lit = true;
        }
        else
        {
            lit = false;
        }
    }
    else
    {
        bool get_light_from_precomputed_probe = false;
        scenario const * current_scenario = global_scenario_get();
        long render_state_index = object_get_cached_render_state(object_index);
        bool can_sample_probe = true;
        if (render_state_index != NONE)
        {
            object_render_state const * render_state = DATUM_GET(cached_object_render_states, object_render_state, render_state_index);
            can_sample_probe = (render_state->suppress_probe_sampling == 0);
        }

        if (!get_light_from_precomputed_probe &&
            actor->object.air_probe_index != NONE &&
            can_sample_probe &&
            current_scenario->lightmap.index != NONE)
        {
            long masked_air_probe_index = actor->object.air_probe_index & 0x00FFFFFF;
            if (masked_air_probe_index == k_airprobe_dynamic_fallback_index)
            {
                long flags = 0;
                long lighting_result = lights_airprobe_lighting_at_point_new(
                    flags,
                    object_index,
                    &actor->object.position,
                    lighting_sample,
                    __FLT_MAX__);
                if (lighting_result == _distant_lighting_result_success)
                {
                    get_light_from_precomputed_probe = true;
                }
            }
            {
                long lighting_result = c_geometry_sampler::sample_one_air_probe(
                    &actor->object.position,
                    actor->object.air_probe_index,
                    lighting_sample);
                if (lighting_result == _geometry_sampler_outcome_success)
                {
                    if (render_debug_object_lighting || render_debug_object_lighting_refresh)
                    {
                        char object_info[256];
                        csnzprintf(object_info, NUMBEROF(object_info), "oA%d(w%2.1f)", object_index, lighting_sample->m_wetness);
                        render_debug_string_at_point(&actor->object.position, object_info, global_real_argb_yellow);
                        render_debug_sphere(true, &actor->object.position, 0.05f, global_real_argb_yellow);
                    }
                    get_light_from_precomputed_probe = true;
                }
            }
        }

        if (try_airprobe && !get_light_from_precomputed_probe)
        {
            long flags = 0;
            long lighting_result = lights_airprobe_lighting_at_point_new(
                flags,
                object_index,
                &actor->object.position,
                lighting_sample,
                __FLT_MAX__);
            if (lighting_result == _distant_lighting_result_success)
            {
                get_light_from_precomputed_probe = true;
            }
        }

        if (!get_light_from_precomputed_probe &&
            actor->object.stock_probe_index != NONE &&
            current_scenario->lightmap.index != NONE)
        {
            long object_type = object_get_type(object_index);
            if (object_type == _object_type_scenery && render_debug_object_lighting_use_scenery_probe)
            {
                s_scenario_lightmap const * scenario_lightmap = static_cast<s_scenario_lightmap const *>(
                    tag_get(SCENARIO_LIGHTMAP_TAG, current_scenario->lightmap.index));
                long bsp_index = actor->object.current_location.cluster_reference.bsp_index;
                s_scenario_lightmap_bsp_data const * lightmap_bsp = scenario_lightmap->get_lightmap_bsp(bsp_index);
                long stock_probe_index = actor->object.stock_probe_index & 0x00FFFFFF;
                if (VALID_INDEX(stock_probe_index, lightmap_bsp->scenery_probes.count))
                {
                    if (!TEST_BIT(object_header->flags, 5))
                    {
                        s_scenario_lightmap_scenery_probe const * probe = static_cast<s_scenario_lightmap_scenery_probe const *>(
                            tag_block_get_element_with_size(&lightmap_bsp->scenery_probes, stock_probe_index, sizeof(s_scenario_lightmap_scenery_probe)));
                        if (actor->object.m_object_identifier.is_equal(&probe->object_id))
                        {
                            real_point3d object_center;
                            float object_radius;
                            object_get_bounding_sphere(object_index, &object_center, &object_radius);
                            c_geometry_sampler::convert_half_dual_vmf_to_lighting_sample(
                                reinterpret_cast<half_dual_vmf_lightprobe const *>(probe->vmf_terms),
                                lighting_sample);
                            lighting_sample->m_sample_point = object_center;
                            c_lighting_interface::get_lightmap_analytical_light(&lighting_sample->m_analytical_light, probe->analytical_light_index);
                            lighting_sample->m_secondary_analytical_light.clear();
                            lighting_sample->m_wetness = 1.0f;

                            if (s_scenario_wetness_bsp_data const * wetness_data = scenario_wetness_bsp_data_get_by_index(bsp_index))
                                if (NONE != wetness_data->scenery_probe_offset)
                            {
                                long wetness_index = wetness_data->scenery_probe_offset + stock_probe_index;
                                if (VALID_INDEX(wetness_index, wetness_data->wetness_byte_vector.count))
                                {
                                    lighting_sample->m_wetness = static_cast<float>(
                                        *static_cast<char const *>(tag_block_get_element_with_size(&wetness_data->wetness_byte_vector, wetness_index, sizeof(char))));
                                    lighting_sample->m_wetness /= 127.0f;
                                    lighting_sample->m_wetness_interpolated = lighting_sample->m_wetness;
                                }
                            }

                            if (render_debug_object_lighting || render_debug_object_lighting_refresh)
                            {
                                char object_info[256];
                                e_global_color display_color = _global_color_blue;
                                csnzprintf(object_info, NUMBEROF(object_info), "S%d(w%2.1f)|Tag%d", object_index, lighting_sample->m_wetness, actor->object.stock_probe_index);
                                render_debug_string_at_point(&object_center, object_info, &global_real_argb_color_table[display_color]);
                                render_debug_sphere(true, &object_center, 0.05f, &global_real_argb_color_table[display_color]);
                            }
                            get_light_from_precomputed_probe = true;
                        }
                    }
                }
            }
            if (object_type == _object_type_machine && render_debug_object_lighting_use_device_probe)
            {
                s_scenario_lightmap const * scenario_lightmap = static_cast<s_scenario_lightmap const *>(
                    tag_get(SCENARIO_LIGHTMAP_TAG, current_scenario->lightmap.index));
                long bsp_index = actor->object.current_location.cluster_reference.bsp_index;
                s_scenario_lightmap_bsp_data const * lightmap_bsp = scenario_lightmap->get_lightmap_bsp(bsp_index);
                long stock_probe_index = actor->object.stock_probe_index & 0x00FFFFFF;
                if (VALID_INDEX(stock_probe_index, lightmap_bsp->device_machine_probes.count))
                {
                    if (!TEST_BIT(object_header->flags, 5))
                    {
                        s_scenario_lightmap_device_machine_probe_data const * device_probes = static_cast<s_scenario_lightmap_device_machine_probe_data const *>(
                            tag_block_get_element_with_size(&lightmap_bsp->device_machine_probes, stock_probe_index, sizeof(s_scenario_lightmap_device_machine_probe_data)));
                        if (actor->object.m_object_identifier.is_equal(&device_probes->object_id))
                        {
                            if (device_probes->probes.count > 0)
                            {
                                half_dual_vmf_lightprobe const * half_probe = NULL;
                                s_scenario_lightmap_device_machine_probe const * probe = NULL;
                                real_point3d object_center;
                                float object_radius;
                                object_get_bounding_sphere(object_index, &object_center, &object_radius);
                                probe = static_cast<s_scenario_lightmap_device_machine_probe const *>(
                                    tag_block_get_element_with_size(&device_probes->probes, 0, sizeof(s_scenario_lightmap_device_machine_probe)));
                                half_probe = reinterpret_cast<half_dual_vmf_lightprobe const *>(probe->vmf_terms);
                                assert_tag_debug_untracked_jul_11_2011(378, half_probe!=NULL);

                                c_geometry_sampler::convert_half_dual_vmf_to_lighting_sample(half_probe, lighting_sample);
                                lighting_sample->m_sample_point = object_center;
                                c_lighting_interface::get_lightmap_analytical_light(&lighting_sample->m_analytical_light, probe->analytical_light_index);
                                lighting_sample->m_secondary_analytical_light.clear();
                                lighting_sample->m_wetness = 1.0f;

                                if (s_scenario_wetness_bsp_data const * wetness_data = scenario_wetness_bsp_data_get_by_index(bsp_index))
                                    if (NONE != wetness_data->machinery_offset)
                                {
                                    long wetness_index = wetness_data->machinery_offset + stock_probe_index;
                                    if (VALID_INDEX(wetness_index, wetness_data->wetness_byte_vector.count))
                                    {
                                        lighting_sample->m_wetness = static_cast<float>(
                                            *static_cast<char const *>(tag_block_get_element_with_size(&wetness_data->wetness_byte_vector, wetness_index, sizeof(char))));
                                        lighting_sample->m_wetness /= 127.0f;
                                        lighting_sample->m_wetness_interpolated = lighting_sample->m_wetness;
                                    }
                                }

                                if (render_debug_object_lighting || render_debug_object_lighting_refresh)
                                {
                                    char object_info[256];
                                    e_global_color display_color = _global_color_purple;
                                    csnzprintf(object_info, NUMBEROF(object_info), "M%d(w%2.1f):D|Tag%d", object_index, lighting_sample->m_wetness, actor->object.stock_probe_index);
                                    render_debug_string_at_point(&object_center, object_info, &global_real_argb_color_table[display_color]);
                                    render_debug_sphere(true, &object_center, 0.05f, &global_real_argb_color_table[display_color]);
                                }
                                get_light_from_precomputed_probe = true;
                            }
                        }
                    }
                }
            }
        }

        if (!get_light_from_precomputed_probe)
        {
            long cast_flags = 0;
            bool keep_trying = false;
            bool flies = false;

            if (definition->object.type == _object_type_vehicle)
            {
                if (FLAG(vehicle_get_type(object_index)) & 0x2924)
                {
                    flies = true;
                }
            }
            else if (definition->object.type == _object_type_biped)
            {
                if (biped_get_movement_type(object_index) == c_character_physics_component::_mode_flying)
                {
                    flies = true;
                }
            }
            else if (definition->object.type == _object_type_creature)
            {
                object_datum const * creature = static_cast<object_datum const *>(object_get_and_verify_type(object_index, FLAG(_object_type_creature)));
                creature_definition const * creature_def = static_cast<creature_definition const *>(tag_get(CREATURE_DEFINITION_TAG, creature->object.definition_index));
                if (creature_def->creature.physics.physics_flags.test(s_character_physics_definition::_flying_bit))
                {
                    flies = true;
                }
            }

            assert_tag_debug_untracked_jul_11_2011(461, lighting_sample);

            if (actor->object.flags.test(static_cast<e_object_data_flags>(12)))
            {
                SET_FLAG(cast_flags, _distant_lighting_raycast_sideways_bit, true);
            }
            if (definition->object.flags.test(_object_definition_flag_bit_1))
            {
                SET_FLAG(cast_flags, _distant_lighting_raycast_sideways_bit, true);
            }
            if (definition->object.flags.test(_object_definition_flag_bit_12))
            {
                SET_FLAG(cast_flags, _distant_lighting_flag_3_bit, true);
            }
            bool extra_flag = definition->object.flags.test(_object_definition_flag_bit_13);
            float closest_dist;

            long initial_lighting_result = lights_distant_lighting_at_point_new(
                cast_flags,
                object_index,
                object_index,
                does_not_have_valid_sample,
                &actor->object.position,
                lighting_sample,
                NULL,
                flies,
                extra_flag,
                &closest_dist);

            if (initial_lighting_result == _distant_lighting_result_failure)
            {
                keep_trying = true;
            }
            else if (initial_lighting_result == _distant_lighting_result_hit_but_failure)
            {
                initial_lighting_result = _distant_lighting_result_failure;
                keep_trying = true;
            }

            bool hit_geometry = false;

            if (keep_trying && !flies && TEST_BIT(cast_flags, _distant_lighting_raycast_sideways_bit))
            {
                SET_FLAG(cast_flags, _distant_lighting_raycast_sideways_bit, true);
                initial_lighting_result = lights_distant_lighting_at_point_new(
                    cast_flags,
                    object_index,
                    object_index,
                    does_not_have_valid_sample,
                    &actor->object.position,
                    lighting_sample,
                    NULL,
                    flies,
                    extra_flag,
                    &closest_dist);
                if (initial_lighting_result == _distant_lighting_result_failure || initial_lighting_result == _distant_lighting_result_hit_but_failure)
                {
                    keep_trying = true;
                }
                else
                {
                    keep_trying = false;
                }
                hit_geometry = (initial_lighting_result == _distant_lighting_result_hit_but_failure);
            }

            if (!hit_geometry)
            {
                if (keep_trying)
                {
                    initial_lighting_result = lights_airprobe_lighting_at_point_new(
                        cast_flags,
                        object_index,
                        &actor->object.position,
                        lighting_sample,
                        __FLT_MAX__);
                    if (initial_lighting_result == _distant_lighting_result_failure || initial_lighting_result == _distant_lighting_result_hit_but_failure)
                    {
                        keep_trying = true;
                    }
                    else
                    {
                        keep_trying = false;
                    }
                }
                else
                {
                    s_geometry_sample airprobe_sample;
                    initial_lighting_result = lights_airprobe_lighting_at_point_new(
                        cast_flags,
                        object_index,
                        &actor->object.position,
                        &airprobe_sample,
                        closest_dist);
                    if (initial_lighting_result == _distant_lighting_result_failure || initial_lighting_result == _distant_lighting_result_hit_but_failure)
                    {
                    }
                    else
                    {
                        *lighting_sample = airprobe_sample;
                        keep_trying = false;
                    }
                }

                if (keep_trying && !has_valid_lighting_before)
                {
                    if (lights_sky_lighting_at_point_new(&actor->object.position, lighting_sample, &source_info) == _distant_lighting_result_success)
                    {
                        keep_trying = false;
                    }
                }
            }

            if (keep_trying)
            {
                if (render_debug_object_lighting || render_debug_object_lighting_refresh)
                {
                    char object_info[256];
                    real_point3d object_center;
                    float object_radius;
                    object_get_bounding_sphere(object_index, &object_center, &object_radius);
                    csnzprintf(object_info, NUMBEROF(object_info), "):(%2.1f)%d", lighting_sample->m_wetness, object_index);
                    render_debug_string_at_point(&object_center, object_info, global_real_argb_red);
                    render_debug_sphere(true, &object_center, 0.05f, global_real_argb_red);
                }
            }

            lit = !keep_trying;
        }
        else
        {
            lit = true;
        }
    }

    if (!lighting_sample->m_dual_vmf.has_analytical_light_contribution())
    {
        lighting_sample->m_directional_analytical_light.clear();
    }

    if (lit)
    {
        *out_frame_index = c_render_globals::get_frame_index();
        lighting_sample->m_analytical_light.convert_point_light_to_directional_light(
            &actor->object.position,
            &lighting_sample->m_directional_analytical_light);
    }

    return lit;
}

long lights_distant_lighting_at_point_new(
    long flags,
    long object_index,
    long ignore_object_index,
    bool need_valid_sample,
    real_point3d const * position,
    s_geometry_sample * out_sample,
    vector3d const * override_direction,
    bool is_flying,
    bool unknown_flag,
    float * out_closest_distance)
{
    *out_closest_distance = __FLT_MAX__;
    long lighting_result = _distant_lighting_result_failure;
    long vector_total = 0;
    real_point3d origin;
    long offset_count = 0;
    vector3d const * vector_array = NULL;
    vector3d local_temp_vectors[k_distant_lighting_sample_offset_maximum];
    vector3d const * probe_offsets = NULL;
    bool hit_anything_during_test;
    vector3d local_temp_offsets[k_distant_lighting_sample_offset_maximum];

    static long profile_index = profiler_add_new_definition("distant_lighting_at_point", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 616);
    c_profile_instance profile_zone(profile_index);
    if (g_profiler_collection_enabled)
        profile_zone.begin();

    if (TEST_BIT(flags, _distant_lighting_raycast_sideways_bit))
    {
        real_point3d object_center;
        float object_radius;
        object_get_bounding_sphere(object_index, &object_center, &object_radius);
        object_radius = MAX(object_radius, 0.05f);
        static vector3d const lightmap_sample_raycast_sideways[] =
        {
            { -10.0f, 0.0f, -5.0f },
            { 10.0f, 0.0f, -5.0f },
            { 0.0f, -10.0f, -5.0f },
            { 0.0f, 10.0f, -5.0f },
            { 0.0f, 0.0f, -40.0f },
            { -10.0f, 0.0f, 5.0f },
            { 10.0f, 0.0f, 5.0f },
            { 0.0f, -10.0f, 5.0f },
            { 0.0f, 10.0f, 5.0f },
        };

        assert_tag_debug_untracked_jul_11_2011(627, NUMBEROF(lightmap_sample_raycast_sideways) <= k_distant_lighting_sample_offset_maximum);

        for (long i = 0; i < NUMBEROF(lightmap_sample_raycast_sideways); i++)
        {
            scale_vector3d(&lightmap_sample_raycast_sideways[i], object_radius, &local_temp_vectors[i]);
        }
        vector_array = local_temp_vectors;
        vector_total = NUMBEROF(lightmap_sample_raycast_sideways);
        offset_count = 0;
    }
    else if (TEST_BIT(flags, _distant_lighting_use_input_vector))
    {
        assert_tag_debug_untracked_jul_11_2011(637, override_direction!=NULL);
        vector_array = override_direction;
        vector_total = 1;
        offset_count = 0;
    }
    else if (TEST_BIT(flags, _distant_lighting_flag_3_bit))
    {
        real_point3d object_center;
        float object_radius;
        object_get_bounding_sphere(object_index, &object_center, &object_radius);
        object_radius = MAX(object_radius, 0.05f);
        float const object_ray_casting_radius = MAX(object_radius, 0.4f);

        scale_vector3d(global_up3d, object_ray_casting_radius * 3.0f, &local_temp_vectors[0]);
        scale_vector3d(global_down3d, object_radius * 0.1f, &local_temp_offsets[0]);
        vector_array = local_temp_vectors;
        probe_offsets = local_temp_offsets;
        vector_total = 1;
        offset_count = 1;
    }
    else
    {
        long category = object_get_type(object_index);
        bool is_scenery_or_biped = (category == _object_type_scenery || category == _object_type_biped);
        bool is_object_dead = false;
        if (category == _object_type_biped)
        {
            object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
            if (object->object.damage_flags.test(_object_dead_bit))
            {
                is_object_dead = true;
            }
        }

        vector3d object_forward;
        vector3d object_up;
        object_get_orientation_interpolated(object_index, &object_forward, &object_up);

        real_point3d object_center;
        float object_radius;
        object_get_bounding_sphere(object_index, &object_center, &object_radius);
        object_radius = MAX(object_radius, 0.05f);
        float const object_ray_casting_radius = MAX(object_radius, 0.4f);

        vector_array = local_temp_vectors;
        probe_offsets = local_temp_offsets;

        if (is_flying)
        {
            scale_vector3d(global_down3d, object_ray_casting_radius * 2.0f, &local_temp_vectors[0]);
            scale_vector3d(global_up3d, 0.0f, &local_temp_offsets[0]);
            scale_vector3d(global_up3d, object_ray_casting_radius * 2.0f, &local_temp_vectors[1]);
            scale_vector3d(global_up3d, 0.0f, &local_temp_offsets[1]);
            vector_total = 2;
            offset_count = 2;
        }
        else if (is_object_dead)
        {
            scale_vector3d(global_down3d, object_ray_casting_radius * 10.0f, &local_temp_vectors[0]);
            scale_vector3d(global_up3d, object_radius, &local_temp_offsets[0]);
            scale_vector3d(&object_up, -object_ray_casting_radius * 3.0f, &local_temp_vectors[1]);
            scale_vector3d(vector_array, -0.01f, &local_temp_offsets[1]);
            scale_vector3d(&object_up, -object_ray_casting_radius * 4.0f, &local_temp_vectors[2]);
            scale_vector3d(&object_up, object_radius, &local_temp_offsets[2]);
            vector_total = 3;
            offset_count = 3;
        }
        else if (is_scenery_or_biped)
        {
            scale_vector3d(&object_up, -object_ray_casting_radius * 3.0f, &local_temp_vectors[0]);
            scale_vector3d(vector_array, -0.01f, &local_temp_offsets[0]);
            scale_vector3d(&object_up, -object_ray_casting_radius * 4.0f, &local_temp_vectors[1]);
            scale_vector3d(&object_up, object_radius, &local_temp_offsets[1]);
            scale_vector3d(global_down3d, object_ray_casting_radius * 10.0f, &local_temp_vectors[2]);
            scale_vector3d(global_up3d, object_radius, &local_temp_offsets[2]);
            vector_total = 3;
            offset_count = 3;
        }
        else
        {
            scale_vector3d(global_down3d, object_ray_casting_radius * 10.0f, &local_temp_vectors[0]);
            if (category == _object_type_vehicle &&
                object_radius > 2.0f &&
                TEST_BIT(global_scenario_get()->flags, _scenario_big_vehicle_use_center_point_for_light_sampling_bit))
            {
                scale_vector3d(global_up3d, object_radius * 0.1f, &local_temp_offsets[0]);
            }
            else
            {
                scale_vector3d(global_up3d, object_radius, &local_temp_offsets[0]);
            }
            vector_total = 1;
            offset_count = 1;
        }
    }

    {
        s_geometry_sample lighting_sample;
        float ray_length;
        e_geometry_sampler_outcome status;
        long vector_index;
        hit_anything_during_test = false;
        for (vector_index = 0; vector_index < vector_total && lighting_result == _distant_lighting_result_failure; vector_index++)
        {
            if (offset_count == 0)
            {
                point_from_line3d(position, &vector_array[vector_index], -0.001f, &origin);
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(770, offset_count>=0 && vector_index<offset_count && offset_count<16);
                point_from_line3d(position, &probe_offsets[vector_index], 1.0f, &origin);
            }

            static long tv_profile_index = profiler_add_new_definition("distant_lighting_at_point_tv", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 774);
            c_profile_instance tv_profile(tv_profile_index);
            if (g_profiler_collection_enabled)
                tv_profile.begin();

            status = c_geometry_sampler::sample(
                origin,
                vector_array[vector_index],
                object_index,
                unknown_flag,
                ignore_object_index,
                true,
                true,
                &ray_length,
                lighting_sample);
            tv_profile.end();

            if (status == _geometry_sampler_outcome_success)
            {
                if (render_debug_object_lighting || render_debug_object_lighting_refresh)
                {
                    real_point3d end_cast_point;
                    point_from_line3d(&origin, &vector_array[vector_index], 1.0f, &end_cast_point);
                    render_debug_line(true, &origin, &end_cast_point, global_real_argb_green);
                }
                *out_closest_distance = MIN(*out_closest_distance, ray_length);
                lighting_result = _distant_lighting_result_success;
                *out_sample = lighting_sample;
                hit_anything_during_test = true;
            }
            else
            {
                if (render_debug_object_lighting || render_debug_object_lighting_refresh)
                {
                    real_point3d end_cast_point;
                    point_from_line3d(&origin, &vector_array[vector_index], 1.0f, &end_cast_point);
                    render_debug_line(true, &origin, &end_cast_point, global_real_argb_red);
                    // Retail compares the same count twice here, leaving this debug sphere unreachable.
                    if (vector_total == vector_total - 1 && lighting_result == _distant_lighting_result_failure)
                    {
                        render_debug_sphere(true, &end_cast_point, 0.02f, global_real_argb_red);
                    }
                }
            }

            if (status == _geometry_sampler_outcome_hit_but_failure)
            {
                hit_anything_during_test = true;
            }
        }

        if (render_debug_object_lighting || render_debug_object_lighting_refresh)
        {
            char object_info[256];
            e_global_color display_color;
            if (lighting_result == _distant_lighting_result_success)
            {
                display_color = _global_color_green;
            }
            else
            {
                display_color = _global_color_grey;
            }
            csnzprintf(object_info, NUMBEROF(object_info), "%d(w%2.1f)[%d/%d][%x]", object_index, out_sample->m_wetness, vector_index, vector_total, lighting_sample.m_analytical_light.unique_id);
            render_debug_string_at_point(&origin, object_info, &global_real_argb_color_table[display_color]);
            render_debug_sphere(true, &origin, 0.05f, &global_real_argb_color_table[display_color]);
        }

        if (lighting_result != _distant_lighting_result_success && hit_anything_during_test)
        {
            lighting_result = _distant_lighting_result_hit_but_failure;
        }
    }

    profile_zone.end();
    return lighting_result;
}

long lights_airprobe_lighting_at_point_new(
    long flags,
    long object_index,
    real_point3d const * position,
    s_geometry_sample * lighting_sample,
    float maximum_distance)
{
    real_point3d object_center;
    float object_radius;
    object_get_bounding_sphere(object_index, &object_center, &object_radius);

    float closest_probe_distance;
    if (c_geometry_sampler::sample_air_probes(&object_center, lighting_sample, maximum_distance, &closest_probe_distance) == _geometry_sampler_outcome_success)
    {
        assert_tag_debug_untracked_jul_11_2011(872, closest_probe_distance<=maximum_distance);
        if (render_debug_object_lighting || render_debug_object_lighting_refresh)
        {
            char object_info[256];
            csnzprintf(object_info, NUMBEROF(object_info), "A%d(w%2.1f)", object_index, lighting_sample->m_wetness);
            render_debug_string_at_point(&object_center, object_info, global_real_argb_yellow);
            render_debug_sphere(true, &object_center, 0.05f, global_real_argb_yellow);
        }
        return _distant_lighting_result_success;
    }
    else
    {
        return _distant_lighting_result_failure;
    }
}

long lights_sky_lighting_at_point_new(
    real_point3d const * position,
    s_geometry_sample * lighting_sample,
    s_object_lighting_source_info * source_info)
{
    long result = _distant_lighting_result_failure;
    {
        s_location location;
        scenario_location_from_point(&location, position);
        long sky_index = c_lighting_interface::sky_index_at_point(&location);
        if (sky_index != NONE)
        {
            scenario const * current_scenario = global_scenario_get();
            if (VALID_INDEX(sky_index, current_scenario->sky_references.count))
            {
                s_scenario_sky_reference const * sky_reference;
                long sky_element_index = sky_index % current_scenario->sky_references.count;
                sky_reference = static_cast<s_scenario_sky_reference const *>(
                    tag_block_get_element_with_size(&current_scenario->sky_references, sky_element_index, sizeof(s_scenario_sky_reference)));
                if (sky_reference->sky.index != NONE)
                {
                    s_scenery_definition const * scenery = static_cast<s_scenery_definition const *>(
                        tag_get(SCENERY_DEFINITION_TAG, sky_reference->sky.index));
                    if (scenery->object.object.model.index != NONE)
                    {
                        s_model_definition const * model_definition = static_cast<s_model_definition const *>(
                            tag_get(MODEL_DEFINITION_TAG, scenery->object.object.model.index));
                        if (model_definition->render_model.index != NONE)
                        {
                            render_model_definition const * render_model = static_cast<render_model_definition const *>(
                                tag_get(RENDER_MODEL_DEFINITION_TAG, model_definition->render_model.index));
                            memcpy(&lighting_sample->m_dual_vmf, render_model->vmf_constants, sizeof(render_model->vmf_constants));
                            lighting_sample->m_analytical_light.direction = render_model->sun_direction;
                            lighting_sample->m_analytical_light.color = render_model->sun_color_rgb;
                            lighting_sample->m_analytical_light.is_directional_light = true;
                            lighting_sample->m_analytical_light.unique_id = 0xFFBEEF00 | (sky_element_index & 0xFF);
                            lighting_sample->m_directional_analytical_light = lighting_sample->m_analytical_light;
                            lighting_sample->m_normal = *global_up3d;
                            lighting_sample->m_diffuse.red = 0.0f;
                            lighting_sample->m_diffuse.green = 0.0f;
                            lighting_sample->m_diffuse.blue = 0.0f;
                            result = _distant_lighting_result_success;
                            if (source_info)
                            {
                                source_info->m_source = _object_lighting_source_sky_bsp;
                            }
                        }
                    }
                }
            }
        }
    }

    if (result != _distant_lighting_result_success)
    {
        if (c_visible_items::get_global_items().skies.get_count() > 0)
        {
            bool successfully_get_sky = c_lighting_interface::get_default_sky_lightprobe(&lighting_sample->lightmap_sample);
            if (successfully_get_sky)
            {
                lighting_sample->m_normal = *global_up3d;
                lighting_sample->m_diffuse.red = 1.0f;
                lighting_sample->m_diffuse.green = 1.0f;
                lighting_sample->m_diffuse.blue = 1.0f;
                result = _distant_lighting_result_success;
                if (source_info)
                {
                    source_info->m_source = _object_lighting_source_sky_default;
                }
            }
        }
    }

    lighting_sample->m_wetness = 1.0f;
    lighting_sample->m_wetness_interpolated = 1.0f;
    lighting_sample->m_secondary_analytical_light.clear();
    return result;
}
