#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cutscene\\cinematic_lighting.cpp"
/* ---------- headers */

#include "omaha\cutscene\cinematic_lighting.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\camera\camera_scripting.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\cutscene\cinematics_definitions.h"
#include "omaha\cutscene\new_cinematic_lighting_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\lights.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"

/* ---------- public code */

long * s_cinematic_light_globals::dynamic_light_allocate(long object_index, long flags)
{
    long * result = NULL;
    for (long i = 0; i < dynamic_light_count; ++i)
    {
        if (dynamic_lights[i].light_index == NONE)
        {
            dynamic_lights[i].object_index = object_index;
            dynamic_lights[i].flags = flags;
            result = &dynamic_lights[i].light_index;
            goto done;
        }
    }

    if (dynamic_light_count < 16)
    {
        result = &dynamic_lights[dynamic_light_count].light_index;
        dynamic_lights[dynamic_light_count].object_index = object_index;
        dynamic_lights[dynamic_light_count].flags = flags;
        *result = NONE;
        ++dynamic_light_count;
    }
done:
    return result;
}

void s_cinematic_light_globals::dynamic_lights_destroy_all(bool force)
{
    for (long i = 0; i < dynamic_light_count; ++i)
    {
        dynamic_light_destroy(i, force);
    }
    if (force)
    {
        dynamic_light_count = 0;
    }
}

void s_cinematic_light_globals::dynamic_light_destroy(long state_index, bool force)
{
    if (dynamic_lights[state_index].light_index != NONE && (force || !(dynamic_lights[state_index].flags & 1)))
    {
        if (datum_try_and_get(light_data, dynamic_lights[state_index].light_index))
        {
            light_delete(dynamic_lights[state_index].light_index);
        }
        dynamic_lights[state_index].light_index = NONE;
    }
}

void s_cinematic_light_globals::destroy_object_dynamic_lights(long object_index, bool force)
{
    for (long i = 0; i < dynamic_light_count; ++i)
    {
        s_dynamic_light_state * state = &dynamic_lights[i];
        if (state->object_index == object_index)
        {
            dynamic_light_destroy(i, force);
        }
    }
}

void s_cinematic_light_globals::s_sh_light_state::initialize(void)
{
    direct_light_scale = 1.0f;
    indirect_light_scale = 1.0f;
    direct_specular_scale = 1.0f;
    indirect_specular_scale = 1.0f;
}

void hierarchy_set_cinematic_lighting_bit(long object_index)
{
    static_cast<object_datum *>(object_get(object_index))->object.flags.set(_object_cinematic_lighting_bit, true);
    long child_object_index = static_cast<object_datum *>(object_get(object_index))->object.first_child_object_index;
    while (child_object_index != NONE)
    {
        hierarchy_set_cinematic_lighting_bit(child_object_index);
        child_object_index = static_cast<object_datum *>(object_get(child_object_index))->object.next_object_index;
    }
}

long s_cinematic_light_globals::sh_light_get(long object_index, bool allocate)
{
    long result = NONE;
    for (long i = 0; i < sh_light_count; ++i)
    {
        if (sh_lights[i].object_index == object_index)
        {
            result = i;
            break;
        }
    }
    if (result == NONE && allocate)
    {
        if (sh_light_count < 64)
        {
            result = sh_light_count;
            ++sh_light_count;
        }
        else
        {
            for (long i = 0; i < sh_light_count; ++i)
            {
                if (sh_lights[i].object_index == NONE)
                {
                    result = i;
                    break;
                }
            }
        }
        if (result != NONE)
        {
            hierarchy_set_cinematic_lighting_bit(object_index);
            sh_lights[result].object_index = object_index;
            sh_lights[result].initialize();
        }
    }
    return result;
}

s_cinematic_light_globals::s_sh_light_state * s_cinematic_light_globals::get_sh_light_state(long state_index)
{
    assert_tag_debug_untracked_jul_11_2011(192, VALID_INDEX(state_index, sh_light_count));
    return &sh_lights[state_index];
}

