/* ---------- headers */

#include "blamlib\space_fighter_camera.h"

#include "omaha\camera\director.h"
#include "omaha\camera\following_camera.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\screen_effect.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_models.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\unit_trick_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_utilities.h"
#include "omaha\units\vehicles.h"

#include <math.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

const float k_cosine45 = k_one_over_root2;
static float k_space_fighter_camera_velocity_spring_constant = 100.0f;

/* ---------- public code */

c_space_fighter_camera::c_space_fighter_camera(void) :
    c_camera()
{
}

e_camera_mode c_space_fighter_camera::get_type(void) const
{
    return _camera_mode_space_fighter;
}

e_director_perspective c_space_fighter_camera::get_perspective(void) const
{
    return _director_perspective_third_person;
}

bool c_space_fighter_camera::should_draw_reticule(void) const
{
    return true;
}

c_space_fighter_camera::c_space_fighter_camera(long object_index) :
    c_camera()
{
    m_velocity_offset = *global_zero_vector3d;
    m_velocity_offset_velocity = *global_zero_vector3d;
    m_acceleration_offset = *global_zero_vector3d;
    m_acceleration_offset_velocity = *global_zero_vector3d;
    m_speed = 0.0f;
    m_speed_velocity = 0.0f;
    set_target(object_index);
}

