#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\character_physics_mode_sentinel.cpp"

/* ---------- headers */

#include "omaha\physics\character_physics_mode_sentinel.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\animation.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\character_physics.h"
#include "omaha\physics\havok_component.h"
#include "omaha\render\render_debug.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

#define MAXIMUM_SENTINEL_VELOCITY 15.0f

static float const k_sentinel_physics_lag_threshold = 0.1f;

/* ---------- definitions */

#define object_get(object_index) static_cast<object_datum *>(object_get_and_verify_type((object_index), NONE))

/* ---------- prototypes */

/* ---------- globals */

bool g_sentinel_mode_render_debug = false;

/* ---------- public code */

void c_character_physics_mode_sentinel_datum::initialize(bool climbing, real_point3d const * sentinel_physics_position)
{
    assert_tag_debug_untracked_jul_11_2011(34, sentinel_physics_position!=NULL);

    m_initialized = true;
    m_accumulated_sentinel_physics_translation = *global_zero_vector3d;
    m_sentinel_physics_position = *sentinel_physics_position;
    m_last_animation_position = *sentinel_physics_position;
    m_accumulated_sentinel_physics_translation_flag = false;
    m_sentinel_velocity = *global_zero_vector3d;
    m_climbing = climbing;
    m_animation_id.clear();
}

void c_character_physics_mode_sentinel_datum::set_sentinel_physics_position(real_point3d const * position)
{
    assert_tag_debug_untracked_jul_11_2011(51, position!=NULL);
    assert_tag_debug_untracked_jul_11_2011(52, m_initialized);

    m_sentinel_physics_position = *position;
}

void c_character_physics_mode_sentinel_datum::dispose(long object_index)
{
    object_datum const * object = object_get(object_index);

    if (object->object.havok_component_index != NONE)
    {
        real_matrix4x3 transform;
        c_havok_component const * havok_component = get_havok_component(object->object.havok_component_index);
        havok_component->calculate_object_transform(&transform);

        assert_tag_debug_untracked_jul_11_2011(68, object_get(object_index)->object.parent_object_index==NONE);
        if (object_get(object_index)->object.parent_object_index == NONE)
        {
            object_set_position(object_index, &transform.origin, NULL, NULL, NULL);
        }
    }

    if (object->object.havok_component_index != NONE)
    {
        c_havok_component * havok_component = get_havok_component(object->object.havok_component_index);
        float sentinel_velocity_magnitude = normalize3d(&m_sentinel_velocity);
        if (sentinel_velocity_magnitude > 1.0f)
        {
            vector3d linear_velocity;
            havok_component->get_rigid_body_linear_velocity(0, &linear_velocity);

            float dot_control_velocity = dot_product3d(&linear_velocity, &m_sentinel_velocity);
            if (dot_control_velocity > 1.0f)
            {
                vector3d translational_velocity;
                vector3d new_velocity;

                scale_vector3d(&m_sentinel_velocity, dot_control_velocity > sentinel_velocity_magnitude - 1.0f ? sentinel_velocity_magnitude - 1.0f : dot_control_velocity, &translational_velocity);
                subtract_vectors3d(&linear_velocity, &translational_velocity, &new_velocity);
                havok_component->set_rigid_body_linear_velocity(0, &new_velocity);
            }
        }
    }

    m_initialized = false;
}

void c_character_physics_mode_sentinel_datum::update(s_character_physics_update_output_datum * physics_output, s_character_physics_update_input_datum const * physics_input)
{
    update_origin(physics_output, physics_input);

    if (!TEST_BIT(physics_output->flags, s_character_physics_update_output_datum::_mode_failed_bit))
    {
        real_point3d end_position = physics_input->sentinel.animation_position;
        vector3d desired_movement;
        vector3d required_velocity;

        vector_from_points3d(&physics_input->sentinel.position, &end_position, &desired_movement);
        scale_vector3d(&desired_movement, static_cast<float>(game_tick_rate()), &required_velocity);

        bool different_animation = m_animation_id != physics_input->sentinel.animation_id;
        bool velocity_below_maximum = magnitude_squared3d(&required_velocity) < MAXIMUM_SENTINEL_VELOCITY * MAXIMUM_SENTINEL_VELOCITY;

        if (g_sentinel_mode_render_debug)
        {
            c_render_debug_duration_scoper duration_scoper(0.1f);
            render_debug_vector(true, &physics_input->sentinel.position, &desired_movement, 1.0f, global_real_argb_darkgreen);
        }

        if (velocity_below_maximum || different_animation)
        {
            physics_output->new_velocity = required_velocity;

            if (!velocity_below_maximum)
            {
                long object_index = NONE;
                if (physics_input->havok_component_index != NONE)
                {
                    c_havok_component const * havok_component = get_havok_component(physics_input->havok_component_index);
                    object_index = havok_component->get_object_index();
                }

                long animation_name = NONE;
                if (physics_input->animation_manager->get_active_animation() != NULL)
                {
                    animation_name = physics_input->animation_manager->get_active_animation()->get_name();
                }

                generate_event(
                    _event_error,
                    "physics: Animation %s caused sentinel mode velocity of %4.1f on object 0x%08X (%s). Maximum possible velocity is %2.3f.",
                    animation_name != -1 ? string_id_get_string_const(animation_name) : "unknown",
                    magnitude3d(&required_velocity),
                    object_index,
                    object_describe(object_index),
                    MAXIMUM_SENTINEL_VELOCITY);
            }
        }
        else
        {
            normalize3d(&required_velocity);
            scale_vector3d(&required_velocity, MAXIMUM_SENTINEL_VELOCITY, &physics_output->new_velocity);
        }

        m_last_animation_position = end_position;
        m_sentinel_velocity = physics_input->sentinel.desired_velocity;
        m_animation_id = physics_input->sentinel.animation_id;
    }
}

