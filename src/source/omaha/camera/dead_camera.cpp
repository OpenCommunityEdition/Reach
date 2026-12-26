/* ---------- headers */
#line 2 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\dead_camera.cpp"

#include "omaha\camera\dead_camera.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\observer.h"
#include "omaha\game\game.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\players.h"
#include "omaha\math\random_math.h"
#include "omaha\objects\objects.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"

#include <math.h>
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_dead_camera::c_dead_camera(void)
{
}

c_dead_camera::c_dead_camera(e_output_user_index user_index)
{
    m_user_index = user_index;
    m_player_index = player_mapping_get_player_by_output_user(user_index);
    if (m_player_index != NONE)
    {
        long target_unit_index = player_get_unit_index_even_if_dead(m_player_index);
        if (target_unit_index != NONE)
        {
            set_target(target_unit_index);
        }
    }
}

void c_dead_camera::set_target(long object_index)
{
    c_camera::set_target(object_index);
    m_field_of_view = observer_suggested_field_of_view();
    m_distance = g_camera_globals.dead_camera_final_distance;
    m_timer = 0.0f;
    m_unit_fell_to_death = false;

    if (m_object_index != NONE)
    {
        object_datum * target_object = static_cast<object_datum *>(object_get_and_verify_type(m_object_index, 0xFFFFFFFF));

        euler_angles2d_from_vector3d(&m_orientation, &target_object->object.forward);
        m_orientation.pitch = -0.4 * k_quarter_circle;
    }
    else
    {
#line 67
        m_orientation.yaw = _real_random_range(get_local_random_seed_address(), NULL, __FILE__, __LINE__, 0.0f, k_full_circle);
        m_orientation.pitch = -_real_random_range(get_local_random_seed_address(), NULL, __FILE__, __LINE__, 0.3f * k_quarter_circle, 0.7f * k_quarter_circle);
    }

    m_killer_object_index = NONE;
    if (m_object_index != NONE && game_is_multiplayer() && TEST_BIT(_object_type_mask_unit, object_get_type(m_object_index)))
    {
        unit_datum const * unit = static_cast<unit_datum const *>(object_get_and_verify_type(m_object_index, _object_type_mask_unit));

        long killer_player_index = NONE;
        if (unit->unit.last_player_index != NONE)
        {
            player_datum const * player = static_cast<player_datum const *>(datum_try_and_get(player_data, unit->unit.last_player_index));
            if (player != NULL && player->last_killed_by_player_index != NONE)
            {
                killer_player_index = player->last_killed_by_player_index;
            }
        }

        long best_attacker_index = 0;
        for (long attacker_index = 1; attacker_index < static_cast<long>(NUMBEROF(unit->unit.recent_damage_sources)); attacker_index++)
        {
            if (unit->unit.recent_damage_sources[attacker_index].body_damage > unit->unit.recent_damage_sources[best_attacker_index].body_damage)
            {
                best_attacker_index = attacker_index;
            }
        }

        if (killer_player_index == NONE)
        {
            killer_player_index = unit->unit.recent_damage_sources[best_attacker_index].player_index;
        }

        player_datum const * attacking_player = static_cast<player_datum const *>(datum_try_and_get(player_data, killer_player_index));
        if (attacking_player != NULL)
        {
            m_killer_object_index = attacking_player->unit_index;
        }
        else
        {
            long damage_owner_object_index = unit->unit.recent_damage_sources[best_attacker_index].object_index;
            if (object_try_and_get_and_verify_type(damage_owner_object_index, 0xFFFFFFFF) != NULL)
            {
                m_killer_object_index = damage_owner_object_index;
            }
        }
    }
}

