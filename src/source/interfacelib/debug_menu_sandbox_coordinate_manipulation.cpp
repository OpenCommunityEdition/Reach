#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_sandbox_coordinate_manipulation.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_sandbox_coordinate_manipulation.h"

#include "omaha\game\game_engine_sandbox.h"
#include "omaha\interface\debug_menu\debug_menu_item_type.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant_action.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

real const s_coordinate_item_type_traits::k_minimum_value = -1000.0f;
real const s_coordinate_item_type_traits::k_maximum_value = 1000.0f;
real const s_coordinate_item_type_traits::k_increment = 0.1f;
real const s_coordinate_item_type_traits::k_large_increment = 1.0f;
real const s_angle_item_type_traits::k_minimum_value = -180.0f;
real const s_angle_item_type_traits::k_maximum_value = 180.0f;
real const s_angle_item_type_traits::k_increment = 1.0f;
real const s_angle_item_type_traits::k_large_increment = 15.0f;

/* ---------- public code */

c_debug_menu_sandbox_coordinate_manipulation::c_debug_menu_sandbox_coordinate_manipulation(void) :
    c_debug_menu(NULL, "coordinate manipulation")
{
    add_item(new c_debug_menu_item_type_template<real, s_coordinate_item_type_traits>(this, "x", &m_position.x, true));
    add_item(new c_debug_menu_item_type_template<real, s_coordinate_item_type_traits>(this, "y", &m_position.y, true));
    add_item(new c_debug_menu_item_type_template<real, s_coordinate_item_type_traits>(this, "z", &m_position.z, true));
    add_item(new c_debug_menu_item_type_template<real, s_angle_item_type_traits>(this, "yaw", &m_angles.yaw, true));
    add_item(new c_debug_menu_item_type_template<real, s_angle_item_type_traits>(this, "pitch", &m_angles.pitch, true));
    add_item(new c_debug_menu_item_type_template<real, s_angle_item_type_traits>(this, "roll", &m_angles.roll, true));
}

void c_debug_menu_sandbox_coordinate_manipulation::initialize(long player_index, long object_index)
{
    m_player_index = player_index;
    m_object_index = object_index;
    m_dirty = false;

    real_matrix4x3 transform;
    game_engine_sandbox_get_player_desired_object_transform(player_index, &transform);
    m_position = transform.position;
    euler_angles3d_from_vectors3d(&m_angles, &transform.forward, &transform.up);

    m_position.x = (long)(m_position.x * 10.0f + real_sgn(m_position.x * 10.0f) * 0.5f) / 10.0f;
    m_position.y = (long)(m_position.y * 10.0f + real_sgn(m_position.y * 10.0f) * 0.5f) / 10.0f;
    m_position.z = (long)(m_position.z * 10.0f + real_sgn(m_position.z * 10.0f) * 0.5f) / 10.0f;
    point_from_line3d(&m_position, &global_scenario_get()->world_offset, -1.0f, &m_position);

    m_angles.pitch = (real)(long)(m_angles.pitch * k_radians_to_degrees + real_sgn(m_angles.pitch * k_radians_to_degrees) * 0.5f);
    m_angles.roll = (real)(long)(m_angles.roll * k_radians_to_degrees + real_sgn(m_angles.roll * k_radians_to_degrees) * 0.5f);
    m_angles.yaw = (real)(long)(m_angles.yaw * k_radians_to_degrees + real_sgn(m_angles.yaw * k_radians_to_degrees) * 0.5f);
}

void c_debug_menu_sandbox_coordinate_manipulation::update(void)
{
    c_debug_menu::update();

    if (m_dirty)
    {
        apply();
        m_dirty = false;
    }
}

void c_debug_menu_sandbox_coordinate_manipulation::notify_left(void)
{
    m_dirty = true;
}

void c_debug_menu_sandbox_coordinate_manipulation::notify_right(void)
{
    m_dirty = true;
}

void c_debug_menu_sandbox_coordinate_manipulation::notify_selected(short selection)
{
    m_dirty = true;
}

/* ---------- private code */

void c_debug_menu_sandbox_coordinate_manipulation::apply(void)
{
    euler_angles3d angles;
    angles.pitch = m_angles.pitch * k_degrees_to_radians;
    angles.yaw = m_angles.yaw * k_degrees_to_radians;
    angles.roll = m_angles.roll * k_degrees_to_radians;

    real_matrix4x3 transform;
    transform.position = m_position;
    point_from_line3d(&transform.position, &global_scenario_get()->world_offset, 1.0f, &transform.position);
    vectors3d_from_euler_angles3d(&transform.forward, &transform.up, &angles);
    cross_product3d(&transform.up, &transform.forward, &transform.left);

    c_sandbox_action action;
    action.construct_set_desired_transform(m_player_index, m_object_index, &transform);
    action.execute();
}
