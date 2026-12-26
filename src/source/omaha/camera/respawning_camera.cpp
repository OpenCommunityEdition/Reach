/* ---------- headers */

#include "omaha\camera\respawning_camera.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\camera_track_definitions.h"
#include "omaha\camera\director.h"
#include "omaha\camera\observer.h"
#include "omaha\saved_games\saved_film.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_coop_spawning.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_models.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\respawning_camera.cpp"

/* ---------- constants */

float const k_respawning_camera_angular_scale = 0.75f;
float const k_respawning_camera_angular_damping = 0.1f;

/* ---------- prototypes */

extern float pow(float base, float exponent);
extern float arcsine(float value);
extern void make_valid_real_euler_angles2d(euler_angles2d * angles);
extern void quaternion_transform_point(real32_quaternion const * rotation, real_point3d const * point, real_point3d * result);
extern void uniform_cubic_spline_vector3d(vector3d * result, vector3d const * a, vector3d const * b, vector3d const * c, vector3d const * d, float start, float step, float t);
extern void object_get_interpolated_version_of_world_space_position(long object_index, real_point3d const * position, real_point3d * result);
extern e_controller_index controller_index_from_output_user_index(e_output_user_index user_index);
extern void input_abstraction_get_player_look_angular_velocity(e_controller_index controller_index, euler_angles2d * out_velocity);
extern bool mover_has_variable_camera_up(long object_index);
extern float saved_film_manager_get_playback_game_speed(void);

float respawning_camera_get_distance(long object_index);
void respawning_camera_position_deterministic(long object_index, real_point3d * position, vector3d * acceleration_offset,
    vector3d * focus_offset, vector3d * forward, vector3d * up, float * distance);
void camera_track_splut(s_unit_camera const * camera, float t, vector3d * forward, vector3d * offset, bool tight);
float compute_t_from_pitch(s_unit_camera const * camera, float pitch, bool tight);
void respawning_camera_update_acceleration(vector3d * offset, vector3d const * forward, vector3d const * velocity,
    s_unit_camera_acceleration const * acceleration);

/* ---------- public code */

c_respawning_camera::c_respawning_camera(void) :
    c_camera()
{
}

e_camera_mode c_respawning_camera::get_type(void) const
{
    return _camera_mode_respawning;
}

e_director_perspective c_respawning_camera::get_perspective(void) const
{
    return _director_perspective_third_person;
}

c_respawning_camera::c_respawning_camera(long object_index) :
    c_camera()
{
    set_target(object_index);
}