void c_dead_camera::update(e_output_user_index user_index, float dt, s_observer_command * result)
{
    if (m_object_index != NONE)
    {
        float radius;
        if (object_get_type(m_object_index) == _object_type_biped)
        {
            if (!m_unit_fell_to_death)
            {
                if (static_cast<object_datum const *>(object_get_and_verify_type(m_object_index, _object_type_mask_biped))->biped.flags.test(_biped_falling_to_his_death_bit))
                {
                    m_unit_fell_to_death = true;
                    m_falling_camera_position = observer_get_camera(m_user_index)->position;
                }
            }

            real_point3d center;
            object_get_bounding_sphere(m_object_index, &center, &radius);
            object_get_interpolated_version_of_world_space_position(m_object_index, &center, &result->focus_position);

            if (m_unit_fell_to_death)
            {
                result->focus_position = m_falling_camera_position;
                vector_from_points3d(&m_falling_camera_position, &center, &result->forward);
                normalize3d_with_default(&result->forward, global_down3d);
                generate_up_vector3d(&result->forward, &result->up);
                result->horizontal_field_of_view = m_field_of_view;
                object_get_velocities(m_object_index, &result->focus_velocity, NULL);
                result->flags = FLAG(_observer_command_valid_bit);
                result->timer = FLOOR(g_camera_globals.dead_camera_transition_time - m_timer, 0.0f);
            }
            else
            {
                result->focus_distance = m_distance;
                result->focus_position.z += g_camera_globals.dead_camera_z_offset;

                real_point3d killer_position;
                if (get_killer_position(&killer_position))
                {
                    vector_from_points3d(&result->focus_position, &killer_position, &result->forward);
                    euler_angles2d_from_vector3d(&m_orientation, &result->forward);
                    m_orientation.pitch = MAX(-g_camera_globals.dead_camera_maximum_elevation, m_orientation.pitch);
                }

                vector3d_from_euler_angles2d(&result->forward, &m_orientation);
                generate_up_vector3d(&result->forward, &result->up);
                result->focus_distance = m_distance;

                if (game_is_lost())
                {
                    float const k_dead_cam_drift_per_second_start = 0.9f;
                    float const k_dead_cam_drift_per_second_end = 0.25f;
                    float const k_dead_cam_drift_time = 6.0f;
                    float const k_dead_cam_drift_max_distance = g_camera_globals.dead_camera_final_distance * 5.0f;

                    float dead_cam_drift_t = MIN(m_timer / k_dead_cam_drift_time, 1.0f);
                    dead_cam_drift_t = pow(dead_cam_drift_t, 0.5f);
                    m_distance += (dead_cam_drift_t * k_dead_cam_drift_per_second_end + (1.0f - dead_cam_drift_t) * k_dead_cam_drift_per_second_start) * dt;
                    m_distance = CEILING(m_distance, k_dead_cam_drift_max_distance);
                }

                result->horizontal_field_of_view = m_field_of_view;
                result->focus_offset = *global_zero_vector3d;
                result->focus_velocity = *global_zero_vector3d;
                result->flags = FLAG(_observer_command_valid_bit);
                result->timer = MAX(g_camera_globals.dead_camera_movement_delay, g_camera_globals.dead_camera_transition_time - m_timer);
                result->parameter_timers[_observer_focus_position] = 0.0f;
                result->parameter_flags[_observer_focus_position] = FLAG(_observer_time_valid_bit) | FLAG(_observer_time_force_bit);

                if (m_timer == 0.0f)
                {
                    result->focus_distance = g_camera_globals.dead_camera_initial_distance;
                    result->parameter_timers[_observer_focus_distance] = 0.0f;
                    result->parameter_flags[_observer_focus_distance] = FLAG(_observer_time_valid_bit) | FLAG(_observer_time_force_bit);
                }
            }
        }

        object_get_center_of_mass(object_get_ultimate_parent(m_object_index), &result->safe_position);
        SET_FLAG(result->flags, _observer_command_has_safe_position_bit, true);
    }

    m_timer += dt;
    observer_validate_camera_command(result);
}

void c_dead_camera::handle_deleted_player(long player_index)
{
    c_camera::handle_deleted_player(player_index);
    if (m_player_index == player_index)
    {
        m_player_index = NONE;
    }
}

void c_dead_camera::handle_deleted_object(long object_index)
{
    c_camera::handle_deleted_object(object_index);
    if (m_killer_object_index == object_index)
    {
        m_killer_object_index = NONE;
    }
}

/* ---------- private code */

long c_dead_camera::get_target_unit_index(void)
{
    long target_unit_index = NONE;
    if (m_object_index != NONE && object_get_type(m_object_index) == _object_type_biped)
    {
        target_unit_index = m_object_index;
    }
    return target_unit_index;
}

long c_dead_camera::get_target_player_index(void)
{
    long unit_index = get_target_unit_index();
    return unit_index != NONE ? player_index_from_unit_index(unit_index) : NONE;
}

bool c_dead_camera::get_killer_position(real_point3d * position)
{
    bool got_position = false;
    if (m_killer_object_index != NONE)
    {
        if (position != NULL)
        {
            object_get_origin_interpolated(m_killer_object_index, position);
        }
        got_position = true;
    }
    return got_position;
}
