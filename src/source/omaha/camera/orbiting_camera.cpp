/* ---------- headers */

#include "omaha\camera\orbiting_camera.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\director.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <math.h>

/* ---------- constants */

#define ORBITING_CAMERA_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\orbiting_camera.cpp"

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#ifndef PIN
#define PIN(v, lo, hi) (MIN(MAX(v, lo), hi))
#endif

#ifndef FLAG
#define FLAG(bit) (1 << (bit))
#endif

#define assert_valid_real_euler_angles2d_decomp(angles, file, line) \
    do { if (!valid_real_euler_angles2d(angles) && !assert_handle(c_string_builder("%s: assert_valid_real_euler_angles2d(%f, %f)", #angles, (angles)->yaw, (angles)->pitch), file, line)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0)

#define assert_valid_real_vector3d_decomp(vector, file, line) \
    do { if (!valid_real_vector3d(vector) && !assert_handle(c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", #vector, (vector)->i, (vector)->j, (vector)->k), file, line)) { do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0); } } while (0)

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float debug_orbiting_camera_maximum_distance_override;

/* ---------- public code */

c_orbiting_camera::c_orbiting_camera()
{
}

e_camera_mode c_orbiting_camera::get_type() const
{
    return _camera_mode_orbiting;
}

e_director_perspective c_orbiting_camera::get_perspective() const
{
    return _director_perspective_third_person;
}

bool c_orbiting_camera::should_apply_player_effects() const
{
    return false;
}

void c_orbiting_camera::set_forward(vector3d const * forward)
{
    euler_angles2d_from_vector3d(&m_orientation, forward);
}

void c_orbiting_camera::enable_orientation(bool enabled)
{
    m_orientation_enabled = enabled;
}

void c_orbiting_camera::enable_movement(bool enabled)
{
    m_movement_enabled = enabled;
}

c_orbiting_camera::c_orbiting_camera(long object_index)
{
    m_distance = g_camera_globals.orbiting_camera_minimum_distance;
    m_vertical_offset = g_camera_globals.orbiting_camera_z_offset;
    m_horizontal_offset = 0.0f;
    m_orientation_enabled = true;
    m_movement_enabled = true;
    m_external_distance_set = false;
    m_orientation.yaw = 0.0f;
    m_orientation.pitch = 0.0f;
    set_target(object_index);
}

void make_valid_real_euler_angles2d(euler_angles2d * angles)
{
    assert_decomp(angles->yaw>-100.f && angles->yaw<100.f, ORBITING_CAMERA_FILE, 63);

    while (angles->yaw < 0.0f)
    {
        angles->yaw += k_full_circle;
    }
    while (angles->yaw > k_full_circle)
    {
        angles->yaw -= k_full_circle;
    }
    if (angles->pitch < -k_quarter_circle)
    {
        angles->pitch = -k_quarter_circle;
    }
    if (angles->pitch > k_quarter_circle)
    {
        angles->pitch = k_quarter_circle;
    }

    assert_valid_real_euler_angles2d_decomp(angles, ORBITING_CAMERA_FILE, 85);
}

void c_orbiting_camera::update(e_output_user_index user_index, float dt, s_observer_command * result)
{
    if (m_object_index != NONE)
    {
        s_game_input_state * input_state;
        e_controller_index controller_index;
        real_point3d bounding_center;
        float bounding_radius;
        vector3d forward;
        vector3d up;

        object_get_bounding_sphere(m_object_index, &bounding_center, &bounding_radius);
        object_get_interpolated_version_of_world_space_position(m_object_index, &bounding_center, &result->focus_position);
        object_get_velocities(m_object_index, &result->focus_velocity, 0);
        object_get_orientation_interpolated(m_object_index, &forward, &up);
        point_from_line3d(&result->focus_position, &forward, m_horizontal_offset, &result->focus_position);
        result->focus_position.z += m_vertical_offset;
        result->focus_distance = m_distance;
        if (m_external_distance_set)
        {
            result->timer = g_camera_globals.orbiting_camera_movement_delay;
            m_external_distance_set = false;
        }
        else
        {
            result->timer = 0.0f;
        }
        result->horizontal_field_of_view = observer_suggested_field_of_view();
        result->flags = FLAG(_observer_command_valid_bit);

        controller_index = debug_controller_index_from_output_user_index(user_index);
        if (controller_index != k_no_controller && !camera_input_inhibited(controller_index))
        {
            euler_angles2d look_velocity;
            input_abstraction_get_input_state(controller_index, &input_state);
            input_abstraction_get_player_look_angular_velocity(controller_index, &look_velocity);

            float speed_multiplier = pow(g_camera_globals.flying_camera_maximum_boost_speed, input_state->abstract_gamepad_buttons[_button_jump].down_amount());
            if (m_orientation_enabled)
            {
                m_orientation.yaw += dt * input_state->yaw * look_velocity.yaw;
                m_orientation.pitch += dt * input_state->pitch * look_velocity.pitch;
                make_valid_real_euler_angles2d(&m_orientation);
            }
            if (m_movement_enabled)
            {
                if (m_distance != 0.0f)
                {
                    float const k_max_offset_scale = k_quarter_circle;
                    float yaw_offset = speed_multiplier * dt * input_state->strafe * g_camera_globals.camera_side_scale / m_distance;

                    m_orientation.yaw -= PIN(yaw_offset, -k_max_offset_scale, k_max_offset_scale);
                }

                m_distance += speed_multiplier * -dt * input_state->forward_movement * g_camera_globals.camera_forward_scale;
                if (input_state->abstract_gamepad_buttons[_button_lean_left].down_amount() == 1.0f)
                {
                    m_orientation.pitch -= dt * g_camera_globals.camera_up_scale * speed_multiplier / m_distance;
                }
                else if (input_state->abstract_gamepad_buttons[_button_back].down_amount() == 1.0f)
                {
                    m_orientation.pitch += dt * g_camera_globals.camera_up_scale * speed_multiplier / m_distance;
                }
                make_valid_real_euler_angles2d(&m_orientation);
            }
        }

        m_orientation.pitch = PIN(m_orientation.pitch, -g_camera_globals.orbiting_camera_maximum_elevation, -g_camera_globals.orbiting_camera_minimum_elevation);
        {
            float maximum_distance;
            float minimum_distance;
            orbiting_camera_calculate_distance_boundaries(m_object_index, &minimum_distance, &maximum_distance);
            m_distance = PIN(m_distance, minimum_distance, maximum_distance);
        }

        make_valid_real_euler_angles2d(&m_orientation);
        vector3d_from_euler_angles2d(&result->forward, &m_orientation);
        generate_up_vector3d(&result->forward, &result->up);
        result->collision_ignore_objects[0] = object_get_ultimate_parent(m_object_index);
        result->collision_ignore_objects_count = 1;
        SET_FLAG(result->flags, _observer_command_has_collision_ignore_objects_bit, true);
        object_get_center_of_mass_interpolated(object_get_ultimate_parent(m_object_index), &result->safe_position);
        SET_FLAG(result->flags, _observer_command_has_safe_position_bit, true);
    }
    observer_validate_camera_command(result);
}

void orbiting_camera_calculate_distance_boundaries(long object_index, float * out_minimum_distance, float * out_maximum_distance)
{
    float distance_multiplier = 1.0f;
    float minimum_distance = g_camera_globals.orbiting_camera_minimum_distance;
    float maximum_distance = g_camera_globals.orbiting_camera_maximum_distance;
    if (debug_orbiting_camera_maximum_distance_override > minimum_distance)
    {
        maximum_distance = debug_orbiting_camera_maximum_distance_override;
    }
    {
        long orbited_object = object_get_ultimate_parent(object_index);
        float radius;
        real_point3d center;

        object_get_bounding_sphere(orbited_object, &center, &radius);
        switch (object_get_type(orbited_object))
        {
        case _object_type_vehicle:
        {
            distance_multiplier = MAX(radius * 1.5f, 1.0f);
        }
        break;
        default:
            break;
        }
        minimum_distance = MAX(minimum_distance * distance_multiplier, radius * 1.1f);
        maximum_distance = MAX(minimum_distance, maximum_distance * distance_multiplier);
    }
    *out_minimum_distance = minimum_distance;
    *out_maximum_distance = maximum_distance;
}

void c_orbiting_camera::set_distance(float distance)
{
    m_distance = distance;
    m_external_distance_set = true;
}

void c_orbiting_camera::set_target(long object_index)
{
    c_camera::set_target(object_index);
    if (m_object_index != NONE)
    {
        vector3d forward;
        if (TEST_BIT(_object_type_mask_unit, object_get_type(m_object_index)))
        {
            unit_get_aiming_vector(m_object_index, &forward);
            assert_valid_real_vector3d_decomp(&forward, ORBITING_CAMERA_FILE, 263);
        }
        else
        {
            object_get_orientation_interpolated(m_object_index, &forward, 0);
            assert_valid_real_vector3d_decomp(&forward, ORBITING_CAMERA_FILE, 268);
        }
        euler_angles2d_from_vector3d(&m_orientation, &forward);
    }
    else
    {
        euler_angles2d_from_vector3d(&m_orientation, global_forward3d);
    }
}

bool valid_real_euler_angles2d(euler_angles2d const * angles)
{
    bool valid = true;
    valid = valid && valid_real(angles->yaw);
    valid = valid && valid_real(angles->pitch);
    valid = valid && angles->yaw >= 0.0f && angles->yaw <= k_full_circle;
    valid = valid && angles->pitch >= -k_quarter_circle && angles->pitch <= k_quarter_circle;
    return valid;
}

/* ---------- private code */