void s_cinematic_light_globals::sh_lights_destroy_all(bool force)
{
    for (long i = 0; i < sh_light_count; ++i)
    {
        sh_light_destroy(i, force);
    }
    if (force)
    {
        sh_light_count = 0;
    }
}

void s_cinematic_light_globals::sh_light_destroy(long state_index, bool force)
{
    if (sh_lights[state_index].object_index != NONE && (force || !(sh_lights[state_index].flags & 1)))
    {
        object_datum * object = static_cast<object_datum *>(object_try_and_get(sh_lights[state_index].object_index));
        if (object)
        {
            object->object.flags.set(_object_cinematic_lighting_bit, false);
        }
        sh_lights[state_index].object_index = NONE;
    }
}

void s_cinematic_light_globals::destroy_object_sh_lights(long object_index, bool force)
{
    long state_index = sh_light_get(object_index, false);
    if (state_index != NONE)
    {
        sh_light_destroy(state_index, force);
    }
}

void cinematic_to_vmf(s_cinematic_vmf_light const * light, real_matrix4x3 const * camera, s_dual_vmf_basis * basis)
{
    light->direction.get_direction(camera, &basis->lights[0].direction, NULL);
    real_rgb_color_scale(&light->color, light->intensity, &basis->lights[0].color);
    real_rgb_color_scale(&light->ambient_color, light->ambient_intensity, &basis->lights[1].color);
    basis->lights[0].normalized_bandwidth = light->normalized_bandwidth;
    basis->lights[0].analytical_mask = 1.0f;
    basis->lights[1].analytical_mask = 1.0f;
}

void apply_cinematic_sh_lighting(s_cinematic_light_globals::s_sh_light_state * state, long lighting_index, long flags, real_matrix4x3 const * camera)
{
    s_cinematic_lighting const * lighting = s_cinematic_lighting::get(lighting_index);
    state->flags = flags;
    state->lighting_index = lighting_index;
    state->camera = *camera;
    state->direct_light_scale = lighting->sampled_vmf_light_weight;
    state->indirect_light_scale = lighting->sampled_analytical_light_weight;
    state->direct_specular_scale = lighting->vmf_light_scale;
    state->indirect_specular_scale = lighting->analytical_light_scale;
    cinematic_to_vmf(&lighting->vmf, camera, &state->lighting.m_dual_vmf);
    lighting->vmf.analytical_direction.get_direction(camera, &state->lighting.m_analytical_light.direction, NULL);
    real_rgb_color_scale(&lighting->vmf.analytical_color, lighting->vmf.analytical_intensity, &state->lighting.m_analytical_light.color);
}

s_cinematic_lighting const * s_cinematic_lighting::get(long tag_index)
{
    return static_cast<s_cinematic_lighting const *>(tag_get(NEW_CINEMATIC_LIGHTING_TAG, tag_index));
}

void cinematic_light_object_internal(long object_index, long marker_name, long lighting_index, long flags, real_matrix4x3 const * camera)
{
    s_cinematic_lighting const * definition = s_cinematic_lighting::get(lighting_index);
    s_cinematic_light_globals * data = get_cinematic_light_globals();
    if (definition->sampled_vmf_light_weight != 1.0f || definition->vmf_light_scale != 1.0f ||
        definition->sampled_analytical_light_weight != 1.0f || definition->analytical_light_scale != 1.0f)
    {
        long state_index = data->sh_light_get(object_index, true);
        if (state_index != NONE)
        {
            s_cinematic_light_globals::s_sh_light_state * state = data->get_sh_light_state(state_index);
            apply_cinematic_sh_lighting(state, lighting_index, flags, camera);
        }
    }
    if (object_can_interpolate(object_index))
    {
        object_compute_node_orientations(object_index, NULL, NULL);
    }
    object_compute_node_matrices(object_index);

    object_marker marker;
    real_point3d translation;
    if (marker_name && object_get_markers_by_string_id(object_index, marker_name, &marker, 1) > 0)
    {
        translation = marker.matrix.position;
    }
    else
    {
        object_datum * object = static_cast<object_datum *>(object_get(object_index));
        translation = object->object.position;
    }

    for (long i = 0; i < definition->dynamic_lights.count; ++i)
    {
        s_cinematic_dynamic_light * dynamic_light = definition->get_dynamic_light(i);
        long * light_index = data->dynamic_light_allocate(object_index, flags);
        if (light_index)
        {
            *light_index = dynamic_light->create(&translation, camera, object_index, marker_name);
        }
    }
}