void c_space_fighter_camera::update(e_output_user_index user_index, float dt, s_observer_command * out_result)
{
    s_unit_camera_info target_camera_info;
    unit_get_camera_info(get_target(), &target_camera_info);

    long target_object_index = target_camera_info.object_index;
    vehicle_datum * vehicle_data = vehicle_get(target_object_index);
    unit_definition const * unit_definition_ptr = unit_definition_get(vehicle_data->definition_index);
    unit_seat const * seat = static_cast<unit_seat const *>(
        tag_block_get_element_with_size(&unit_definition_ptr->unit.seats, target_camera_info.seat_index, sizeof(unit_seat)));

    object_marker marker_info;
    if (object_get_markers_by_string_id(target_object_index, seat->camera.camera_marker_name, &marker_info, 1) == 1)
    {
        if (vehicle_is_running_animated_trick(target_object_index))
        {
            s_unit_trick_definition const * trick_definition = vehicle_get_current_trick_definition(target_camera_info.object_index);
            real_matrix4x3 inverse_matrix;
            matrix4x3_inverse(object_get_node_matrix(target_camera_info.object_index, 0), &inverse_matrix);

            real_matrix4x3 marker_transform;
            matrix4x3_multiply(&inverse_matrix, &marker_info.matrix, &marker_transform);

            real_matrix4x3 trick_desired_transform;
            vehicle_data->type_component.get_trick_desired_transform(target_object_index, &trick_desired_transform);
            matrix4x3_multiply(&trick_desired_transform, &marker_transform, &marker_transform);

            if (!m_in_trick)
            {
                vector_from_points3d(&marker_info.matrix.position, &marker_transform.position, &m_trick_offset);
                matrix4x3_inverse_transform_vector(&marker_transform, &m_trick_offset, &m_trick_offset);
            }
            m_in_trick = true;

            vector3d trick_world_offset;
            matrix4x3_transform_vector(&marker_transform, &m_trick_offset, &trick_world_offset);
            point_from_line3d(&marker_transform.position, &trick_world_offset, -1.0f, &marker_transform.position);

            long remaining_ticks = vehicle_data->type_component.get_trick_ticks_left(target_object_index);
            float exit_blend = normalize_and_clamp_linear(0.0f, trick_definition->trick_exit_displacement_reference, magnitude3d(&trick_world_offset), true);

            out_result->timer = trick_definition->camera_interpolation_time;
            if (remaining_ticks < game_seconds_to_ticks_round(trick_definition->trick_exit_time))
            {
                out_result->timer = interpolate_linear(
                    trick_definition->trick_exit_camera_interpolation_time_min,
                    trick_definition->trick_exit_camera_interpolation_time_max,
                    exit_blend);
            }

            point_from_line3d(&marker_transform.position, &vehicle_data->linear_velocity, game_tick_length(), &marker_transform.position);
            following_camera_at_point(target_object_index, &marker_transform.position, &marker_transform.forward, &marker_transform.up, out_result);
        }
        else
        {
            vector3d vehicle_forward = reinterpret_cast<unit_datum const *>(vehicle_data)->camera_desired_aiming_vector;
            vector3d vehicle_up;
            generate_up_vector3d(&vehicle_forward, &vehicle_up);
            rotate_vector_about_axis(&vehicle_up, &vehicle_forward, sine(reinterpret_cast<unit_datum const *>(vehicle_data)->camera_roll), cosine(reinterpret_cast<unit_datum const *>(vehicle_data)->camera_roll));

            s_observer_command working_command;
            following_camera_at_point(target_object_index, &marker_info.matrix.position, &vehicle_forward, &vehicle_up, &working_command);

            bool is_sync_client = game_simulation_get() == _game_simulation_synchronous_client;

            if (target_camera_info.camera->acceleration.count > 0)
            {
                matrix3x3 vehicle_basis;
                matrix3x3_from_forward_and_up(&vehicle_basis, &vehicle_forward, &vehicle_up);

                vector3d angular_vel_local;
                matrix3x3_inverse_transform_vector(&vehicle_basis, &reinterpret_cast<unit_datum const *>(vehicle_data)->angular_velocity, &angular_vel_local);

                if (is_sync_client)
                {
                    float vel_mag = magnitude3d(&angular_vel_local);
                    bool is_zero_velocity = vel_mag < 0.01f;
                    if (!is_zero_velocity)
                    {
                        vector3d offset_delta;
                        subtract_vector3d(&angular_vel_local, &m_velocity_offset, &offset_delta);
                        float diff_length = normalize3d_with_default(&offset_delta, global_zero_vector3d);
                        float threshold = 1.3f;
                        if (diff_length < threshold)
                        {
                            float spring_constant = 100.0f;
                            float crit_damping = 2.0f * sqrtf(spring_constant);
                            update_spring_system(&m_speed, &m_speed_velocity, diff_length, spring_constant, crit_damping, dt);
                        }
                        point_from_line3d(reinterpret_cast<real_point3d const *>(&m_velocity_offset), &offset_delta, m_speed, reinterpret_cast<real_point3d *>(&angular_vel_local));
                    }
                    else
                    {
                        angular_vel_local = m_velocity_offset;
                    }
                }

                {
                float angular_damping = 2.0f * sqrtf(k_space_fighter_camera_velocity_spring_constant);
                update_spring_system3d(
                    &m_velocity_offset,
                    &m_velocity_offset_velocity,
                    &angular_vel_local,
                    k_space_fighter_camera_velocity_spring_constant,
                    angular_damping,
                    dt);
                }

                vector3d acceleration_offset;
                space_fighter_camera_compute_acceleration(
                    &acceleration_offset,
                    &vehicle_forward,
                    &vehicle_up,
                    &m_velocity_offset,
                    &vehicle_data->linear_velocity,
                    target_camera_info.object_index,
                    static_cast<s_unit_camera_acceleration const *>(
                        tag_block_get_element_with_size(&target_camera_info.camera->acceleration, 0, sizeof(s_unit_camera_acceleration))));

                if (is_sync_client)
                {
                    float k_accel = 100.0f;
                    float disp_damping = 2.0f * sqrtf(k_accel);
                    update_spring_system3d(&m_acceleration_offset, &m_acceleration_offset_velocity, &acceleration_offset, k_accel, disp_damping, dt);
                }
                else
                {
                    m_acceleration_offset = acceleration_offset;
                }

                point_from_line3d(&working_command.focus_position, &m_acceleration_offset, 1.0f, &working_command.focus_position);
            }

            observer_apply_focus_offset(&working_command.focus_position, &working_command.focus_offset, &working_command.forward, &working_command.up);

            real_matrix4x3 camera_frame;
            matrix4x3_from_point_and_vectors(&camera_frame, &working_command.focus_position, &vehicle_forward, &vehicle_up);
            point_from_line3d(&camera_frame.position, &camera_frame.forward, -working_command.focus_distance, &camera_frame.position);

            matrix3x3 camera_basis;
            real_point3d body_com;
            real_point3d center_local;
            real_point3d observer_position;
            object_get_center_of_mass(target_object_index, &body_com);
            matrix4x3_inverse_transform_point(&camera_frame, &body_com, &center_local);
            {
                euler_angles3d aim_angles = *player_control_get_facing_angles(user_index);
                player_control_get_aiming_vector(user_index, &camera_basis.forward);
                generate_up_vector3d(&camera_basis.forward, &camera_basis.up);
                rotate_vector_about_axis(&camera_basis.up, &camera_basis.forward, sine(aim_angles.roll), cosine(aim_angles.roll));
                cross_product3d(&camera_basis.up, &camera_basis.forward, &camera_basis.left);
                vector3d com_world_offset;
                matrix3x3_transform_vector(&camera_basis, reinterpret_cast<vector3d const *>(&center_local), &com_world_offset);
                point_from_line3d(&body_com, &com_world_offset, -1.0f, &observer_position);
            }
            following_camera_at_point(target_object_index, &observer_position, &camera_basis.forward, &camera_basis.up, out_result);

            m_in_trick = false;
            m_trick_offset = *global_zero_vector3d;
        }

        SET_FLAG(out_result->flags, _observer_command_variable_up_bit, true);
        SET_FLAG(out_result->flags, _observer_command_valid_bit, true);
    }

    if (target_camera_info.seat_index != NONE)
    {
        out_result->collision_ignore_objects[0] = object_get_ultimate_parent(get_target());
        out_result->collision_ignore_objects_count = 1;
        SET_FLAG(out_result->flags, _observer_command_has_collision_ignore_objects_bit, true);
    }

    if (TEST_BIT(target_camera_info.camera->flags, _unit_camera_only_collides_with_environment_bit))
    {
        SET_FLAG(out_result->flags, _observer_command_ignore_obstructions_bit, true);
    }
}

