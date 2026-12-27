/* ---------- headers */

#define k_cosine60 k_cosine60_header_shadow
#define k_sine60 k_sine60_header_shadow
#include "omaha\camera\camera_obstruction.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\render\render_debug.h"
#include "omaha\tag_files\tag_group_definitions.h"
#undef k_cosine60
#undef k_sine60

#include <math.h>

/* ---------- constants */

const float k_cosine60 = k_sine30;
const float k_sine60 = k_cosine30;

/* ---------- definitions */

/* ---------- prototypes */

void camera_obstruction_update_internal(
    float dt,
    s_collision_test_flags const * collision_flags,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    real_point3d const * origin,
    real_point3d const * target,
    float * out_minimum_t,
    float * out_safe_t);

bool obstruction_test_with_t(
    s_collision_test_flags const * collision_flags,
    real_point3d const * start_point,
    real_point3d const * end_point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    float * out_t,
    real_point3d * out_point);

bool observer_collision_test_differential(
    s_collision_test_flags const * collision_flags,
    real_point3d const * focus_position,
    real_point3d const * camera_point,
    vector3d const * differential_basis,
    float differential,
    float focus_differential_scale,
    long first_ignore_object_index,
    long second_ignore_object_index,
    float * out_t,
    real_point3d * out_point);

void camera_obstruction_update_position_linear_acceleration(
    float dt,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    float desired_t);

void camera_obstruction_update_position_linear_spring(
    float dt,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    float desired_t,
    float spring_constant_out,
    float spring_constant_in);

void camera_obstruction_update_postprocess(
    float dt,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    real_point3d const * origin,
    real_point3d const * target,
    float max_t);

/* ---------- globals */

float observer_collision_speed_scale = 1.0f;
bool observer_collision_debug = false;

static s_tag_struct_legacy_vtable camera_obstruction_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition camera_obstruction_struct_manual_fixup;
static c_static_string<256> observer_debug_string;
static c_legacy_tag_struct_vtable_shim camera_obstruction_struct_vtable_shim(
    &camera_obstruction_struct_legacy_vtable,
    &camera_obstruction_struct_manual_fixup);

/* ---------- public code */

void camera_obstruction_update(
    float dt,
    s_collision_test_flags const * collision_flags,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    real_point3d const * origin,
    real_point3d const * target)
{
    float safe_t;
    float minimum_t;
    minimum_t = 1.0f;
    safe_t = 1.0f;

    observer_debug_string.clear();
    camera_obstruction_update_internal(dt, collision_flags, parameters, state, origin, target, &minimum_t, &safe_t);
    camera_obstruction_update_position_linear_acceleration(dt, parameters, state, minimum_t);
    camera_obstruction_update_postprocess(dt, parameters, state, origin, target, safe_t);
}

void camera_obstruction_update_spring(
    float dt,
    s_collision_test_flags const * collision_flags,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    real_point3d const * origin,
    real_point3d const * target,
    float spring_constant_out,
    float spring_constant_in)
{
    float safe_t;
    float minimum_t;
    minimum_t = 0.0f;
    safe_t = 0.0f;

    observer_debug_string.clear();
    camera_obstruction_update_internal(dt, collision_flags, parameters, state, origin, target, &minimum_t, &safe_t);
    camera_obstruction_update_position_linear_spring(dt, parameters, state, minimum_t, spring_constant_out, spring_constant_in);
    camera_obstruction_update_postprocess(dt, parameters, state, origin, target, safe_t);
}

void s_camera_obstruction_state::initialize(void)
{
    t = 1.0f;
    velocity = 0.0f;
    first_ignore_object_index = NONE;
    second_ignore_object_index = NONE;
}

/* ---------- private code */