s_cinematic_dynamic_light * s_cinematic_lighting::get_dynamic_light(long light_index) const
{
    return static_cast<s_cinematic_dynamic_light *>(tag_block_get_element_with_size(&dynamic_lights, light_index, sizeof(s_cinematic_dynamic_light)));
}

void cinematic_lighting_rebuild_all(void)
{
    s_cinematic_light_globals * globals = get_cinematic_light_globals();
    for (long i = 0; i < globals->sh_light_count; ++i)
    {
        globals->sh_lights[i].initialize();
        apply_cinematic_sh_lighting(&globals->sh_lights[i], globals->sh_lights[i].lighting_index,
            globals->sh_lights[i].flags, &globals->sh_lights[i].camera);
    }
}

void cinematic_lights_initialize_for_shot(long shot_index)
{
    cinematic_lights_destroy_shot();
    s_cinematic_scene * scene = global_cinematic_scene_try_and_get();
    if (scene)
    {
        if (!VALID_INDEX(shot_index, scene->shots.count))
        {
            generate_event(_event_error, "cinematic scene attempted to create lights for non-existant shot %d (maximum %d)", shot_index, scene->shots.count);
            goto done;
        }

        s_scene_shot * source = static_cast<s_scene_shot *>(tag_block_get_element_with_size(&scene->shots, shot_index, sizeof(s_scene_shot)));
        render_exposure_set_environment_darken(source->environment_darken * 8.0f);
        real_matrix4x3 transform = *global_identity4x3;
        if (source->camera_frames.count > 0)
        {
            s_camera_frame_dynamic * frame = static_cast<s_camera_frame_dynamic *>(tag_block_get_element_with_size(&source->camera_frames, 0, sizeof(s_camera_frame_dynamic)));
            scripted_camera_get_deterministic_cinematic_camera_matrix(frame, &transform);
        }
        for (long i = 0; i < source->lighting.count; ++i)
        {
            s_scene_shot_lighting * lighting = static_cast<s_scene_shot_lighting *>(tag_block_get_element_with_size(&source->lighting, i, sizeof(s_scene_shot_lighting)));
            if (lighting->lighting.index == NONE)
            {
                generate_event(_event_error, "cinematic scene attempted to assign cinematic lighting for cinematic object (%d), but no lighting is specified", lighting->object_index);
                continue;
            }
            long object_index = cinematic_object_try_and_get_by_index(lighting->object_index);
            if (object_index == NONE)
            {
                generate_event(_event_error, "cinematic scene attempted to create light for cinematic object (%d), but cannot find the object", lighting->object_index);
                continue;
            }
            cinematic_light_object_internal(object_index, lighting->marker_name, lighting->lighting.index, lighting->flags, &transform);
        }
    }
done:
    return;
}

void cinematic_lights_destroy_shot(void)
{
    s_cinematic_light_globals * globals = get_cinematic_light_globals();
    globals->dynamic_lights_destroy_all(false);
    globals->sh_lights_destroy_all(false);
    render_exposure_set_environment_darken(0.0f);
}

void cinematic_lights_destroy(void)
{
    s_cinematic_light_globals * globals = get_cinematic_light_globals();
    globals->dynamic_lights_destroy_all(true);
    globals->sh_lights_destroy_all(true);
    render_exposure_set_environment_darken(0.0f);
}

