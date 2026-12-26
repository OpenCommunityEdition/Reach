/* ---------- headers */

#include "omaha\units\vehicle_type_revenant.h"

#include "objectslib\vehicle_tank_utilities.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok_vehicle_physics.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_definitions.h"
#include "omaha\units\vehicle_engine.h"
#include "omaha\units\vehicle_scout_utilities.h"
#include "omaha\units\vehicle_utilities.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_vehicle_type_revenant::reset(long vehicle_index)
{
    vehicle_engine_reset(&m_engine);
    m_ground_speed_animation_id.clear();
    m_stop_counter.reset();
    m_steering = 0.0f;
}

void c_vehicle_type_revenant::adjust_gravity(long vehicle_index, float * gravity_acceleration)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    s_vehicle_revenant_definition const * type_definition = vehicle_get_revenant_definition(vehicle->definition_index);
    vehicle_scale_gravity_for_friction_point_vehicle(vehicle_index, &vehicle->up, gravity_acceleration, type_definition->off_axis_gravity_scale);
}

void c_vehicle_type_revenant::update_control(long vehicle_index)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    s_vehicle_revenant_definition const * type_definition = vehicle_get_revenant_definition(vehicle->definition_index);
    s_vehicle_human_tank_definition const * tank_definition = type_definition;
    bool const currently_reverse = m_engine.gear == _vehicle_gear_reverse;
    bool const previous_reversing = m_reversing;
    float const forward_arc = tank_definition->forward_arc;

    vector3d throttle;
    tank_calculate_throttle(vehicle_index, &throttle);
    vehicle_update_brake(vehicle_index);
    vehicle_update_boost(vehicle_index, false);

    bool reverse;
    vehicle_compute_tank_controls(
        vehicle_index,
        false,
        &throttle,
        forward_arc,
        tank_definition->turn_scale,
        currently_reverse,
        previous_reversing,
        &m_steering,
        &reverse,
        &m_reversing);

    if (m_reversing)
    {
        m_reverse_time = game_time_get();
    }

    m_engine.gear = static_cast<char>(magnitude_squared3d(&throttle) != 0.0f ? (reverse ? _vehicle_gear_reverse : _vehicle_gear_1st) : m_engine.gear);
    tank_update_differential(tank_definition, m_steering, reverse, &m_differential);
}

bool c_vehicle_type_revenant::should_override_deactivation(long vehicle_index)
{
    vector3d throttle;
    return m_engine.gear != _vehicle_gear_parking || magnitude_squared3d(tank_calculate_throttle(vehicle_index, &throttle)) != 0.0f;
}

void c_vehicle_type_revenant::deplete_function_variables(long vehicle_index)
{
    vehicle_degrade_variable(&m_hover);
    vehicle_engine_deplete_function_variables(&m_engine);
}

void c_vehicle_type_revenant::update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    s_vehicle_revenant_definition const * type_definition = vehicle_get_revenant_definition(vehicle->definition_index);
    s_vehicle_human_tank_definition const * tank_definition = type_definition;
    s_havok_vehicle_physics_definition const * physics = instance->physics;
    float const antigrav_fraction = vehicle->seat_power[0];

    vector3d magic_force = *global_zero_vector3d;
    vector3d magic_torque = *global_zero_vector3d;
    physics_variable_speed slide = type_definition->slide;

    vector3d throttle3d;
    tank_calculate_throttle(vehicle_index, &throttle3d);
    float throttle = magnitude3d(&throttle3d);

    scout_update_physics(
        vehicle_index,
        &type_definition->speed,
        &slide,
        instance,
        &instance->transform.forward,
        &instance->transform.up,
        &throttle3d,
        m_hover,
        m_steering,
        antigrav_fraction,
        type_definition->drag_coeficient,
        type_definition->constant_deceleration,
        type_definition->torque_scale,
        type_definition->specific_type == s_vehicle_revenant_definition::_specific_type_hover_craft,
        type_definition->specific_type == s_vehicle_revenant_definition::_specific_type_ghost,
        &magic_force,
        &magic_torque);

    scout_build_anti_gravity_points(vehicle_index, physics, antigrav_fraction, instance);

    vehicle_engine_update(
        vehicle_index,
        &m_engine,
        &tank_definition->engine,
        throttle < 1.0f ? throttle : 1.0f,
        vehicle_engine_get_desired_gear(
            &m_engine,
            &tank_definition->engine,
            throttle < 1.0f ? throttle : 1.0f,
            false,
            vehicle->motion_control_unit_index != NONE,
            true),
        false);

    tank_update_friction_velocity_and_treads(
        tank_definition,
        m_differential,
        &m_engine,
        &m_left_tread,
        &m_right_tread,
        instance);

    havok_vehicle_physics_update(
        vehicle_index,
        instance,
        m_stop_counter.calculate_fraction(vehicle_index),
        true,
        0,
        0,
        0);

    havok_vehicle_physics_post_update(vehicle_index, instance);
    vehicle_update_antigravity_hover(instance, &m_hover);
    vehicle_engine_post_physics_update(&m_engine, &tank_definition->engine, instance);
    m_stop_counter.update(vehicle_index, throttle, false);
}

bool c_vehicle_type_revenant::is_stopped(long vehicle_index)
{
    float stopping_fraction = m_stop_counter.calculate_fraction(vehicle_index);
    return stopping_fraction == 1.0f;
}

bool c_vehicle_type_revenant::compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    s_vehicle_revenant_definition const * type_definition = vehicle_get_revenant_definition(vehicle->definition_index);
    s_vehicle_human_tank_definition const * tank_definition = type_definition;

    bool found = true;
    switch (function)
    {
        case _string_id_engine_power:
            *magnitude = tank_compute_value_engine_rpm(&m_engine, &tank_definition->engine);
            if (vehicle->seat_power[0] <= 0.0f)
            {
                *magnitude = 0.0f;
                *force_active = false;
            }
            else
            {
                *force_active = true;
            }
            break;

        case _string_id_engine_rpm:
            *magnitude = tank_compute_value_engine_rpm(&m_engine, &tank_definition->engine);
            break;

        case _string_id_tread_grind:
            *magnitude = tank_compute_value_tread_grind(&m_engine, tank_definition, m_differential);
            break;

        case _string_id_left_tread_position:
            *magnitude = vehicle_function_safe_divide(m_left_tread, tank_definition->wheel_circumference);
            break;

        case _string_id_right_tread_position:
            *magnitude = vehicle_function_safe_divide(m_right_tread, tank_definition->wheel_circumference);
            break;

        case _string_id_left_tread_velocity:
            *magnitude = tank_compute_value_tread_velocity(tank_definition, &m_engine, m_differential, _tank_tread_left);
            break;

        case _string_id_right_tread_velocity:
            *magnitude = tank_compute_value_tread_velocity(tank_definition, &m_engine, m_differential, _tank_tread_right);
            break;

        default:
            found = false;
            break;
    }

    return found;
}

s_vehicle_engine const * c_vehicle_type_revenant::get_engine(long vehicle_index) const
{
    return &m_engine;
}

/* ---------- private code */