void c_respawning_camera::update(e_output_user_index user_index, float dt, s_observer_command * result)
{
    assert_tag_debug_untracked_jul_11_2011(120, result);

    if (m_object_index == NONE)
    {
        generate_event(_event_error, "camera: respawning: target for respawn cam is NONE!");
    }
    else if (!TEST_BIT(_object_type_mask_unit, object_get_type(m_object_index)))
    {
        real_point3d target_position;
        float bounding_radius;
        vector3d forward;
        vector3d up;
        object_get_bounding_sphere(m_object_index, &target_position, &bounding_radius);
        object_get_interpolated_version_of_world_space_position(m_object_index, &target_position, &result->focus_position);
        object_get_velocities(m_object_index, &result->focus_velocity, NULL);
        object_get_orientation(m_object_index, &forward, &up);
        result->focus_position.z += 0.25;
        result->focus_distance = m_distance;
        result->timer = 0.0f;
        result->horizontal_field_of_view = observer_suggested_field_of_view();
        result->flags = FLAG(_observer_command_valid_bit);

        s_game_input_state * controller_input;
        e_controller_index controller_index = controller_index_from_output_user_index(user_index);
        if (controller_index != -1 && !camera_input_inhibited(controller_index))
        {
            input_abstraction_get_input_state(controller_index, &controller_input);
            euler_angles2d look_velocity;
            input_abstraction_get_player_look_angular_velocity(controller_index, &look_velocity);
            float boost = pow(g_camera_globals.flying_camera_maximum_boost_speed,
                controller_input->abstract_gamepad_buttons[_button_jump].down_amount());
            if (!game_is_playback())
            {
                m_orientation.yaw += dt * controller_input->yaw * look_velocity.yaw;
                if (m_distance != 0.0f)
                {
                    float maximum_yaw_delta = k_quarter_circle;
                    float delta = boost * dt * controller_input->strafe * g_camera_globals.camera_side_scale / m_distance;
                    m_orientation.yaw -= PIN(delta, -maximum_yaw_delta, maximum_yaw_delta);
                }
                m_orientation.pitch += dt * controller_input->pitch * look_velocity.pitch;
                make_valid_real_euler_angles2d(&m_orientation);
            }
            else if (c_coop_spawning::rotation_allowed_on_object())
            {
                m_orientation.yaw += dt * controller_input->yaw * look_velocity.yaw;
                m_orientation.pitch += dt * controller_input->pitch * look_velocity.pitch;
                make_valid_real_euler_angles2d(&m_orientation);
            }
        }

        m_orientation.pitch = PIN(m_orientation.pitch, -g_camera_globals.orbiting_camera_maximum_elevation,
            -g_camera_globals.orbiting_camera_minimum_elevation);
        m_distance = respawning_camera_get_distance(m_object_index);
        make_valid_real_euler_angles2d(&m_orientation);
        vector3d_from_euler_angles2d(&result->forward, &m_orientation);
        generate_up_vector3d(&result->forward, &result->up);

        result->collision_ignore_objects[0] = object_get_ultimate_parent(m_object_index);
        result->collision_ignore_objects_count = 1;
        SET_FLAG(result->flags, _observer_command_has_collision_ignore_objects_bit, true);
        object_get_center_of_mass(object_get_ultimate_parent(m_object_index), &result->safe_position);
        SET_FLAG(result->flags, _observer_command_has_safe_position_bit, true);
        observer_validate_camera_command(result);
    }
    else
    {
        vector3d offset;
        respawning_camera_position_deterministic(m_object_index, &result->focus_position, &offset, &result->focus_offset,
            &result->forward, &result->up, &result->focus_distance);
        s_unit_camera_info camera_info;
        unit_get_camera_info(m_object_index, &camera_info);

        {
            euler_angles2d angles;
            euler_angles2d angle_delta;
            euler_angles2d acceleration;
            euler_angles2d_from_vector3d(&angles, &result->forward);
            angle_delta.pitch = angles.pitch - m_orientation.pitch;
            angle_delta.yaw = angles.yaw - m_orientation.yaw;
            make_valid_real_euler_angles2d(&angle_delta);

            if (angle_delta.yaw >= k_half_circle)
                angle_delta.yaw -= k_full_circle;
            if (angle_delta.pitch >= k_half_circle)
                angle_delta.pitch -= k_full_circle;
            angle_delta.yaw *= k_respawning_camera_angular_scale;
            angle_delta.pitch *= k_respawning_camera_angular_scale;
            acceleration.pitch = (angle_delta.pitch - m_angular_velocity.pitch) * k_respawning_camera_angular_damping;
            acceleration.yaw = (angle_delta.yaw - m_angular_velocity.yaw) * k_respawning_camera_angular_damping;
            m_orientation.pitch += m_angular_velocity.pitch + acceleration.pitch / 2.0;
            m_orientation.yaw += m_angular_velocity.yaw + acceleration.yaw / 2.0;
            m_angular_velocity.pitch += m_angular_velocity.pitch;
            m_angular_velocity.yaw += m_angular_velocity.yaw;
            make_valid_real_euler_angles2d(&m_orientation);
            vector3d_from_euler_angles2d(&result->forward, &m_orientation);
            normalize3d(&result->forward);
            generate_up_vector3d(&result->forward, &result->up);
        }

        result->horizontal_field_of_view = observer_suggested_field_of_view();

        if (camera_info.camera->field_of_view > 0.0f)
        {
            result->horizontal_field_of_view = camera_info.camera->field_of_view;
        }
        else if (m_object_index != camera_info.object_index)
        {
            unit_definition const * definition = unit_definition_get(unit_get(m_object_index)->definition_index);
            if (definition->unit.camera_field_of_view > 0.0f)
                result->horizontal_field_of_view = definition->unit.camera_field_of_view;
        }

        {
            vector3d delta;
            subtract_vectors3d(&offset, &m_acceleration_offset, &delta);
            if (camera_info.object_index != NONE)
            {
                if (!m_first_update && camera_info.camera && camera_info.camera->acceleration.count)
                {
                    s_unit_camera_acceleration const * settings = static_cast<s_unit_camera_acceleration const *>(
                        tag_block_get_element_with_size(&camera_info.camera->acceleration, 0, sizeof(s_unit_camera_acceleration)));
                    float maximum_delta = settings->maximum_velocity * game_tick_length();
                    if (maximum_delta > 0.0f && limit3d(&delta, maximum_delta))
                        point_from_line3d(reinterpret_cast<real_point3d const *>(&m_acceleration_offset), &delta,
                            1.0f, reinterpret_cast<real_point3d *>(&offset));
                }

                m_first_update = false;
                m_acceleration_offset = offset;
                point_from_line3d(&result->focus_position, &offset, 1.0f, &result->focus_position);
            }
        }

        if (camera_info.object_index != m_last_object_index || camera_info.seat_index != m_last_seat_index)
            result->timer = FLOOR(result->timer, 0.5f);
        m_last_seat_index = camera_info.seat_index;
        m_last_object_index = camera_info.object_index;

        if (m_last_seat_index != NONE)
        {
            result->collision_ignore_objects[0] = object_get_ultimate_parent(m_object_index);
            result->collision_ignore_objects_count = 1;
            SET_FLAG(result->flags, _observer_command_has_collision_ignore_objects_bit, true);
        }

        if (camera_info.object_index != NONE)
        {
            object_get_center_of_mass(object_get_ultimate_parent(camera_info.object_index), &result->safe_position);
            SET_FLAG(result->flags, _observer_command_has_safe_position_bit, true);

            if (game_is_playback() && game_is_multiplayer() && saved_film_manager_get_playback_game_speed() == 1.0f
                && m_object_index != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(m_object_index))
                && !c_saved_film_director::unit_is_film_recorder(m_object_index))
            {
                result->timer += 0.05f;
                result->parameter_timers[_observer_orientation] = 0.05f;
                result->parameter_flags[_observer_orientation] = 1;
            }

            if (TEST_BIT(camera_info.camera->flags, _unit_camera_only_collides_with_environment_bit))
                SET_FLAG(result->flags, _observer_command_ignore_obstructions_bit, true);
        }

        SET_FLAG(result->flags, _observer_command_valid_bit, true);
        object_get_velocities(camera_info.object_index, &result->focus_velocity, NULL);
        observer_validate_camera_command(result);
    }
}

