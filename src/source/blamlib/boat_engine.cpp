/* ---------- headers */

#include "blamlib\boat_engine.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\boat_engine_definitions.h"
#include "omaha\physics\water_physics.h"
#include "omaha\render\render_debug.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_definitions.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern vector3d * multiply_vectors3d(vector3d const * a, vector3d const * b, vector3d * result);
extern void angular_accelerate_to_position(vector3d * current_direction, vector3d const * desired_direction, float time_step, vector3d * angular_velocity, float maximum_velocity, float maximum_acceleration, bool clamp_velocity);

/* ---------- globals */

static float g_boat_engine_turn_scale = 1.0f;

/* ---------- public code */

void boat_engine_update(
    long object_index,
    float steering_angle,
    float mass,
    float throttle,
    matrix3x3 const * inertia_tensor,
    real_point3d const * center_of_mass,
    real_matrix4x3 const * matrix,
    s_boat_engine_definition const * engine_definition,
    float * out_submerged_fraction)
{
    vehicle_datum * unit_datum = vehicle_get(object_index);
    vehicle_definition const * boat_def = static_cast<vehicle_definition const *>(tag_get(VEHICLE_DEFINITION_TAG, unit_datum->definition_index));
    float period = game_tick_length();
    float boost_factor = 1.0f;
    *out_submerged_fraction = 1.0f;

    if (unit_datum->flags.test(_vehicle_boosting_bit))
    {
        boost_factor = 1.0f + unit_compute_boost_fraction(object_index) * (reinterpret_cast<unit_definition const *>(boat_def)->unit.boost_peak_power - 1.0f);
    }

    object_marker marker;
    object_get_markers_by_string_id(object_index, engine_definition->propeller_marker_name, &marker, 1);

    steering_angle = PIN(steering_angle, -k_quarter_circle, k_quarter_circle);
    steering_angle *= g_boat_engine_turn_scale;

    vector3d push_direction = marker.matrix.forward;
    real_point3d propeller_location = marker.matrix.position;

    rotate_vector_about_axis(&push_direction, &matrix->up, sine(-steering_angle), cosine(-steering_angle));
    normalize3d(&push_direction);
    negate_vector3d(&push_direction, &push_direction);

    float water_scale = boost_factor;
    if (boost_factor > 1.0f)
    {
        throttle = 1.0f;
    }

    s_water_physics_test_vector_result intersection;
    vector3d propeller_ray;
    scale_vector3d(&matrix->up, -engine_definition->propeller_radius, &propeller_ray);
    if (water_physics_test_vector_solid(&marker.matrix.position, &propeller_ray, &intersection))
    {
        *out_submerged_fraction = intersection.t;
    }

    if (boat_def->havok_vehicle_physics.boat_physics > 0.0f)
    {
        vector3d ray_direction;
        scale_vector3d(&matrix->up, -1.0f, &ray_direction);

        real_point3d ray_origin;
        point_from_line3d(&marker.matrix.position, &matrix->up, -0.5f * engine_definition->propeller_radius, &ray_origin);

        float extruded_t;
        if (water_physics_test_extruded_water(
            object_index,
            boat_def->havok_vehicle_physics.boat_physics,
            &ray_origin,
            &ray_direction,
            0.5f * engine_definition->propeller_radius,
            &extruded_t))
        {
            *out_submerged_fraction = CEILING(*out_submerged_fraction, 1.0f - extruded_t);
        }
    }

    water_scale *= interpolate_linear(1.0f, engine_definition->out_of_water_thrust_scale, *out_submerged_fraction);

    if (debug_objects && debug_objects_vehicle_physics)
    {
        real_point3d hit_point;
        point_from_line3d(&marker.matrix.position, &propeller_ray, *out_submerged_fraction, &hit_point);
        render_debug_vector(false, &marker.matrix.position, &propeller_ray, 1.0f, global_real_argb_cyan);
        render_debug_point(false, &hit_point, 0.5f, (*out_submerged_fraction == 1.0f) ? global_real_argb_grey : global_real_argb_blue);
    }

    throttle *= water_scale;

    {
        vector3d vel_delta;
        vector3d added_angular_velocity;
        vector3d initial_linear_velocity;
        vector3d raw_angular_velocity;
        object_get_localized_velocities(object_index, &vel_delta, &added_angular_velocity, &initial_linear_velocity, &raw_angular_velocity);

        if (!engine_definition->flags.test(s_boat_engine_definition::_boat_flag_0))
        {
            vector3d water_force;
            scale_vector3d(&push_direction, engine_definition->linear_acceleration * period * throttle * mass, &water_force);
            push_direction.k = -fabs(push_direction.k);

            if (mass > k_real_epsilon)
            {
                float mass_scale = 1.0f / mass;
                vector3d inertia_inv;
                set_real_vector3d(
                    &inertia_inv,
                    1.0f / inertia_tensor->n[0][0],
                    1.0f / inertia_tensor->n[1][1],
                    1.0f / inertia_tensor->n[2][2]);

                point_from_line3d(reinterpret_cast<real_point3d const *>(&vel_delta), &water_force, mass_scale, reinterpret_cast<real_point3d *>(&vel_delta));

                vector3d torque_arm;
                vector_from_points3d(center_of_mass, &propeller_location, &torque_arm);

                vector3d thrust_torque;
                cross_product3d(&torque_arm, &water_force, &thrust_torque);

                vector3d scaled_local_torque;
                matrix4x3_inverse_transform_vector(matrix, &thrust_torque, &scaled_local_torque);
                multiply_vectors3d(&inertia_inv, &scaled_local_torque, &scaled_local_torque);

                vector3d global_torque;
                matrix4x3_transform_vector(matrix, &scaled_local_torque, &global_torque);
                point_from_line3d(reinterpret_cast<real_point3d const *>(&added_angular_velocity), &global_torque, 1.0f, reinterpret_cast<real_point3d *>(&added_angular_velocity));
            }

            if (debug_objects && debug_objects_vehicle_physics)
            {
                render_debug_vector(false, &marker.matrix.position, &push_direction, -3.0f, global_real_argb_blue);
            }
        }
        else
        {
            float linear_acceleration = (throttle >= 0.0f) ? engine_definition->linear_acceleration : engine_definition->reverse_linear_acceleration;
            point_from_line3d(reinterpret_cast<real_point3d const *>(&vel_delta), &matrix->forward, (throttle * linear_acceleration) * period, reinterpret_cast<real_point3d *>(&vel_delta));

            float angular_acceleration = (steering_angle * engine_definition->angular_acceleration) * interpolate_linear(1.0f, engine_definition->out_of_water_torque_scale, *out_submerged_fraction);
            point_from_line3d(reinterpret_cast<real_point3d const *>(&added_angular_velocity), &matrix->up, (throttle * angular_acceleration) * period, reinterpret_cast<real_point3d *>(&added_angular_velocity));

            point_from_line3d(
                reinterpret_cast<real_point3d const *>(&added_angular_velocity),
                &matrix->left,
                ((1.0f - *out_submerged_fraction) * -fabs(throttle) * linear_acceleration * period) * engine_definition->propeller_torque_scale,
                reinterpret_cast<real_point3d *>(&added_angular_velocity));

            if (debug_objects && debug_objects_vehicle_physics)
            {
                render_debug_vector(false, &marker.matrix.position, &marker.matrix.forward, throttle * linear_acceleration * period, global_real_argb_blue);
            }
        }

        if (engine_definition->drag_input_range_velocity != 0.0f)
        {
            c_function_definition const * scalar_function = (boost_factor > 1.0f) ? &engine_definition->boost_drag : &engine_definition->normal_drag;
            vector3d drag_dir = vel_delta;
            float linear_speed = normalize3d(&drag_dir);
            float drag_t = PIN(linear_speed / engine_definition->drag_input_range_velocity, 0.0f, 1.0f);

            if (linear_speed != 0.0f)
            {
                float underwater_drag = scalar_function->evaluate_scalar(drag_t, 0.0f);
                float drag_air = engine_definition->out_of_water_drag.evaluate_scalar(drag_t, 0.0f);
                float drag_delta = interpolate_linear(underwater_drag, drag_air, *out_submerged_fraction);
                drag_delta *= period;
                drag_delta = MIN(drag_delta, linear_speed);

                if (debug_objects && debug_objects_vehicle_physics)
                {
                    real_point3d point = matrix->position;
                    c_static_string<32> status_text;
                    status_text.print("%2.1f", (drag_delta / linear_speed) * 100.0f);
                    point_from_line3d(&point, &drag_dir, linear_speed - drag_delta, &point);
                    render_debug_vector(false, &matrix->position, &vel_delta, 1.0f, global_real_argb_red);
                    render_debug_point(false, &point, 0.5f, global_real_argb_red);
                    render_debug_string_at_point(&point, status_text.get_string(), global_real_argb_red);
                }

                point_from_line3d(reinterpret_cast<real_point3d const *>(&vel_delta), &drag_dir, -drag_delta, reinterpret_cast<real_point3d *>(&vel_delta));
            }
        }

        if (*out_submerged_fraction > 0.5f && engine_definition->stabilization_angular_acceleration > 0.0f)
        {
            vector3d actual_up = matrix->up;
            vector3d ideal_up = *global_up3d;
            vector3d rotation_axis = matrix->forward;
            rotation_axis.k = 0.0f;

            if (normalize3d(&rotation_axis) != 0.0f)
            {
                cross_product3d(&rotation_axis, global_up3d, &rotation_axis);
                rotate_vector_about_axis(
                    &ideal_up,
                    &rotation_axis,
                    sine(engine_definition->stabilization_desired_inclination),
                    cosine(engine_definition->stabilization_desired_inclination));

                angular_accelerate_to_position(
                    &actual_up,
                    &ideal_up,
                    game_tick_length(),
                    &added_angular_velocity,
                    100.0f,
                    *out_submerged_fraction * engine_definition->stabilization_angular_acceleration,
                    false);
            }
        }

        add_vectors3d(&vel_delta, &initial_linear_velocity, &vel_delta);
        add_vectors3d(&added_angular_velocity, &raw_angular_velocity, &added_angular_velocity);
        object_set_velocities(object_index, &vel_delta, &added_angular_velocity);
    }
}

/* ---------- private code */
