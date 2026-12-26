/* ---------- headers */

#include "omaha\units\vehicle_type_guardian.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\physics\havok_vehicle_physics.h"
#include "omaha\physics\havok_vehicle_physics_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_definitions.h"
#include "omaha\units\vehicle_utilities.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

enum
{
    _anti_gravity_point_definition_gets_damage_from_region_bit = 0,
    _model_state_default = 0,
    k_number_of_model_states = 5
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\vehicle_type_guardian.cpp"

/* ---------- definitions */

/* ---------- prototypes */

extern void vehicle_compute_relative_throttle(long vehicle_index, vector3d * throttle);
extern float unit_compute_boost_fraction(long unit_index);
extern float calculate_acceleration_magnitude(bool, bool, float, float, float, float, float, float, float, bool, float *);
extern vector3d * matrix4x3_inverse_transform_vector(real_matrix4x3 const * matrix, vector3d const * vector, vector3d * result);
extern void quaternion_to_angle_and_vector(real32_quaternion const * quaternion, float * angle, vector3d * axis);
extern matrix3x3 * matrix3x3_transpose(matrix3x3 const * matrix, matrix3x3 * result);
extern real32_quaternion * matrix3x3_rotation_to_quaternion(matrix3x3 const * __restrict matrix, real32_quaternion * __restrict quaternion);

/* ---------- globals */

/* ---------- public code */

void c_vehicle_type_guardian::reset(long vehicle_index)
{
    m_steering = 0.0f;
    m_auto_turret.reset();
}

void c_vehicle_type_guardian::update_control(long vehicle_index)
{
    s_vehicle_guardian_definition const *type_definition = get_type_definition(vehicle_index);
    vehicle_datum const *vehicle = vehicle_get(vehicle_index);
    vehicle_update_brake(vehicle_index);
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
}

bool c_vehicle_type_guardian::should_override_deactivation(long vehicle_index)
{
    vehicle_datum const *vehicle = vehicle_get(vehicle_index);
    return m_hover != 0.0f || vehicle->seat_power[0] != 0.0f;
}

void c_vehicle_type_guardian::deplete_function_variables(long vehicle_index)
{
    vehicle_degrade_variable(&m_hover);
}

void c_vehicle_type_guardian::update_physics(long vehicle_index, s_havok_vehicle_physics_instance *instance)
{
    s_vehicle_guardian_definition const *type_definition = get_type_definition(vehicle_index);
    vehicle_datum const *vehicle = vehicle_get(vehicle_index);
    vehicle_definition const *vehicle_definition = static_cast< ::vehicle_definition const *>(tag_get(VEHICLE_DEFINITION_TAG, vehicle->definition_index));
    float const antigrav_fraction = vehicle->seat_power[0];
    float const power = vehicle->seat_power[0];
    float const dt = game_tick_length();

    real_vector3d magic_force = *global_zero_vector3d;
    real_vector3d magic_torque = *global_zero_vector3d;

    real_vector3d local_translational_velocity;
    real_vector3d angular_velocity;
    real_vector3d local_angular_velocity;
    real_vector3d translational_velocity;
    object_get_localized_velocities(vehicle_index, &translational_velocity, &angular_velocity, &local_translational_velocity, &local_angular_velocity);

    if (power == 1.0f && reinterpret_cast<s_object_data const *>(vehicle)->havok_component_index != NONE)
    {
        c_havok_component *havok_component = get_havok_component(reinterpret_cast<s_object_data const *>(vehicle)->havok_component_index);
        long rigid_body_index = havok_component->get_object_postion_controlling_rigid_body_index();
        if (rigid_body_index != NONE)
        {
            float const k_maximum_angular_acceleration = 6.36f * k_pi;
            float const k_maximum_angular_velocity = 2.0f * k_pi;

            real_matrix3x3 desired_rotation;
            desired_rotation.forward = reinterpret_cast<s_unit_data_offsets const *>(vehicle)->throttle;
            desired_rotation.forward.k = 0.0f;
            normalize3d_with_default(&desired_rotation.forward, global_forward3d);
            desired_rotation.up = *global_up3d;
            cross_product3d(&desired_rotation.up, &desired_rotation.forward, &desired_rotation.left);

            real_matrix3x3 current_rotation;
            matrix3x3_transpose(&instance->world_matrix.matrix3x3, &current_rotation);

            real_matrix3x3 rotation;
            matrix3x3_multiply(&desired_rotation, &current_rotation, &rotation);

            real_quaternion rotation_quaternion;
            matrix3x3_rotation_to_quaternion(&rotation, &rotation_quaternion);

            float angle;
            real_vector3d axis;
            quaternion_to_angle_and_vector(&rotation_quaternion, &angle, &axis);

            float const velocity_in_direction = dot_product3d(&angular_velocity, &axis);

            float effect_scale;
            float const acceleration_magnitude = calculate_acceleration_magnitude(false, false, instance->inverse_mass, angle, k_maximum_angular_acceleration, velocity_in_direction, k_maximum_angular_velocity, 0.0f, 0.0f, false, &effect_scale);

            add_vectors3d(&angular_velocity, &local_angular_velocity, &angular_velocity);
            point_from_line3d(reinterpret_cast<real_point3d const *>(&angular_velocity), &axis, type_definition->torque_scale * acceleration_magnitude, reinterpret_cast<real_point3d *>(&angular_velocity));
            havok_component->set_rigid_body_angular_velocity(rigid_body_index, &angular_velocity);
            subtract_vectors3d(&angular_velocity, &local_angular_velocity, &angular_velocity);
        }
    }

    real_point3d antigravity_force_position;
    real_vector3d throttle;
    vehicle_compute_relative_throttle(vehicle_index, &throttle);

    {
        real_vector3d velocity;
        matrix4x3_inverse_transform_vector(&instance->world_matrix, &translational_velocity, &velocity);

        float boost_power = 1.0f;
        if (vehicle->flags.test(_vehicle_boosting_bit))
        {
            boost_power = 1.0f + unit_compute_boost_fraction(vehicle_index) * (reinterpret_cast<unit_definition const *>(vehicle_definition)->unit.boost_peak_power - 1.0f);
        }

        float top_speed;
        float acceleration_limit;
        real_vector3d desired_velocity;
        {
            float throttle_angle = arctangent(throttle.j, throttle.i);
            float x = (k_quarter_circle - fabs(throttle_angle)) / k_quarter_circle;
            float x_abs = fabs(x);
            float y = (throttle_angle > 0.0f ? 1.0f : -1.0f) * (1.0f - x_abs);
            float y_abs = fabs(y);
            bool const positive_x = x > 0.0f;
            bool const positive_y = y > 0.0f;
            float x_speed = positive_x ? type_definition->speed.maximum_forward_speed : type_definition->speed.maximum_reverse_speed;
            float y_speed = positive_y ? type_definition->slide.maximum_forward_speed : type_definition->slide.maximum_reverse_speed;
            top_speed = (x_abs * x_speed + y_abs * y_speed) * boost_power;
            scale_vector3d(&throttle, top_speed, &desired_velocity);
        }

        real_vector3d desired_acceleration;
        subtract_vectors3d(&desired_velocity, &velocity, &desired_acceleration);
        scale_vector3d(&desired_acceleration, 1.0f / dt, &desired_acceleration);
        desired_acceleration.k = 0.0f;

        {
            bool accelerate = vehicle->control_direction.i != 0.0f || vehicle->control_direction.j != 0.0f;
            float acceleration_angle = accelerate
                ? arctangent(desired_velocity.j, desired_velocity.i)
                : arctangent(-desired_acceleration.j, -desired_acceleration.i);
            float x = (k_quarter_circle - fabs(acceleration_angle)) / k_quarter_circle;
            float x_abs = fabs(x);
            float y = (acceleration_angle > 0.0f ? 1.0f : -1.0f) * (1.0f - x_abs);
            float y_abs = fabs(y);
            float x_acceleration = accelerate ? type_definition->speed.acceleration : type_definition->speed.deceleration;
            float y_acceleration = accelerate ? type_definition->slide.acceleration : type_definition->slide.deceleration;
            acceleration_limit = x_abs * x_acceleration + y_abs * y_acceleration;
            acceleration_limit *= boost_power;
            limit3d(&desired_acceleration, acceleration_limit);
        }

        matrix4x3_transform_vector(&instance->world_matrix, &desired_acceleration, &desired_acceleration);
        point_from_line3d(reinterpret_cast<real_point3d const *>(&magic_force), &desired_acceleration, instance->inverse_mass, reinterpret_cast<real_point3d *>(&magic_force));
    }

    {
        object_region_information *region_information;
        char *region_permutation_indices;
        long region_count;
        object_get_region_information(vehicle_index, &region_count, &region_permutation_indices, &region_information);

        assert_tag_debug_untracked_jul_11_2011(237, VALID_COUNT(instance->physics->anti_gravity_points.count, NUMBEROF(instance->anti_gravity_points)));
        for (long anit_gravity_point_index = 0; anit_gravity_point_index < instance->physics->anti_gravity_points.count; anit_gravity_point_index++)
        {
            s_anti_gravity_vehicle_physics_point_datum *anti_gravity_point = &instance->anti_gravity_points[anit_gravity_point_index];
            s_anti_gravity_point_definition const *anti_gravity_point_definition = static_cast<s_anti_gravity_point_definition const *>(tag_block_get_element_with_size(&instance->physics->anti_gravity_points, anit_gravity_point_index, sizeof(s_anti_gravity_point_definition)));
            anti_gravity_point->antigrav_fraction = antigrav_fraction;
            if (TEST_BIT(anti_gravity_point_definition->flags, _anti_gravity_point_definition_gets_damage_from_region_bit) && VALID_INDEX(anti_gravity_point_definition->runtime_damage_source_region_index, region_count))
            {
                long region_state = static_cast<char>(region_information[anti_gravity_point_definition->runtime_damage_source_region_index].pad0[1]);
                assert_tag_debug_untracked_jul_11_2011(250, VALID_INDEX(region_state, k_number_of_model_states));
                anti_gravity_point->antigrav_error = anti_gravity_point_definition->damage_error[static_cast<size_t>(region_state)];
            }
            else
            {
                anti_gravity_point->antigrav_error = anti_gravity_point_definition->damage_error[_model_state_default];
            }
        }
    }

    instance->steering = m_steering;

    point_from_line3d(&instance->center_of_mass, &instance->world_matrix.up, type_definition->anti_gravity_force_center_of_mass_z_offset, &antigravity_force_position);

    havok_vehicle_physics_update(vehicle_index, instance, 0.0f, true, &magic_force, &magic_torque, &antigravity_force_position);
    havok_vehicle_physics_post_update(vehicle_index, instance);
    vehicle_update_antigravity_hover(instance, &m_hover);
}

bool c_vehicle_type_guardian::kills_riders_at_terminal_velocity(void)
{
    return false;
}

bool c_vehicle_type_guardian::physics_disabled(long vehicle_index)
{
    vehicle_datum const *vehicle = vehicle_get(vehicle_index);
    return reinterpret_cast<s_object_data const *>(vehicle)->damage_flags.test(_object_dead_bit);
}

bool c_vehicle_type_guardian::vector_is_upsides_down(long vehicle_index, vector3d const *vector)
{
    return false;
}

bool c_vehicle_type_guardian::compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active)
{
    return false;
}

s_vehicle_guardian_definition const *c_vehicle_type_guardian::get_type_definition(long vehicle_index)
{
    vehicle_datum const *vehicle = vehicle_get(vehicle_index);
    s_vehicle_guardian_definition const *type_definition = vehicle_get_guardian_definition(vehicle->definition_index);
    return type_definition;
}

void c_vehicle_type_guardian::handle_deleted_object(long vehicle_index, long deleted_object_index)
{
    m_auto_turret.handle_deleted_object(vehicle_index, deleted_object_index);
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