float respawning_camera_get_distance(long object_index)
{
    float distance_scale = 1.0f;
    float minimum_distance = g_camera_globals.orbiting_camera_minimum_distance;

    {
        long parent_object_index = object_get_ultimate_parent(object_index);
        real_point3d target_point;
        float radius;
        object_get_bounding_sphere(parent_object_index, &target_point, &radius);
        switch (object_get_type(parent_object_index))
        {
        case _object_type_vehicle:
            distance_scale = MAX(radius * 1.5f, 1.0f);
            break;
        }

        minimum_distance = MAX(minimum_distance * distance_scale, radius * 1.1f);
    }
    return minimum_distance;
}

void c_respawning_camera::set_target(long object_index)
{
    c_camera::set_target(object_index);
    m_look_enabled = false;
    m_movement_enabled = false;
    m_zoom_enabled = false;
    m_transition_ticks = 0;
    m_last_object_index = m_object_index;
    m_last_seat_index = NONE;
    m_orientation.pitch = 0.0f;
    m_orientation.yaw = 0.0f;
    m_angular_velocity.pitch = 0.0f;
    m_angular_velocity.yaw = 0.0f;
    m_distance_scale = 1.0f;
    m_has_acceleration = false;
    m_acceleration_offset = *global_zero_vector3d;
    m_first_update = true;
    m_distance = 0.0f;
    m_object_index = object_index;

    if (object_index != NONE)
    {
        vector3d forward;
        object_get_orientation_interpolated(object_index, &forward, NULL);
        euler_angles2d_from_vector3d(&m_orientation, &forward);
    }
}

