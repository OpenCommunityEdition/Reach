/* ---------- headers */

#include "omaha\units\vehicle_auto_turret.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\items\weapons.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_trigger_volumes.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_vehicles.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\vehicle_auto_turret.cpp"

/* ---------- constants */

static float const k_auto_turret_min_target_time = 1.0f;
static float const k_auto_turret_target_hold_time = 2.0f;
static float const k_auto_turret_target_score_bias = 1.1f;
static float const k_auto_turret_lead_scale = 1.0f;
static float const k_auto_turret_fire_angle_degrees = 5.0f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_vehicle_auto_turret::reset(void)
{
    m_damage_owner_set = false;
    m_damage_owner = *global_damage_owner_unknown;
    m_trigger_volume_index = NONE;
    m_target_object_index = NONE;
    m_last_target_change_time = NONE;
    m_in_range_time = NONE;
    m_target_hold_time = NONE;
    m_min_range = 0.0f;
    m_alt_range = 0.0f;
    m_alt_time = 0.0f;
}

bool c_vehicle_auto_turret::init(long vehicle_index, long trigger_volume, float min_range, float alt_range, float alt_time, long creator_object_index)
{
    object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    reset();
    m_trigger_volume_index = trigger_volume;
    if (trigger_volume != NONE)
    {
        m_min_range = min_range > 0.0f ? min_range : 0.0f;
        m_alt_range = alt_range;
        m_alt_time = alt_time;
    }
    if (creator_object_index != NONE)
    {
        set_damage_owner(creator_object_index);
    }
    vehicle->vehicle.auto_turret_aiming_vector = vehicle->object.forward;
    return true;
}

void c_vehicle_auto_turret::set_damage_owner(long damage_owner_index)
{
    damage_compute_damage_owner_from_object_index(damage_owner_index, &m_damage_owner);
    m_damage_owner_set = true;
}

bool c_vehicle_auto_turret::control(long vehicle_index)
{
    object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    bool result = false;

    if (vehicle->vehicle.flags.test(_vehicle_auto_turret_active_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(273, vehicle->unit.weapon_control_unit_index==NONE);
        assert_tag_debug_untracked_jul_11_2011(274, vehicle->unit.motion_control_unit_index==NONE);

        if (game_is_authoritative())
        {
            if (m_trigger_volume_index != NONE && !VALID_INDEX(m_trigger_volume_index, global_scenario_get()->trigger_volumes.count))
            {
                m_trigger_volume_index = NONE;
                vehicle->vehicle.flags.set(_vehicle_auto_turret_active_bit, false);
                generate_event(_event_warning, "vehicles: authoritative auto turret has lost it's trigger volume; disabling!");
                goto done;
            }
            update_auto_target(vehicle_index);
            track_auto_target(vehicle_index);
            result = true;
        }
        vehicle->unit.control_flags.set(_unit_control_bit_30, vehicle->vehicle.flags.test(_vehicle_auto_turret_fire_primary_bit));
        vehicle->unit.control_flags.set(_unit_control_bit_31, vehicle->vehicle.flags.test(_vehicle_auto_turret_fire_secondary_bit));
        unit_set_aiming_vectors(vehicle_index, &vehicle->vehicle.auto_turret_aiming_vector, &vehicle->vehicle.auto_turret_aiming_vector);
        result = true;
    done:
        ;
    }

    return result;
}

bool c_vehicle_auto_turret::get_damage_owner(long vehicle_index, s_damage_owner * damage_owner)
{
    bool result = false;
    if (m_damage_owner_set)
    {
        *damage_owner = m_damage_owner;
        result = true;
    }
    return result;
}

void c_vehicle_auto_turret::handle_deleted_object(long vehicle_index, long deleted_object_index)
{
    object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    if (vehicle->vehicle.flags.test(_vehicle_auto_turret_active_bit))
    {
        if (m_target_object_index == deleted_object_index)
        {
            m_target_object_index = NONE;
        }
    }
}

/* ---------- private code */

float c_vehicle_auto_turret::score_target(long vehicle_index, long target_object_index)
{
    float score = 0.0f;
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(target_object_index, _object_type_mask_unit));
    object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    real_point3d const * target_pos = &unit->object.position;
    real_point3d const * vehicle_pos = &vehicle->object.position;

    if (m_trigger_volume_index == NONE)
    {
        float dist_sq = distance_squared3d(target_pos, vehicle_pos);
        if (dist_sq < 100.0f)
        {
            score = 100.0f - dist_sq;
        }
    }
    else if (scenario_trigger_volume_test_point(m_trigger_volume_index, target_pos))
    {
        score = distance_squared3d(target_pos, vehicle_pos);
    }

    return score;
}

