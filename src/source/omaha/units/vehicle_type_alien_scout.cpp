/* ---------- headers */

#include "omaha\units\vehicle_type_alien_scout.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\color_math.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\physics\havok_vehicle_physics.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"
#include "omaha\effects\effects.h"
#include "omaha\units\vehicle_definitions.h"
#include "omaha\units\vehicle_scout_utilities.h"
#include "omaha\units\vehicle_utilities.h"

/* ---------- constants */

#ifndef TAG_GET
#define TAG_GET(group_tag, type, index) static_cast<type const *>(tag_get((group_tag), (index)))
#endif

/* ---------- definitions */

/* ---------- prototypes */

extern float fmod(float x, float y);

/* ---------- globals */

extern rgb_color const * global_real_rgb_black;

/* ---------- public code */

void c_vehicle_type_alien_scout::reset(long vehicle_index)
{
    m_turn_animation_id.clear();
    m_gear_position = 0.0f;
    m_steering = 0.0f;
    m_turn = 0.0f;
}

void c_vehicle_type_alien_scout::adjust_gravity(long vehicle_index, float * gravity_acceleration)
{
}

void c_vehicle_type_alien_scout::update_control(long vehicle_index)
{
    vehicle_datum * vehicle = vehicle_get(vehicle_index);
    s_vehicle_alien_scout_definition const * type_definition = vehicle_get_alien_scout_definition(vehicle->definition_index);

    vehicle_update_brake(vehicle_index);
    vehicle_update_boost(vehicle_index, false);

    if (type_definition->slide.maximum_forward_speed > 0.0f)
    {
        vehicle->control_direction.j *= interpolate_linear(
            1.0f,
            type_definition->slide_speed_at_top_speed / type_definition->slide.maximum_forward_speed,
            unit_compute_boost_fraction(vehicle_index));
    }

    m_steering = vehicle_update_control_classic(
        vehicle_index,
        &vehicle->forward,
        &vehicle->up,
        vehicle->control_direction.i,
        vehicle->control_direction.j,
        &type_definition->steering,
        NULL,
        NULL,
        NULL,
        false,
        false,
        NULL,
        NULL,
        NULL);

    vehicle_animation_steering_position_update(
        vehicle_index,
        &type_definition->steering_animation,
        m_steering,
        &m_turn,
        true);
}

bool c_vehicle_type_alien_scout::should_override_deactivation(long vehicle_index)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    return vehicle->seat_power[0] != 0.0f;
}

void c_vehicle_type_alien_scout::deplete_function_variables(long vehicle_index)
{
    vehicle_degrade_variable(&m_hover);
    vehicle_degrade_variable(&m_engine_function_velocity);
    vehicle_degrade_variable(&m_boost_function_velocity);
    vehicle_degrade_variable(&m_turn);
}

void c_vehicle_type_alien_scout::update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance)
{
    vehicle_datum * vehicle = vehicle_get(vehicle_index);
    vehicle_definition const * vehicle_def = TAG_GET(VEHICLE_DEFINITION_TAG, ::vehicle_definition, vehicle->definition_index);
    s_vehicle_alien_scout_definition const * type_definition = vehicle_get_alien_scout_definition(vehicle->definition_index);
    s_havok_vehicle_physics_definition const * physics = &vehicle_def->havok_vehicle_physics;
    float const antigrav_fraction = vehicle->seat_power[0];

    vector3d magic_force = *global_zero_vector3d;
    vector3d magic_torque = *global_zero_vector3d;
    physics_variable_speed slide = type_definition->slide;

    vector3d throttle;
    compute_throttle(vehicle_index, &throttle);

    scout_update_physics(
        vehicle_index,
        &type_definition->speed,
        &slide,
        instance,
        &instance->transform.forward,
        &instance->transform.up,
        &throttle,
        m_hover,
        m_steering,
        antigrav_fraction,
        type_definition->drag_coeficient,
        type_definition->constant_deceleration,
        type_definition->torque_scale,
        type_definition->specific_type == s_vehicle_alien_scout_definition::_specific_type_hover_craft,
        type_definition->specific_type == s_vehicle_alien_scout_definition::_specific_type_ghost,
        &magic_force,
        &magic_torque);

    scout_build_anti_gravity_points(vehicle_index, physics, antigrav_fraction, instance);
    instance->steering = m_steering;

    havok_vehicle_physics_update(vehicle_index, instance, 0.0f, true, &magic_force, &magic_torque, NULL);
    havok_vehicle_physics_post_update(vehicle_index, instance);
    vehicle_update_antigravity_hover(instance, &m_hover);

    scout_update_engine_functions(
        vehicle_index,
        &type_definition->engine_function_definition,
        &type_definition->contrail_function_definition,
        type_definition->gear_cycle_rate_max,
        type_definition->gear_cycle_rate_min,
        &throttle,
        &instance->transform.forward,
        &instance->world_matrix.forward,
        m_hover,
        &m_engine_function_velocity,
        &m_engine_function_position,
        &m_boost_function_velocity,
        &m_gear_position);
}

bool c_vehicle_type_alien_scout::physics_disabled(long vehicle_index)
{
    object_datum const * vehicle = static_cast<object_datum const *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    return vehicle->object.damage_flags.test(_object_dead_bit);
}

