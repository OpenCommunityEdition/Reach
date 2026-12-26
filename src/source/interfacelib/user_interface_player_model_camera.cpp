/* ---------- headers */

#include "interfacelib\user_interface_player_model_camera.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\user_interface.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\matrix_math.h"
#include <string.h>

/* ---------- globals */

c_user_interface_player_model_camera g_user_interface_player_model_camera_instance;

/* ---------- public code */

void user_interface_player_model_camera_initialize()
{
}

void user_interface_player_model_camera_dispose()
{
}

void user_interface_player_model_camera_initialize_for_new_map()
{
    g_user_interface_player_model_camera_instance.initialize();
}

void user_interface_player_model_camera_dispose_from_old_map()
{
    g_user_interface_player_model_camera_instance.dispose();
}

void user_interface_player_model_camera_update()
{
    g_user_interface_player_model_camera_instance.update();
}

c_user_interface_player_model_camera * user_interface_player_model_camera_get()
{
    return &g_user_interface_player_model_camera_instance;
}

c_user_interface_player_model_camera * user_interface_player_model_camera_try_and_get()
{
    return &g_user_interface_player_model_camera_instance;
}

c_user_interface_player_model_camera::c_user_interface_player_model_camera()
{
}

bool c_user_interface_player_model_camera::initialize()
{
    bool success = true;
    memset(&m_current, 0, sizeof(m_current));
    memset(&m_desired, 0, sizeof(m_desired));
    m_transition_time = NONE;
    m_last_update_time = user_interface_milliseconds();
    m_desired.distance = 1.0f;
    m_desired.forward = *global_forward3d;
    m_desired.up = *global_up3d;
    m_desired.field_of_view = 45.0f;
    m_desired.yaw = 0.0f;
    m_current = m_desired;
    return success;
}

void c_user_interface_player_model_camera::dispose()
{
}

void c_user_interface_player_model_camera::update()
{
    real elapsed_time = (user_interface_milliseconds() - m_last_update_time) * 0.001f;
    m_last_update_time = user_interface_milliseconds();
    if (m_transition_time > elapsed_time)
    {
        s_user_interface_tag_globals const * data = user_interface_tag_globals_try_and_get();
        c_function_definition const * definition = 0;
        real fraction = elapsed_time / m_transition_time;
        // The camera settings count gates the first transition curve.
        if (data && data->player_model_camera_settings.count > 0)
        {
            definition = static_cast<c_function_definition const *>(tag_block_get_element_with_size(
                &data->player_model_camera_transition_settings, 0, sizeof(c_function_definition)));
            fraction = definition->evaluate_scalar(fraction, 0.0f);
        }

        m_current.model_position = m_desired.model_position;
        points_interpolate(&m_current.target, &m_desired.target, fraction, &m_current.target);
        scalars_interpolate(m_current.distance, m_desired.distance, fraction, &m_current.distance);
        scalars_interpolate(m_current.field_of_view, m_desired.field_of_view, fraction, &m_current.field_of_view);
        scalars_interpolate(m_current.yaw, m_desired.yaw, fraction, &m_current.yaw);

        euler_angles3d current = *global_zero_angles3d;
        euler_angles3d new_value = *global_zero_angles3d;
        current.yaw = m_current.yaw;
        new_value.yaw = m_desired.yaw;

        real32_quaternion rotation, quaternion;
        quaternion_from_euler_angles(&rotation, &current);
        quaternion_from_euler_angles(&quaternion, &new_value);
        quaternions_slerp_interpolate_and_normalize(&rotation, &quaternion, fraction, &rotation);
        quaternion_to_euler_angles(&rotation, &current);
        m_current.yaw = current.yaw;

        real_matrix4x3 output, transform;
        matrix4x3_rotation_from_vectors(&output, &m_current.forward, &m_current.up);
        matrix4x3_rotation_from_vectors(&transform, &m_desired.forward, &m_desired.up);
        matrix4x3_rotation_to_quaternion(&output, &rotation);
        matrix4x3_rotation_to_quaternion(&transform, &quaternion);
        quaternions_slerp_interpolate_and_normalize(&rotation, &quaternion, fraction, &rotation);
        matrix4x3_rotation_from_quaternion(&output, &rotation);
        m_current.forward = output.forward;
        m_current.up = output.up;
        m_transition_time -= elapsed_time;
    }
    else
    {
        m_current = m_desired;
        m_transition_time = 0.0f;
    }
}

void c_user_interface_player_model_camera::set_desired_camera_state(s_player_model_camera_state const * state, real transition_time)
{
    m_desired = *state;
    if (m_transition_time == NONE || transition_time == NONE)
        m_current = m_desired;
    m_transition_time = real_max(transition_time, m_transition_time);
}

s_player_model_camera_state const * c_user_interface_player_model_camera::get_current_camera_state()
{
    return &m_current;
}
