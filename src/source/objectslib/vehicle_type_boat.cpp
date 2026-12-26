/* ---------- headers */

#include <math.h>
#include <stddef.h>

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\boat_engine_definitions.h"
#include "omaha\physics\havok_vehicle_physics.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_boat_definitions.h"
#include "omaha\units\vehicle_engine.h"
#include "omaha\units\vehicle_engine_definitions.h"
#include "omaha\units\vehicle_type_boat.h"
#include "omaha\units\vehicle_utilities.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

enum
{
    k_function_steering = 157,
    k_function_speed_absolute = 500,
    k_function_front_left_tire_velocity = 514,
    k_function_front_right_tire_velocity = 515,
    k_function_back_left_tire_velocity = 516,
    k_function_back_right_tire_velocity = 517,
    k_function_engine_cruising = 521,
    k_function_engine_rpm = 522,
    k_function_engine_power = 540,
};

/* ---------- prototypes */

static vector3d const * calculate_throttle(long vehicle_index, vector3d * throttle);

/* ---------- public code */

void c_vehicle_type_boat::reset(long vehicle_index)
{
    vehicle_engine_reset(&m_engine);
    m_turn = 0.0f;
    m_reverse = false;
    m_boat_engine_state = 0.0f;
}

void c_vehicle_type_boat::adjust_gravity(long vehicle_index, float * gravity_acceleration)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    s_vehicle_boat_definition const * definition = vehicle_get_boat_definition(vehicle->definition_index);

    *gravity_acceleration *= definition->gravity_scale;
}

void c_vehicle_type_boat::update_control(long vehicle_index)
{
    vehicle_datum * vehicle = vehicle_get(vehicle_index);
    s_vehicle_boat_definition const * definition = vehicle_get_boat_definition(vehicle->definition_index);
    vector3d throttle;
    bool force_boost = false;

    if (definition->pegs_throttle())
    {
        vehicle->control_direction = *global_forward3d;
        vehicle->boost = 1.0f;
        vehicle->m_unknown_284 = 1.0f;
        force_boost = true;
        throttle = *global_forward3d;
    }
    else
    {
        calculate_throttle(vehicle_index, &throttle);
    }

    vehicle_update_boost(vehicle_index, force_boost);

    if (definition->use_tank_controls())
    {
        float steering;
        bool reverse;
        bool throttle_active;

        vehicle_compute_tank_controls(vehicle_index, false, &throttle, definition->forward_arc, 1.0f, m_reverse, false, &steering, &reverse, &throttle_active);
        if (reverse)
        {
            m_engine.gear = _vehicle_gear_reverse;
        }
        m_reverse = reverse;
        vehicle_apply_steering_definition(&definition->steering, &steering);
        vehicle_apply_turning_definition(&definition->turning, reverse, steering, &m_turn);
    }
    else
    {
        bool was_reverse = dot_product3d(&vehicle->linear_velocity, &vehicle->forward) < 0.0f;

        vehicle_update_brake(vehicle_index);
        vehicle_update_control_classic(vehicle_index, &vehicle->forward, &vehicle->up, throttle.i, throttle.j, &definition->steering, &definition->turning, NULL, NULL, was_reverse, false, &m_turn, NULL, NULL);
        m_reverse = throttle.i < 0.0f;
        if (was_reverse != m_reverse)
        {
            m_turn = 0.0f;
        }
    }
}