void cinematic_light_object(long object_index, long marker_name, long palette_index, short camera_index)
{
    scenario * source = global_scenario_try_and_get();
    if (!source)
    {
        generate_event(_event_error, "cinematic_lighting: cannot apply to an object because there is no global scenario active");
        goto done;
    }
    if (palette_index == NONE)
    {
        generate_event(_event_error, "cinematic_lighting: invalid scenario cinematic lighting palette index (%d)", palette_index);
        goto done;
    }
    long index = static_cast<s_scenario_cinematic_lighting_palette_entry *>(tag_block_get_element_with_size(
        &source->cinematic_lighting_palette, palette_index, sizeof(s_scenario_cinematic_lighting_palette_entry)))->lighting.index;
    if (index == NONE)
    {
        generate_event(_event_error, "cinematic_lighting: cinematic lighting palette entry (%d) is invalid", palette_index);
        goto done;
    }
    if (object_index == NONE || !object_try_and_get(object_index))
    {
        generate_event(_event_error, "cinematic_lighting: cannot find object to apply cinematic lighting");
        goto done;
    }
    real_matrix4x3 transform;
    if (VALID_INDEX(camera_index, source->cutscene_camera_points.count))
    {
        s_cutscene_camera_point * point = static_cast<s_cutscene_camera_point *>(tag_block_get_element_with_size(
            &source->cutscene_camera_points, camera_index, sizeof(s_cutscene_camera_point)));
        matrix4x3_rotation_from_angles(&transform, point->orientation.yaw, point->orientation.pitch, point->orientation.roll);
    }
    else
    {
        generate_event(_event_warning, "camera_scripting:scripted_camera_set: cutscene camera point %d does not exist", camera_index);
        goto done;
    }
    cinematic_light_object_internal(object_index, marker_name, index, 0, &transform);
done:
    return;
}

void cinematic_light_object_off(long object_index)
{
    if (object_index == NONE || !object_try_and_get(object_index))
    {
        generate_event(_event_error, "cannot find object to remove cinematic lighting from");
        return;
    }
    else
    {
        s_cinematic_light_globals * globals = get_cinematic_light_globals();
        globals->destroy_object_sh_lights(object_index, true);
        globals->destroy_object_dynamic_lights(object_index, true);
    }
}

void cinematic_lighting_update_dynamic_light_direction(char const * name, long light_index, float yaw, float pitch, float distance)
{
    long tag_index = tag_loaded(NEW_CINEMATIC_LIGHTING_TAG, name);
    if (tag_index == NONE)
    {
        generate_event(_event_error, "cinematic_lighting: tag %s is not loaded", name);
        goto done;
    }
    s_cinematic_lighting const * definition = s_cinematic_lighting::get(tag_index);
    if (!VALID_INDEX(light_index, definition->dynamic_lights.count))
    {
        generate_event(_event_error, "cinematic_lighting: invalid light index (%d)", light_index);
        goto done;
    }
    s_cinematic_dynamic_light * element = definition->get_dynamic_light(light_index);
    element->direction.front_back = pitch;
    element->direction.direction = yaw;
    element->distance = distance;

    s_cinematic_scene * source = global_cinematic_scene_try_and_get();
    if (!source)
    {
        generate_event(_event_error, "cinematic_lighting: could not get cinematic scene");
        goto done;
    }
    long current = cinematic_get_shot_index();
    if (VALID_INDEX(current, source->shots.count))
    {
        cinematic_lights_initialize_for_shot(current);
    }
done:
    return;
}

void cinematic_lighting_update_vmf_light(char const * name, float yaw, float pitch, float intensity, float red, float green, float blue, float bandwidth)
{
    long tag_index = tag_loaded(NEW_CINEMATIC_LIGHTING_TAG, name);
    if (tag_index == NONE)
    {
        generate_event(_event_error, "cinematic_lighting: tag %s is not loaded", name);
        goto done;
    }
    s_cinematic_lighting * definition = s_cinematic_lighting::get_modifiable(tag_index);
    set_real_rgb_color(&definition->vmf.color, red, green, blue);
    definition->vmf.intensity = intensity;
    definition->vmf.direction.front_back = pitch;
    definition->vmf.direction.direction = yaw;
    definition->vmf.normalized_bandwidth = bandwidth;

    s_cinematic_scene * source = global_cinematic_scene_try_and_get();
    if (!source)
    {
        generate_event(_event_error, "cinematic_lighting: could not get cinematic scene");
        goto done;
    }
    long current = cinematic_get_shot_index();
    if (VALID_INDEX(current, source->shots.count))
    {
        cinematic_lights_initialize_for_shot(current);
    }
done:
    return;
}