void camera_obstruction_update_internal(
    float dt,
    s_collision_test_flags const * collision_flags,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    real_point3d const * origin,
    real_point3d const * target,
    float * out_minimum_t,
    float * out_safe_t)
{
    dt *= observer_collision_speed_scale;

    vector3d camera_ray;
    vector_from_points3d(origin, target, &camera_ray);

    vector3d ray_direction = camera_ray;
    float distance = normalize3d(&ray_direction);

    if (distance > k_real_epsilon)
    {
        float safe_t = 1.0f;
        real_point3d best_point;

        obstruction_test_with_t(
            collision_flags,
            origin,
            target,
            state->first_ignore_object_index,
            state->second_ignore_object_index,
            &safe_t,
            &best_point);

        float minimum_t = safe_t;
        float sine_cone = sine(parameters->cone_angle);
        float offset_radius = sine_cone * distance;

        vector3d up;
        generate_up_vector3d(&ray_direction, &up);

        vector3d basis_vectors[3];
        scale_vector3d(&up, offset_radius, &basis_vectors[0]);
        basis_vectors[1] = basis_vectors[0];
        basis_vectors[2] = basis_vectors[0];
        rotate_vector_about_axis(&basis_vectors[1], &ray_direction, k_sine60, k_cosine60);
        rotate_vector_about_axis(&basis_vectors[2], &ray_direction, k_sine60, -k_cosine60);

        short direction_index;
        for (direction_index = 0; direction_index < 6; direction_index++)
        {
            float differential_sign = (direction_index & 1) ? -1.0f : 1.0f;
            real_point3d test_point;
            float test_t;

            if (observer_collision_test_differential(
                    collision_flags,
                    origin,
                    target,
                    &basis_vectors[direction_index / 2],
                    differential_sign,
                    parameters->cylinder_scale,
                    state->first_ignore_object_index,
                    state->second_ignore_object_index,
                    &test_t,
                    &test_point) &&
                test_t < minimum_t)
            {
                minimum_t = test_t;
                best_point = test_point;
            }
        }

        if (observer_collision_debug)
        {
            observer_debug_string.append_print("safe t: %1.2f|nminimum_t: %1.2f|n", safe_t, minimum_t);
        }

        if (state->obstruction_point_valid)
        {
            vector3d remembered_vector;
            vector_from_points3d(origin, &state->obstruction_point, &remembered_vector);

            float remembered_t = realcmp(distance, 0.0f) ? 0.0f : dot_product3d(&remembered_vector, &ray_direction) / distance;
            if (remembered_t < 0.0f || remembered_t > 1.0f)
            {
                state->obstruction_point_valid = false;
            }
            else
            {
                float expected_radius = interpolate_linear(parameters->cylinder_scale * offset_radius, offset_radius, remembered_t);
                float distance_squared = point_to_line_distance_squared3d(&state->obstruction_point, origin, &camera_ray, NULL);

                if (distance_squared <= expected_radius * expected_radius + k_real_epsilon)
                {
                    if (magnitude_squared3d(&remembered_vector) <= distance_squared3d(origin, &best_point) + k_real_epsilon)
                    {
                        minimum_t = remembered_t;
                        best_point = state->obstruction_point;
                    }
                    else
                    {
                        state->obstruction_point_valid = false;
                    }
                }
                else
                {
                    state->obstruction_point_valid = false;
                }

                if (observer_collision_debug)
                {
                    observer_debug_string.append_print("remembered t: %1.2f|n", remembered_t);
                }
            }
        }

        if (!state->obstruction_point_valid && minimum_t < 1.0f)
        {
            state->obstruction_point_valid = true;
            state->obstruction_point = best_point;
        }

        if (observer_collision_debug)
        {
            render_debug_point(
                false,
                &state->obstruction_point,
                0.25f,
                state->obstruction_point_valid ? global_real_argb_red : global_real_argb_black);
        }

        *out_minimum_t = minimum_t;
        *out_safe_t = safe_t;
    }
}

bool obstruction_test_with_t(
    s_collision_test_flags const * collision_flags,
    real_point3d const * start_point,
    real_point3d const * end_point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    float * out_t,
    real_point3d * out_point)
{
    collision_result collision;
    bool result = false;

    if (observer_collision_debug)
    {
        render_debug_line(false, start_point, end_point, global_real_argb_red);
    }

    *out_point = *end_point;

    if (distance_squared3d(start_point, end_point) > k_valid_real_epsilon * k_valid_real_epsilon)
    {
        if (collision_test_line(*collision_flags, start_point, end_point, first_ignore_object_index, second_ignore_object_index, &collision))
        {
            *out_t = collision.t;
            *out_point = collision.point;
            result = true;
        }
    }

    return result;
}

