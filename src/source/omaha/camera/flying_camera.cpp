/* ---------- headers */

#include "omaha\camera\flying_camera.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\camera\camera.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\director.h"
#include "omaha\camera\editor_director.h"
#include "omaha\camera\following_camera.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\input\input.h"
#include "omaha\input\input_xenon.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\math\periodic_functions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\object_types.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collision_features.h"
#include "omaha\physics\collisions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\flying_camera.cpp"

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static real_point3d x_position;
static euler_angles2d x_orientation;

/* ---------- public code */

c_flying_camera::c_flying_camera(void)
{
}

c_flying_camera::c_flying_camera(e_output_user_index output_user_index)
{
    s_observer_result const * camera = observer_try_and_get_camera(output_user_index);
    if (camera == NULL)
    {
        m_position = x_position;
        m_orientation = x_orientation;
    }
    else
    {
        m_position = camera->position;
        euler_angles2d_from_vector3d(&m_orientation, &camera->forward);
    }
    m_roll = 0.0f;
    m_flags.clear();
    m_flags.set(_zoomed, false);
    m_flags.set(_lock_in_plane, false);
    m_flags.set(_has_collision, true);
    m_flags.set(_orientation_enabled, true);
    m_flags.set(_movement_enabled, true);
    m_flags.set(_panning_enabled, false);
    m_time_boosting = 0.0f;
    m_time_moving_vertical = 0.0f;
}