void c_vehicle_type_boat::update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    s_vehicle_boat_definition const * definition = vehicle_get_boat_definition(vehicle->definition_index);
    float throttle = definition->pegs_throttle() ? 1.0f : vehicle_compute_throttle1d(vehicle_index);

    if (definition->use_tank_controls())
    {
        vector3d throttle_vector = vehicle->control_direction;
        calculate_throttle(vehicle_index, &throttle_vector);
        throttle = magnitude3d(&throttle_vector);
    }

    throttle = (m_reverse ? -1.0f : 1.0f) * fabs(throttle);

    m_braking_counter.update(vehicle_index);
    bool braking = m_braking_counter.is_braking(vehicle_index);

    vehicle_engine_update(
        vehicle_index,
        &m_engine,
        &definition->engine,
        throttle,
        vehicle_engine_get_desired_gear(&m_engine, &definition->engine, throttle, braking, vehicle->motion_control_unit_index != NONE, false),
        braking);

    float wheel_ground_speed = braking ? 0.0f : vehicle_engine_get_wheel_ground_speed(&m_engine, &definition->engine);

    update_friction_points(vehicle_index, instance, m_turn, wheel_ground_speed, braking);
    update_antigravity_points(vehicle_index, instance);
    havok_vehicle_physics_update(vehicle_index, instance, 0.0f, true, NULL, NULL, NULL);
    havok_vehicle_physics_post_update(vehicle_index, instance);
    vehicle_engine_post_physics_update(&m_engine, &definition->engine, instance);

    if (definition->boat_engines.count != 0)
    {
        boat_engine_update(
            vehicle_index,
            m_turn,
            instance->inverse_mass,
            throttle,
            &instance->inertia_tensor,
            &instance->center_of_mass,
            &instance->world_matrix,
            static_cast<s_boat_engine_definition const *>(tag_block_get_element_with_size(&definition->boat_engines, 0, sizeof(s_boat_engine_definition))),
            &m_boat_engine_state);
    }
}

bool c_vehicle_type_boat::should_override_deactivation(long vehicle_index)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);

    return vehicle->seat_power[0] != 0.0f;
}

bool c_vehicle_type_boat::compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    s_vehicle_boat_definition const * definition = vehicle_get_boat_definition(vehicle->definition_index);
    bool found = true;

    switch (function)
    {
    case k_function_steering:
        *magnitude = normalize_and_clamp_linear(definition->turning.turn.minimum_position, definition->turning.turn.maximum_position, m_turn, true);
        break;

    case k_function_engine_power:
        *magnitude = vehicle_function_safe_divide(m_engine.engine_angular_velocity, definition->engine.engine_max_angular_velocity);
        *magnitude *= vehicle_engine_get_rpm_function_scale(&m_engine);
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

    case k_function_speed_absolute:
        {
            float maximum_ground_speed = vehicle_get_gear_ratio(&m_engine, &definition->engine, static_cast<short>(definition->engine.gears.count - 1)) * definition->engine.engine_max_angular_velocity;
            float ground_speed = vehicle_engine_get_wheel_ground_speed(&m_engine, &definition->engine);
            *magnitude = vehicle_function_safe_divide(fabs(ground_speed), fabs(maximum_ground_speed));
        }
        break;

    case k_function_engine_rpm:
        *magnitude = vehicle_function_safe_divide(m_engine.engine_angular_velocity, definition->engine.engine_max_angular_velocity);
        *magnitude *= vehicle_engine_get_rpm_function_scale(&m_engine);
        break;

    case k_function_engine_cruising:
        *magnitude = PIN(1.0f - m_engine.cruising_to_loaded_transition, 0.0f, 1.0f) * vehicle_function_safe_divide(m_engine.engine_angular_velocity, definition->engine.engine_max_angular_velocity);
        break;

    case k_function_front_left_tire_velocity:
    case k_function_front_right_tire_velocity:
    case k_function_back_left_tire_velocity:
    case k_function_back_right_tire_velocity:
        if (m_braking_counter.is_braking(vehicle_index) || vehicle->flags.test(_vehicle_control_jump_bit))
        {
            *magnitude = 0.0f;
        }
        else
        {
            *magnitude = vehicle_function_safe_divide(fabs(m_engine.engine_angular_velocity), fabs(definition->engine.engine_max_angular_velocity));
        }
        break;

    default:
        found = false;
        break;
    }

    return found;
}

s_vehicle_engine const * c_vehicle_type_boat::get_engine(long vehicle_index) const
{
    return &m_engine;
}

/* ---------- private code */

static vector3d const * calculate_throttle(long vehicle_index, vector3d * throttle)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    scale_vector3d(&vehicle->control_direction, vehicle->seat_power[0], throttle);
    return throttle;
}