void c_character_physics_mode_sentinel_datum::move(s_character_physics_move_output_datum * physics_output, s_character_physics_move_input_datum const * physics_input)
{
    m_sentinel_physics_position = physics_input->sentinel.sentinel_physics_position;
}

void c_character_physics_mode_sentinel_datum::update_animation(s_character_physics_update_output_datum * physics_output, s_character_physics_update_input_datum const * physics_input) const
{
    if (is_climbing())
    {
        if (physics_input->throttle.k < 0.0f)
        {
            physics_output->animation_state = s_character_physics_update_output_datum::_state_climb_down;
        }
        else if (physics_input->throttle.k > 0.0f)
        {
            physics_output->animation_state = s_character_physics_update_output_datum::_state_climb_up;
        }
        else
        {
            physics_output->animation_state = s_character_physics_update_output_datum::_state_idle;
        }
    }
}

/* ---------- private code */

bool c_character_physics_mode_sentinel_datum::is_climbing(void) const
{
    return m_climbing;
}

void c_character_physics_mode_sentinel_datum::update_origin(s_character_physics_update_output_datum * physics_output, s_character_physics_update_input_datum const * physics_input)
{
    assert_tag_debug_untracked_jul_11_2011(225, physics_output!=NULL);
    assert_tag_debug_untracked_jul_11_2011(226, physics_input!=NULL);

    if (m_animation_id != physics_input->sentinel.animation_id)
    {
        // the animation just changed, so the last position has no bearing on lag
    }
    else
    {
        float lag_squared = distance_squared3d(&m_last_animation_position, &physics_input->sentinel.position);

        if (g_sentinel_mode_render_debug)
        {
            c_render_debug_duration_scoper duration_scoper(0.1f);
            render_debug_sphere(true, &physics_input->sentinel.animation_position, 0.1f, global_real_argb_cyan);
            render_debug_sphere(true, &physics_input->sentinel.position, 0.1f, global_real_argb_orange);
            render_debug_sphere(true, &m_last_animation_position, 0.11f, global_real_argb_yellow);
            if (lag_squared > k_sentinel_physics_lag_threshold * k_sentinel_physics_lag_threshold)
            {
                render_debug_line(true, &physics_input->sentinel.position, &m_last_animation_position, global_real_argb_white);
            }
        }

        if (lag_squared > k_sentinel_physics_lag_threshold * k_sentinel_physics_lag_threshold && !debug_objects_sentinel_physics_ignore_lag)
        {
            SET_FLAG(physics_output->flags, s_character_physics_update_output_datum::_mode_failed_bit, true);

            long object_index = NONE;
            if (physics_input->havok_component_index != NONE)
            {
                c_havok_component const * havok_component = get_havok_component(physics_input->havok_component_index);
                object_index = havok_component->get_object_index();
            }

            long animation_name = NONE;
            if (physics_input->animation_manager->get_active_animation() != NULL)
            {
                animation_name = physics_input->animation_manager->get_active_animation()->get_name();
            }

            if (object_index != NONE && object_is_running_sync_action(object_index))
            {
                object_datum const * object = object_get(object_index);
                generate_event(
                    _event_warning,
                    "physics:sync_action: object 0x%08X (%s) was kicked out of sync action %s (animation: %s) because pill distance from animation (%f) exceeded lag threshold (%f)",
                    object_index,
                    object_describe(object_index),
                    object->object.sync_action_name != -1 ? string_id_get(object->object.sync_action_name) : "unknown",
                    animation_name != -1 ? string_id_get_string_const(animation_name) : "unknown",
                    sqrt(lag_squared),
                    k_sentinel_physics_lag_threshold);
            }
        }
    }

    if (m_accumulated_sentinel_physics_translation_flag)
    {
        point_from_line3d(&physics_input->position, &m_accumulated_sentinel_physics_translation, 1.0f, &physics_output->sentinel.translated_origin);
        physics_output->sentinel.is_origin_translated_flag = true;
        m_accumulated_sentinel_physics_translation_flag = false;
    }
}

/* ---------- public code */

void c_character_physics_mode_sentinel_datum::snap_facing(vector3d * forward, vector3d * up, s_character_physics_update_input_datum const * physics_input)
{
}

void c_character_physics_mode_sentinel_datum::set_accumulated_sentinel_physics_translation(vector3d const * translation)
{
    assert_tag_debug_untracked_jul_11_2011(315, translation!=NULL);

    m_accumulated_sentinel_physics_translation_flag = true;
    m_accumulated_sentinel_physics_translation = *translation;
}

real_point3d const * c_character_physics_mode_sentinel_datum::get_sentinel_physics_position(void) const
{
    return &m_sentinel_physics_position;
}