void c_space_fighter_camera::assemble_screen_effects(c_global_screen_effect_state * state)
{
    if (m_object_index != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(m_object_index)))
    {
        bool assembled = unit_assemble_screen_effects(m_object_index, state);
        if (assembled)
        {
            s_unit_camera_info camera_info;
            unit_get_camera_info(m_object_index, &camera_info);
            if (camera_info.camera->tracks.count > 0)
            {
                long desired_track = unit_desires_tight_camera_track(m_object_index) ? 1 : 0;
                s_unit_camera_track const * track = camera_info.camera->tracks.count > 0
                    ? static_cast<s_unit_camera_track const *>(
                        tag_block_get_element_with_size(
                            &camera_info.camera->tracks,
                            desired_track > camera_info.camera->tracks.count - 1 ? camera_info.camera->tracks.count - 1 : desired_track,
                            sizeof(s_unit_camera_track)))
                    : NULL;
                if (track != NULL && track->screen_effect.index != NONE)
                {
                    state->add_screen_effect(track->screen_effect.index, 0.0f);
                }
            }
        }
    }
}

void space_fighter_camera_compute_acceleration(
    vector3d * out_displacement,
    vector3d const * forward,
    vector3d const * up,
    vector3d const * angular_velocity,
    vector3d const * linear_velocity,
    long object_index,
    s_unit_camera_acceleration const * acceleration)
{
    vector3d accel_displacement = *global_zero_vector3d;
    real_matrix4x3 rotation_frame;
    unit_datum const * vehicle = static_cast<unit_datum const *>(object_get_and_verify_type(object_index, _object_type_mask_unit));
    matrix4x3_rotation_from_nonaxial_vectors(&rotation_frame, forward, up);
    vector3d fwd_local;
    matrix4x3_inverse_transform_vector(&rotation_frame, forward, &fwd_local);
    vector3d velocity_local;
    matrix4x3_inverse_transform_vector(&rotation_frame, linear_velocity, &velocity_local);

    for (long axis = 0; axis < 3; axis++)
    {
        s_unit_camera_acceleration_displacement_function const * function =
            &reinterpret_cast<s_unit_camera_acceleration_displacement_function const *>(acceleration->data_04)[axis];
        float func_input = 0.0f;
        switch (function->input_variable)
        {
        case 0:
            func_input = velocity_local.n[axis];
            break;
        case 1:
            func_input = vehicle->seat_acceleration.n[axis];
            break;
        case 2:
            func_input = angular_velocity->k * k_radians_to_degrees;
            break;
        case 3:
            func_input = angular_velocity->j * k_radians_to_degrees;
            break;
        case 4:
            func_input = angular_velocity->i * k_radians_to_degrees;
            break;
        }

        if (function->maximum_value > k_real_epsilon)
        {
            float inline_scale = function->camera_scale_axial;
            float scale_perp = function->camera_scale_perpendicular;
            float offset_value = 0.0f;
            float ratio = (func_input + function->maximum_value) / (2.0f * function->maximum_value);
            float sign = (axis == 1) ? 1.0f : -1.0f;
            ratio = (ratio > 0.0f ? ratio : 0.0f) < 1.0f
                ? (ratio > 0.0f ? ratio : 0.0f)
                : 1.0f;
            offset_value = sign * reinterpret_cast<c_function_definition const *>(&function->mapping)->evaluate_scalar(ratio, 0.0f);
            if (inline_scale != 0.0f || scale_perp != 0.0f)
            {
                float dot_threshold = k_cosine45;
                float axial_dot = fwd_local.n[axis];
                float mix = (axial_dot - dot_threshold) / (1.0f - dot_threshold) < 0.0f
                    ? 0.0f
                    : (axial_dot - dot_threshold) / (1.0f - dot_threshold);
                float applied_scale = scale_perp + mix * (inline_scale - scale_perp);
                offset_value *= applied_scale;
            }
            accel_displacement.n[axis] = offset_value;
        }
    }

    matrix4x3_transform_vector(&rotation_frame, &accel_displacement, out_displacement);
}

/* ---------- private code */