bool observer_collision_test_differential(
    s_collision_test_flags const * collision_flags,
    real_point3d const * focus_position,
    real_point3d const * camera_point,
    vector3d const * differential_basis,
    float differential,
    float focus_differential_scale,
    long first_ignore_object_index,
    long second_ignore_object_index,
    float * out_t,
    real_point3d * out_point)
{
    real_point3d start_point;
    real_point3d end_point;

    point_from_line3d(focus_position, differential_basis, differential * focus_differential_scale, &start_point);
    point_from_line3d(camera_point, differential_basis, differential, &end_point);

    return obstruction_test_with_t(
        collision_flags,
        &start_point,
        &end_point,
        first_ignore_object_index,
        second_ignore_object_index,
        out_t,
        out_point);
}

void camera_obstruction_update_position_linear_acceleration(
    float dt,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    float desired_t)
{
    if (dt == 0.0f)
    {
        state->t = desired_t;
        return;
    }

    float peak_acceleration = real_max(parameters->inward_acceleration, parameters->outward_acceleration);
    float acceleration;

    if (state->t < desired_t)
    {
        if (state->velocity < 0.0f)
        {
            acceleration = peak_acceleration;
        }
        else
        {
            acceleration = parameters->outward_acceleration;
        }

        float const delay_threshold = 0.05f;
        if (desired_t - state->t < delay_threshold)
        {
        }
        else if (state->outward_delay_remaining <= 0.0f)
        {
            state->outward_delay_remaining = 0.0f;
        }
        else
        {
            state->outward_delay_remaining -= dt;
            acceleration = 0.0f;
            state->velocity = 0.0f;
        }
    }
    else
    {
        if (state->velocity > 0.0f)
        {
            acceleration = peak_acceleration;
        }
        else
        {
            acceleration = parameters->inward_acceleration;
        }

        state->outward_delay_remaining = parameters->outward_delay;
    }

    if (observer_collision_debug)
    {
        observer_debug_string.append_print("velocity: %2.1f|naccel: %2.1f|n", state->velocity, acceleration);
    }

    accelerate_to_position(
        &state->t,
        &state->velocity,
        desired_t,
        dt,
        acceleration,
        parameters->maximum_speed,
        0.0f,
        1.0f,
        false);
}

void camera_obstruction_update_position_linear_spring(
    float dt,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    float desired_t,
    float spring_constant_out,
    float spring_constant_in)
{
    if (dt == 0.0f)
    {
        state->t = desired_t;
        return;
    }

    float spring_constant = spring_constant_out;

    if (state->t < desired_t)
    {
        if (state->velocity < 0.0f)
        {
        }
        else
        {
            spring_constant = spring_constant_in;
        }

        float const delay_threshold = 0.05f;
        if (desired_t - state->t < delay_threshold)
        {
        }
        else if (state->outward_delay_remaining <= 0.0f)
        {
            state->outward_delay_remaining = 0.0f;
        }
        else
        {
            state->outward_delay_remaining -= dt;
            spring_constant = 0.0f;
            state->velocity = 0.0f;
        }
    }
    else
    {
        state->outward_delay_remaining = parameters->outward_delay;
    }

    float damping_constant = 2.0f * sqrtf(spring_constant);
    update_spring_system(&state->t, &state->velocity, desired_t, spring_constant, damping_constant, dt);
}

void camera_obstruction_update_postprocess(
    float dt,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    real_point3d const * origin,
    real_point3d const * target,
    float max_t)
{
    if (max_t < state->t)
    {
        state->t = max_t;
        state->outward_delay_remaining = parameters->outward_delay;
        state->velocity = 0.0f;
    }

    if (observer_collision_debug)
    {
        vector3d offset;
        real_point3d debug_point;

        vector_from_points3d(origin, target, &offset);
        point_from_line3d(origin, &offset, state->t, &debug_point);
        render_debug_point(false, &debug_point, 0.25f, global_real_argb_cyan);
    }

    if (observer_collision_debug)
    {
        observer_debug_string.append_print("result t: %1.2f|n", state->t);
    }

    if (observer_collision_debug)
    {
        render_debug_string_at_point(origin, observer_debug_string, global_real_argb_cyan);
    }
}