void c_vehicle_type_alien_scout::create_effects(long vehicle_index)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    vehicle_definition const * vehicle_def = TAG_GET(VEHICLE_DEFINITION_TAG, ::vehicle_definition, vehicle->definition_index);

    if (vehicle_def->special_effect.index != NONE)
    {
        if (vehicle->seat_power[0] > 0.0f)
        {
            object_marker thrusters[16];
            long thruster_count = object_get_markers_by_string_id(vehicle_index, _string_id_hover_thrusters, thrusters, NUMBEROF(thrusters));
            float boost_scale = unit_compute_boost_fraction(vehicle_index);

            for (long thruster_index = 0; thruster_index < thruster_count; thruster_index++)
            {
                object_marker const * thruster = &thrusters[thruster_index];
                collision_result collision;
                vector3d direction;

#line 202 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\vehicle_type_alien_scout.cpp"
                _random_vector_in_cone3d(get_local_random_seed_address(), NULL, __FILE__, __LINE__, &thruster->matrix.forward, 0.0f, 15.0f, &direction);

                vector3d vector;
                scale_vector3d(&direction, 1.0f, &vector);

                if (collision_test_vector(_collision_test_environment_flags, &thruster->matrix.position, &vector, vehicle_index, NONE, &collision))
                {
                    float effect_intensity = PIN((1.0f - collision.t) * vehicle->seat_power[0] * (-thruster->matrix.forward.k), 0.0f, 1.0f);

                    if (effect_intensity > 0.0f)
                    {
                        effect_vector_field empty_vector_field = { NULL };
                        s_effect_vector effect_vectors[k_common_effect_vector_count + 1];

                        real_point3d midpoint;
                        midpoint.x = (collision.point.x + thruster->matrix.position.x) * 0.5f;
                        midpoint.y = (collision.point.y + thruster->matrix.position.y) * 0.5f;
                        midpoint.z = (collision.point.z + thruster->matrix.position.z) * 0.5f;

                        vector3d normalized_direction = direction;
                        normalize3d_with_default(&normalized_direction, global_down3d);

                        build_common_effect_vectors(&collision.point, &normalized_direction, &collision.plane.n, effect_vectors);
                        effect_vectors[k_common_effect_vector_count].name = _string_id_midpoint;
                        effect_vectors[k_common_effect_vector_count].position = midpoint;
                        reflect_vector3d(&normalized_direction, &collision.plane.n, &effect_vectors[k_common_effect_vector_count].forward);

                        effect_new_unattached_from_markers_ex(
                            vehicle_def->special_effect.index,
                            NULL,
                            _string_id_empty_string,
                            NULL,
                            NUMBEROF(effect_vectors),
                            effect_vectors,
                            NULL,
                            &vehicle->location,
                            effect_intensity,
                            boost_scale,
                            global_real_rgb_black,
                            &empty_vector_field,
                            0,
                            _effect_deterministic);
                    }
                }
            }
        }
    }
}

bool c_vehicle_type_alien_scout::compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    vehicle_definition const * vehicle_def = TAG_GET(VEHICLE_DEFINITION_TAG, ::vehicle_definition, vehicle->definition_index);
    s_vehicle_alien_scout_definition const * type_definition = vehicle_get_alien_scout_definition(vehicle->definition_index);

    bool found = true;

    switch (function)
    {
    case _string_id_steering:
        *magnitude = normalize_and_clamp_linear(
            -type_definition->steering_animation.interpolation_max_angle,
            type_definition->steering_animation.interpolation_max_angle,
            m_turn,
            true);
        break;

    case _string_id_gear_position:
        *magnitude = m_gear_position;
        break;

    case _string_id_hover:
        *magnitude = m_hover;
        break;

    case _string_id_engine_power:
        *magnitude = m_engine_function_velocity;
        break;

    case _string_id_wingtip_contrail:
        *magnitude = m_boost_function_velocity * unit_compute_boost_fraction(vehicle_index);
        break;

    case _string_id_anti_gravity_engine_position:
        if (type_definition->engine_function_definition.maximum_function_speed - type_definition->engine_function_definition.minimum_function_speed > k_valid_real_epsilon)
        {
            vector3d throttle;
            compute_throttle(vehicle_index, &throttle);

            float position = static_cast<float>(game_time_get()) * game_tick_length() * type_definition->engine_function_definition.minimum_function_speed + m_engine_function_position;
            position = fmod(position, 1.0f);
            *magnitude = fmod(position, 1.0f);
        }
        break;

    case _string_id_anti_gravity_strength:
        if (vehicle_def->object.model.index != NONE)
        {
            *magnitude = vehicle->mean_antigrav_fraction;
        }
        break;

    default:
        found = false;
        break;
    }

    return found;
}

/* ---------- private code */

void c_vehicle_type_alien_scout::compute_throttle(long vehicle_index, vector3d * throttle)
{
    vehicle_datum const * vehicle = vehicle_get(vehicle_index);
    s_vehicle_alien_scout_definition const * type_definition = vehicle_get_alien_scout_definition(vehicle->definition_index);

    if (type_definition->specific_type == s_vehicle_alien_scout_definition::_specific_type_hover_craft)
    {
        *throttle = vehicle->control_direction;
        throttle->j = 0.0f;
    }
    else
    {
        vehicle_compute_relative_throttle(vehicle_index, throttle);
    }
}