void c_flying_camera::update(e_output_user_index output_user_index, float dt, s_observer_command * result)
{
    assert_tag_debug_untracked_jul_11_2011(94, result);

    bool const use_old_controls = player_control_get_machinima_camera_use_old_controls()
        || (g_flying_camera_use_old_controls && director_get(output_user_index)->get_type() == _director_mode_debug);
    e_controller_index controller_index = debug_controller_index_from_output_user_index(output_user_index);
    if (controller_index != k_no_controller && !camera_input_inhibited(controller_index))
    {
        real_point3d new_position;
        vector3d right;
        euler_angles2d look_velocity;
        s_game_input_state * input_state;
        vector3d forward;
        s_gamepad_input_preferences preferences;
        float speed_scale = 1.0f;

        input_abstraction_get_input_state(controller_index, &input_state);
        input_abstraction_get_player_look_angular_velocity(controller_index, &look_velocity);
        input_abstraction_get_controller_preferences(controller_index, &preferences);
        if (m_flags.test(_orientation_enabled))
        {
            m_orientation.yaw += dt * input_state->yaw * look_velocity.yaw * g_camera_globals.camera_yaw_scale * (m_flags.test(_zoomed) ? g_camera_globals.flying_camera_zoomed_look_speed_scale : 1.0f);
            m_orientation.pitch += dt * input_state->pitch * look_velocity.pitch * g_camera_globals.camera_pitch_scale * (m_flags.test(_zoomed) ? g_camera_globals.flying_camera_zoomed_look_speed_scale : 1.0f);
            m_orientation.pitch = PIN(m_orientation.pitch, -0.95f * k_quarter_circle, 0.95f * k_quarter_circle);
        }
        if (!use_old_controls)
        {
            float boost_input_scale = input_state->abstract_gamepad_buttons[_button_jump].down_amount();
            if (boost_input_scale != 0.0f)
            {
                float boost_speed = interpolate_linear(1.0f, g_camera_globals.flying_camera_maximum_boost_speed, boost_input_scale);
                if (g_camera_globals.flying_camera_time_to_maximum_boost != 0.0f && boost_speed > 1.0f)
                {
                    float function_interpolation = transition_function_evaluate(
                        g_camera_globals.flying_camera_boost_transition_function,
                        PIN(m_time_boosting / g_camera_globals.flying_camera_time_to_maximum_boost, 0.0f, 1.0f));
                    boost_speed = interpolate_linear(1.0f, boost_speed, function_interpolation);
                }
                speed_scale *= MAX(boost_speed * preferences.flying_camera_thrust, 1.0f);
                m_time_boosting += dt;
            }
            else
            {
                m_time_boosting = 0.0f;
            }
            if (director_get(output_user_index)->get_type() == _director_mode_editor)
            {
                speed_scale *= get_editor_director()->get_speed();
            }
        }

        speed_scale *= g_director_camera_speed_scale;
        speed_scale *= preferences.flying_camera_speed;
        new_position = m_position;
        vector3d_from_euler_angles2d(&forward, &m_orientation);
        cross_product3d(global_up3d, &forward, &right);
        normalize3d(&right);
        if (preferences.panning == 0u)
        {
            m_flags.set(_panning_enabled, input_state->abstract_gamepad_buttons[_button_fire_primary].down_amount() == 1.0f);
        }
        else if (preferences.panning == 1u)
        {
            if (input_state->abstract_gamepad_buttons[_button_fire_primary].down_frames() == 1)
            {
                m_flags.set(_panning_enabled, !m_flags.test(_panning_enabled));
            }
        }
        else
        {
            m_flags.set(_panning_enabled, false);
        }
        if (m_flags.test(_lock_in_plane) || use_old_controls || m_flags.test(_panning_enabled))
        {
            forward.k = 0.0f;
            normalize3d(&forward);
        }
        if (m_flags.test(_movement_enabled))
        {
            float forward_speed = dt * input_state->forward_movement * g_camera_globals.camera_forward_scale * speed_scale;
            float right_speed = dt * input_state->strafe * g_camera_globals.camera_side_scale * speed_scale;

            point_from_line3d(&new_position, &forward, forward_speed, &new_position);
            point_from_line3d(&new_position, &right, right_speed, &new_position);
            float offset = 0.0f;
            if (use_old_controls)
            {
                if (input_get_mouse_state() != NULL)
                {
                    offset += input_state->abstract_gamepad_buttons[_button_crouch].down_amount();
                    offset -= input_state->abstract_gamepad_buttons[_button_back].down_amount();
                }
                else
                {
                    offset += input_state->abstract_gamepad_buttons[_button_switch_grenade].down_amount();
                    offset -= input_state->abstract_gamepad_buttons[_button_jump].down_amount();
                }
            }
            else if (game_in_editor() && input_get_mouse_state() != NULL)
            {
                offset += input_state->abstract_gamepad_buttons[_button_crouch].down_amount();
                offset -= input_state->abstract_gamepad_buttons[_button_back].down_amount();
            }
            else
            {
                offset += input_state->abstract_gamepad_buttons[_button_lean_left].down_amount();
                offset -= input_state->abstract_gamepad_buttons[_button_back].down_amount();
            }
            offset *= g_camera_globals.camera_up_scale;
            if (!use_old_controls && !g_flying_camera_use_old_controls)
            {
                if (offset != 0.0f && g_camera_globals.flying_camera_vertical_time_to_max_speed > 0.0f)
                {
                    float ramp_speed;
                    float function_interpolation;

                    function_interpolation = transition_function_evaluate(
                        g_camera_globals.flying_camera_vertical_transition_function,
                        PIN(m_time_moving_vertical / g_camera_globals.flying_camera_vertical_time_to_max_speed, 0.0f, 1.0f));
                    ramp_speed = interpolate_linear(1.0f, g_camera_globals.camera_up_scale, function_interpolation);
                    offset = static_cast<float>(offset != 0.0f ? (offset < 0.0f ? -1 : 1) : 0) * MAX(ramp_speed, 1.0f);
                    m_time_moving_vertical += dt;
                }
                else
                {
                    m_time_moving_vertical = 0.0f;
                }
                vector3d_from_euler_angles2d(&result->forward, &m_orientation);
                generate_up_vector3d(&result->forward, &result->up);
                point_from_line3d(&new_position, &result->up, dt * offset * speed_scale, &new_position);
            }
            else
            {
                point_from_line3d(&new_position, global_up3d, dt * offset * speed_scale, &new_position);
            }
        }
        if (use_old_controls)
        {
            if (input_state->abstract_gamepad_buttons[_button_switch_weapon].down_frames() > 0)
            {
                g_director_camera_speed_scale *= 1.03f;
            }
            else if (input_state->abstract_gamepad_buttons[_button_action_weapon_primary].down_frames() > 0)
            {
                g_director_camera_speed_scale /= 1.03f;
            }
            g_director_camera_speed_scale = PIN(g_director_camera_speed_scale, 0.0009765625f, 100.0f);
        }
        if (input_get_mouse_state() == NULL && input_state->abstract_gamepad_buttons[_button_fire_secondary].down_frames() == 1)
        {
            m_flags.toggle(_zoomed);
            result->parameter_timers[_observer_field_of_view] = g_camera_globals.flying_camera_zoom_transition_time;
            result->parameter_flags[_observer_field_of_view] = FLAG(0);
        }
        if (g_flying_camera_has_collision && m_flags.test(_has_collision))
        {
            vector3d velocity;
            s_collision_test_flags k_flying_camera_collision_test_flags = collision_test_flags_or(
                _collision_test_environment_flags,
                collision_test_flags_build(
                    (!player_control_get_machinima_camera_enabled() ? FLAG(_collision_test_soft_ceilings_bit) : 0) | FLAG(_collision_test_ignore_non_camera_camera_collision_bit),
                    FLAG(_collision_test_objects_bit)));
            collision_plane planes[3];

            vector_from_points3d(&m_position, &new_position, &velocity);
            if (realcmp(magnitude3d(&velocity), 0.0f))
            {
                s_collision_test_flags k_flying_camera_collision_test_object_flags = collision_test_flags_build(
                    FLAG(_collision_test_structure_bit) | FLAG(_collision_test_ignore_non_camera_camera_collision_bit),
                    FLAG(_collision_test_objects_bit) | FLAG_RANGE(_collision_test_objects_first_type_bit, _collision_test_objects_last_type_bit));
                e_collision_result_type collision_type;

                collision_test_point(k_flying_camera_collision_test_object_flags, &m_position, NONE, NONE, &collision_type);
                if (collision_type == _collision_result_object)
                {
                    bool valid = false;
                    long const k_max_iterations = 5;
                    float k_iteration_initial_length = 0.08f;
                    vector3d offset_direction = result->forward;
                    real_point3d position = m_position;

                    offset_direction.k = -1.0f;
                    normalize3d(&offset_direction);
                    scale_vector3d(&result->forward, -k_iteration_initial_length, &offset_direction);
                    for (long iteration = 0; iteration < k_max_iterations && !valid; iteration++)
                    {
                        s_location location;

                        point_from_line3d(&m_position, &offset_direction, 1.0f - static_cast<float>(iteration) / 5.0f, &position);
                        scenario_location_from_point(&location, &position);
                        valid = location_valid(location);
                    }
                    if (valid)
                    {
                        m_position = new_position = position;
                    }
                }
            }
            collision_move_sphere(k_flying_camera_collision_test_flags, &m_position, &velocity, g_camera_globals.flying_camera_bounding_sphere_radius, NONE, NONE, &new_position, &velocity, NUMBEROF(planes), planes);
        }
        if (director_get(output_user_index)->get_type() == _director_mode_debug
            && input_state->abstract_gamepad_buttons[_button_fire_tertiary].down_frames() == 1)
        {
            bool hit;
            collision_result collision;
            vector3d ray;
            float const k_zip_distance = 2000.0f;

            vector3d_from_euler_angles2d(&ray, &m_orientation);
            scale_vector3d(&ray, k_zip_distance, &ray);
            hit = collision_test_vector(_collision_test_for_vehicles_flags, &new_position, &ray, NONE, NONE, &collision);
            if (hit && valid_world_real_point3d(&collision.point))
            {
                result->timer = (k_zip_distance * collision.t / 40.0f) < 1.0f ? 1.0f : (k_zip_distance * collision.t / 40.0f);
                point_from_line3d(&collision.point, &ray, -1.0f / k_zip_distance, &new_position);
            }
        }
        m_position = new_position;
    }

    vector3d_from_euler_angles2d(&result->forward, &m_orientation);
    generate_up_vector3d(&result->forward, &result->up);
    rotate_vector_about_axis(&result->up, &result->forward, sine(m_roll), cosine(m_roll));
    if (use_old_controls && g_camera_globals.flying_camera_movement_delay == 0.0f)
    {
        result->timer = MAX(result->timer, 0.3f);
    }
    else
    {
        result->timer = MAX(result->timer, g_camera_globals.flying_camera_movement_delay);
    }
    result->focus_position = m_position;
    result->focus_offset = *global_zero_vector3d;
    result->focus_distance = 0.0f;
    result->horizontal_field_of_view = int_pin(get_field_of_view(), k_horizontal_field_of_view_min, k_horizontal_field_of_view_max);
    result->flags = 0;
    SET_FLAG(result->flags, _observer_command_can_modify_fov_bit, true);
    SET_FLAG(result->flags, _observer_command_valid_bit, true);
    point_from_line3d(&result->focus_position, &result->forward, -result->focus_distance, &x_position);
    x_orientation = m_orientation;
    observer_validate_camera_command(result);
}

void c_flying_camera::set_target(long object_index)
{
    c_camera::set_target(object_index);
    if (m_object_index != NONE)
    {
        if (TEST_BIT(_object_type_mask_unit, object_get_type(m_object_index)))
        {
            vector3d forward;

            following_camera_deterministic(m_object_index, &m_position, &forward, _following_camera_deterministic_blending_default);
            euler_angles2d_from_vector3d(&m_orientation, &forward);
        }
    }
}

void c_flying_camera::set_lock_in_xy_plane(bool locked)
{
    m_flags.set(_lock_in_plane, locked);
}

void c_flying_camera::set_collision(bool enabled)
{
    m_flags.set(_has_collision, enabled);
}

float c_flying_camera::get_field_of_view(void) const
{
    float result;
    if (m_flags.test(_zoomed))
    {
        result = g_camera_globals.flying_camera_zoomed_field_of_view * k_degrees_to_radians;
    }
    else
    {
        result = observer_suggested_field_of_view();
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