void c_vehicle_auto_turret::update_auto_target(long vehicle_index)
{
    if (m_last_target_change_time == NONE || (game_time_get() - m_last_target_change_time) > game_seconds_to_ticks_round(k_auto_turret_min_target_time))
    {
        float best_score = 0.0f;
        long next_target = NONE;
        c_data_iterator<player_datum> player_iterator;
        player_iterator.begin(player_data);
        while (player_iterator.next())
        {
            player_datum * player = player_iterator.get_datum();
            if (player->unit_index != NONE)
            {
                float score = score_target(vehicle_index, player->unit_index);
                if (score > k_auto_turret_target_score_bias * best_score)
                {
                    best_score = score;
                    next_target = player->unit_index;
                }
            }
        }

        if (m_target_object_index != NONE && next_target == NONE)
        {
            if (m_target_hold_time == NONE)
            {
                m_target_hold_time = game_time_get();
            }
            if ((game_time_get() - m_target_hold_time) < game_seconds_to_ticks_round(k_auto_turret_target_hold_time))
            {
                real_point3d const * target_position = &static_cast<object_datum *>(object_get_and_verify_type(m_target_object_index, NONE))->object.position;
                if (m_trigger_volume_index == NONE || scenario_trigger_volume_test_point(m_trigger_volume_index, target_position))
                {
                    next_target = m_target_object_index;
                }
            }
        }

        if (m_target_object_index != next_target)
        {
            m_target_object_index = next_target;
            m_last_target_change_time = game_time_get();
            m_in_range_time = NONE;
            m_target_hold_time = NONE;
        }
    }
}

void c_vehicle_auto_turret::track_auto_target(long vehicle_index)
{
    object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    bool primary_fire = false;
    bool secondary_fire = false;

    if (m_target_object_index != NONE)
    {
        real_point3d target_pos = static_cast<object_datum *>(object_get_and_verify_type(m_target_object_index, NONE))->object.position;
        real_point3d aim_pos;
        bool aim_pos_found = unit_get_aim_position(vehicle_index, &aim_pos);
        assert_tag_debug_untracked_jul_11_2011(183, aim_pos_found);

        vector3d to_target;
        vector_from_points3d(&aim_pos, &target_pos, &to_target);
        float distance = normalize3d(&to_target);

        if (distance < m_min_range)
        {
            m_in_range_time = NONE;
        }
        else if (m_in_range_time == NONE)
        {
            m_in_range_time = game_time_get();
        }

        if (m_alt_range != 0.0f && distance >= m_alt_range)
        {
            secondary_fire = true;
        }
        else if (m_alt_time != 0.0f && m_in_range_time != NONE && (game_time_get() - m_in_range_time) > game_seconds_to_ticks_round(m_alt_time))
        {
            secondary_fire = true;
        }
        else if (distance > m_min_range)
        {
            primary_fire = true;
        }

        if (distance > 0.0f)
        {
            float lead_multiplier = k_auto_turret_lead_scale;
            long weapon_index = unit_inventory_get_weapon(
                vehicle_index,
                static_cast<object_datum const *>(object_get_and_verify_type_const(vehicle_index, _object_type_mask_unit))->unit.current_weapon_index);
            if (lead_multiplier > 0.0f && weapon_index != NONE)
            {
                float time_to_target = weapon_estimate_time_to_target(weapon_index, secondary_fire ? 1 : 0, distance, true);
                vector3d target_velocity;
                object_get_velocities(m_target_object_index, &target_velocity, NULL);
                scale_vector3d(&target_velocity, time_to_target, &target_velocity);
                point_from_line3d(&target_pos, &target_velocity, lead_multiplier, &target_pos);
                vector_from_points3d(&aim_pos, &target_pos, &to_target);
                normalize3d(&to_target);
            }

            vehicle->vehicle.auto_turret_aiming_vector = to_target;
            simulation_action_object_update(vehicle_index, _simulation_vehicle_update_auto_turret_aim_bit);

            float facing_dot = dot_product3d(&to_target, &vehicle->unit.aiming_vector);
            if (facing_dot < cosine(k_auto_turret_fire_angle_degrees * k_degrees_to_radians))
            {
                secondary_fire = false;
                primary_fire = secondary_fire;
            }
        }
    }

    vehicle->vehicle.flags.set(_vehicle_auto_turret_fire_primary_bit, primary_fire);
    vehicle->vehicle.flags.set(_vehicle_auto_turret_fire_secondary_bit, secondary_fire);
    simulation_action_object_update(vehicle_index, _simulation_vehicle_update_auto_turret_bit);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