void respawning_camera_position_deterministic(long object_index, real_point3d * position, vector3d * acceleration_offset,
    vector3d * focus_offset, vector3d * forward, vector3d * up, float * distance)
{
    s_unit_camera_info camera_info;
    *acceleration_offset = *global_zero_vector3d;
    if (object_index == NONE)
    {
        generate_event(_event_error, "camera: respawning: attempt to get deterministic position while target is NONE!");
    }
    else if (!TEST_BIT(_object_type_mask_unit, object_get_type(object_index)))
    {
        object_get_origin(object_index, position);
        *focus_offset = *global_zero_vector3d;
        object_get_orientation(object_index, forward, up);
        *distance = 0.0f;
    }
    else
    {
        unit_datum const * unit = unit_get(object_index);
        vector3d view_forward;
        vector3d offset;
        unit_get_camera_info(object_index, &camera_info);
        *position = camera_info.position;
        *forward = unit->unit.desired_aiming_vector;

        if (camera_info.camera->tracks.count == 0)
        {
            object_marker marker;
            object_get_markers_by_string_id(camera_info.object_index, camera_info.camera->camera_marker_name, &marker, 1);
            *position = marker.matrix.position;
            *forward = marker.matrix.forward;
            *focus_offset = *global_zero_vector3d;
            *distance = 0.0f;
        }
        else
        {
            bool tight = unit_desires_tight_camera_track(object_index);
            float pitch = arcsine(forward->k);
            float t = compute_t_from_pitch(camera_info.camera, pitch, tight);
            camera_track_splut(camera_info.camera, t, &view_forward, &offset, tight);
            *distance = magnitude3d(&offset);
            focus_offset->i = offset.i + cosine(pitch) * *distance;
            focus_offset->j = -offset.j;
            focus_offset->k = offset.k + sine(pitch) * *distance;
        }

        generate_up_vector3d(forward, up);
        *acceleration_offset = *global_zero_vector3d;
        if (camera_info.object_index != NONE && camera_info.camera && camera_info.camera->acceleration.count)
        {
            vector3d velocity;
            object_get_velocities(object_index, &velocity, NULL);
            respawning_camera_update_acceleration(acceleration_offset, forward, &velocity,
                static_cast<s_unit_camera_acceleration const *>(tag_block_get_element_with_size(
                    &camera_info.camera->acceleration, 0, sizeof(s_unit_camera_acceleration))));
        }

        if (mover_has_variable_camera_up(camera_info.object_index))
        {
            vector3d object_forward;
            vector3d up_vector;
            vector3d camera_left;
            object_get_orientation(camera_info.object_index, &object_forward, &up_vector);
            cross_product3d(&up_vector, forward, &camera_left);
            cross_product3d(forward, &camera_left, up);
            normalize3d(up);
        }
    }

    if (position->x < -1000.0 || focus_offset->i < -1000.0 || focus_offset->i > 1000.0)
    {
        generate_event(_event_error, "camera: respawning: Bogus x position value");
    }
}

void respawning_camera_deterministic(long object_index, real_point3d * position, vector3d * forward)
{
    real_point3d focus_position;
    vector3d offset;
    vector3d focus_offset;
    vector3d up;
    float focus_distance;
    respawning_camera_position_deterministic(object_index, &focus_position, &offset, &focus_offset, forward, &up, &focus_distance);
    point_from_line3d(&focus_position, &offset, 1.0f, &focus_position);
    observer_apply_focus_offset(&focus_position, &focus_offset, forward, NULL);
    point_from_line3d(&focus_position, forward, -focus_distance, position);
}