s_cinematic_lighting * s_cinematic_lighting::get_modifiable(long tag_index)
{
    return static_cast<s_cinematic_lighting *>(tag_get(NEW_CINEMATIC_LIGHTING_TAG, tag_index));
}

void cinematic_lighting_update_analytical_light(char const * name, float yaw, float pitch, float intensity, float red, float green, float blue)
{
    long tag_index = tag_loaded(NEW_CINEMATIC_LIGHTING_TAG, name);
    if (tag_index == NONE)
    {
        generate_event(_event_error, "cinematic_lighting: tag %s is not loaded", name);
        goto done;
    }
    s_cinematic_lighting * definition = s_cinematic_lighting::get_modifiable(tag_index);
    set_real_rgb_color(&definition->vmf.analytical_color, red, green, blue);
    definition->vmf.analytical_intensity = intensity;
    definition->vmf.analytical_direction.front_back = pitch;
    definition->vmf.analytical_direction.direction = yaw;

    s_cinematic_scene * source = global_cinematic_scene_try_and_get();
    if (!source)
    {
        generate_event(_event_error, "cinematic_lighting: could not get cinematic scene");
        goto done;
    }
    long current = cinematic_get_shot_index();
    if (VALID_INDEX(current, source->shots.count))
    {
        cinematic_lights_initialize_for_shot(current);
    }
done:
    return;
}

void cinematic_lighting_update_ambient_light(char const * name, float intensity, float red, float green, float blue)
{
    long tag_index = tag_loaded(NEW_CINEMATIC_LIGHTING_TAG, name);
    if (tag_index == NONE)
    {
        generate_event(_event_error, "cinematic_lighting: tag %s is not loaded", name);
        goto done;
    }
    s_cinematic_lighting * definition = s_cinematic_lighting::get_modifiable(tag_index);
    set_real_rgb_color(&definition->vmf.ambient_color, red, green, blue);
    definition->vmf.ambient_intensity = intensity;

    s_cinematic_scene * source = global_cinematic_scene_try_and_get();
    if (!source)
    {
        generate_event(_event_error, "cinematic_lighting: could not get cinematic scene");
        goto done;
    }
    long current = cinematic_get_shot_index();
    if (VALID_INDEX(current, source->shots.count))
    {
        cinematic_lights_initialize_for_shot(current);
    }
done:
    return;
}

void cinematic_lighting_update_scales(char const * name, float direct, float indirect, float direct_specular, float indirect_specular)
{
    long tag_index = tag_loaded(NEW_CINEMATIC_LIGHTING_TAG, name);
    if (tag_index == NONE)
    {
        generate_event(_event_error, "cinematic_lighting: tag %s is not loaded", name);
        goto done;
    }
    s_cinematic_lighting * definition = s_cinematic_lighting::get_modifiable(tag_index);
    definition->sampled_vmf_light_weight = direct;
    definition->sampled_analytical_light_weight = indirect;
    definition->vmf_light_scale = direct_specular;
    definition->analytical_light_scale = indirect_specular;

    s_cinematic_scene * source = global_cinematic_scene_try_and_get();
    if (!source)
    {
        generate_event(_event_error, "cinematic_lighting: could not get cinematic scene");
        goto done;
    }
    long current = cinematic_get_shot_index();
    if (VALID_INDEX(current, source->shots.count))
    {
        cinematic_lights_initialize_for_shot(current);
    }
done:
    return;
}