void camera_track_splut(s_unit_camera const * camera, float t, vector3d * forward, vector3d * offset, bool tight)
{
    s_unit_camera_track const * track;
    {
        long camera_track_index = tight ? 1 : 0;
        track = camera->tracks.count
            ? static_cast<s_unit_camera_track const *>(tag_block_get_element_with_size(&camera->tracks,
                CEILING(camera_track_index, camera->tracks.count - 1), sizeof(s_unit_camera_track)))
            : NULL;
    }
    long definition_index = track && track->track.index != NONE ? track->track.index :
        static_cast<s_game_globals_camera const *>(tag_block_get_element_with_size(
            &scenario_get_game_globals()->camera, 0, sizeof(s_game_globals_camera)))->default_camera_track.index;
    s_camera_track_definition const * camera_track = static_cast<s_camera_track_definition const *>(tag_get('trak', definition_index));

    if (camera_track && camera_track->control_points.count >= 4)
    {
        short segment_index = static_cast<short>(t * (camera_track->control_points.count - 1));
        short index = segment_index;
        float step = 1.0f / (camera_track->control_points.count - 1);
        while (index > 0 && (index + 4 > camera_track->control_points.count || index > segment_index - 1))
            --index;

        if (forward)
        {
            vector3d directions[4];
            for (long i = 0; i < 4; ++i)
            {
                real32_quaternion rotation = static_cast<s_camera_track_control_point const *>(tag_block_get_element_with_size(
                    &camera_track->control_points, index + i, sizeof(s_camera_track_control_point)))->orientation;
                real_point3d point = { 1.0f, 0.0f, 0.0f };
                quaternion_transform_point(&rotation, &point, reinterpret_cast<real_point3d *>(&directions[i]));
            }
            uniform_cubic_spline_vector3d(forward, &directions[0], &directions[1], &directions[2], &directions[3],
                index * step, step, t);
        }
        if (offset)
        {
            uniform_cubic_spline_vector3d(offset,
                &static_cast<s_camera_track_control_point const *>(tag_block_get_element_with_size(&camera_track->control_points, index, sizeof(s_camera_track_control_point)))->position,
                &static_cast<s_camera_track_control_point const *>(tag_block_get_element_with_size(&camera_track->control_points, index + 1, sizeof(s_camera_track_control_point)))->position,
                &static_cast<s_camera_track_control_point const *>(tag_block_get_element_with_size(&camera_track->control_points, index + 2, sizeof(s_camera_track_control_point)))->position,
                &static_cast<s_camera_track_control_point const *>(tag_block_get_element_with_size(&camera_track->control_points, index + 3, sizeof(s_camera_track_control_point)))->position,
                index * step, step, t);
        }
    }
    else
    {
        generate_event(_event_warning, "invalid camera track");
        if (forward)
            *forward = *global_forward3d;
        if (offset)
            *offset = *global_zero_vector3d;
    }
}

float compute_t_from_pitch(s_unit_camera const * camera, float pitch, bool tight)
{
    float t_min = 0.0f;
    float t_end = 1.0f;
    float tolerance = 0.0001f;
    float midpoint;
    while (t_end - t_min > tolerance)
    {
        vector3d track_forward;
        euler_angles2d track_angles;
        midpoint = (t_end + t_min) / 2.0f;
        camera_track_splut(camera, midpoint, &track_forward, NULL, tight);
        euler_angles2d_from_vector3d(&track_angles, &track_forward);
        if (track_angles.pitch < pitch)
            t_min = midpoint;
        else
            t_end = midpoint;
    }

    return midpoint;
}

void respawning_camera_update_acceleration(vector3d * offset, vector3d const * forward, vector3d const * velocity,
    s_unit_camera_acceleration const * acceleration)
{
    // The tag-debug implementation leaves the input offset unchanged.
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
