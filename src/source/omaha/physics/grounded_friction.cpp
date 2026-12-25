#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\grounded_friction.cpp"

/* ---------- headers */

#include "omaha\physics\grounded_friction.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\math\utility_math.inl"
#include "omaha\objects\object_early_movers.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\grounded_friction_definitions.h"
#include "omaha\physics\havok.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_contact_points.h"

/* ---------- constants */

enum
{
    k_havok_state_reset_grace_ticks = 8,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_grounded_friction_component::initialize(long object_index)
{
    m_grounded_ticks = 0;
    m_object_index = object_index;
    assert_tag_debug_untracked_jul_11_2011(33, m_object_index!=NONE);
}

void c_grounded_friction_component::update(s_grounded_friction_update_input * input)
{
    s_object_data * object = static_cast<s_object_data *>(object_get_and_verify_type(m_object_index, static_cast<unsigned long>(NONE)));

    if (input->definition)
    {
        bool is_grounded = false;
        long ticks_since_havok_reset = game_time_get() - havok_last_state_reset_time_get();
        float slope;
        bool found_contact_surface = find_flattest_contact_surface(&slope);

        if (found_contact_surface && slope < input->definition->maximum_slope_angle * k_degrees_to_radians)
        {
            is_grounded = true;
        }

        if (!is_grounded)
        {
            if (ticks_since_havok_reset > k_havok_state_reset_grace_ticks)
            {
                m_grounded_ticks = 0;
            }
        }
        else if (m_grounded_ticks < 0xFFFF)
        {
            m_grounded_ticks += 1;
        }

        if (m_grounded_ticks > game_seconds_to_ticks_round(input->definition->friction_start_time))
        {
            float function_input = real_map_linear_intervals(
                input->definition->friction_start_time,
                input->definition->friction_stop_time,
                0.0f,
                1.0f,
                game_ticks_to_seconds(m_grounded_ticks));
            float friction = input->definition->friction_function.evaluate_scalar(function_input, 0.0f);

            if (!realcmp(friction, 0.0f))
            {
                vector3d world_linear_velocity;
                vector3d world_angular_velocity;
                object_get_velocities(m_object_index, &world_linear_velocity, &world_angular_velocity);

                vector3d local_linear_velocity;
                vector3d local_angular_velocity;
                bool has_local_space_velocity = object_get_early_mover_local_space_velocity(m_object_index, &local_linear_velocity, &local_angular_velocity, true, false);

                if (has_local_space_velocity)
                {
                    generate_event(_event_status, "item with local velocities");
                    subtract_vectors3d(&world_linear_velocity, &local_linear_velocity, &world_linear_velocity);
                    subtract_vectors3d(&world_angular_velocity, &local_angular_velocity, &world_angular_velocity);
                }

                vector3d result_linear_velocity;
                vector3d result_angular_velocity;
                scale_vector3d(&world_linear_velocity, 1.0f - friction, &result_linear_velocity);
                scale_vector3d(&world_angular_velocity, 1.0f - friction, &result_angular_velocity);

                if (has_local_space_velocity)
                {
                    add_vectors3d(&result_linear_velocity, &local_linear_velocity, &result_linear_velocity);
                    add_vectors3d(&result_angular_velocity, &local_angular_velocity, &result_angular_velocity);
                }

                if (object->havok_component_index != NONE)
                {
                    c_havok_component * havok_component = get_havok_component(object->havok_component_index);
                    long controlling_rigid_body_index = havok_component->get_object_postion_controlling_rigid_body_index();

                    if (controlling_rigid_body_index != NONE)
                    {
                        real_rectangle3d bounding_box;

                        if (havok_component->calculate_local_space_physics_bounding_box(controlling_rigid_body_index, &bounding_box))
                        {
                            s_static_array<float, 3> extents;
                            long shortest_axis;
                            long longest_axis;

                            for (long axis = _x; axis <= _z; axis++)
                            {
                                extents[axis] = fabs(bounding_box.m[axis][1] - bounding_box.m[axis][0]);
                            }

                            array_index_min_and_max(extents, extents.get_count(), &shortest_axis, &longest_axis);

                            if (extents[shortest_axis] > k_real_epsilon
                                && extents[longest_axis] / extents[shortest_axis] > input->definition->rolling_axis_ratio)
                            {
                                real_matrix4x3 rigid_body_transform;
                                real_matrix4x3 inverse_rigid_body_transform;
                                vector3d body_angular_velocity;
                                vector3d body_desired_angular_velocity;

                                havok_component->get_rigid_body_transform(controlling_rigid_body_index, &rigid_body_transform);
                                matrix4x3_inverse(&rigid_body_transform, &inverse_rigid_body_transform);
                                matrix4x3_transform_vector(&inverse_rigid_body_transform, &world_angular_velocity, &body_angular_velocity);
                                matrix4x3_transform_vector(&inverse_rigid_body_transform, &result_angular_velocity, &body_desired_angular_velocity);

                                for (long axis = _x; axis <= _z; axis++)
                                {
                                    if (axis != longest_axis)
                                    {
                                        body_desired_angular_velocity.n[axis] = body_angular_velocity.n[axis];
                                    }
                                }

                                matrix4x3_transform_vector(&rigid_body_transform, &body_desired_angular_velocity, &result_angular_velocity);
                            }
                        }
                    }
                }

                if (ticks_since_havok_reset < k_havok_state_reset_grace_ticks)
                {
                    result_linear_velocity.k = world_linear_velocity.k;
                }

                object_set_velocities(m_object_index, &result_linear_velocity, &result_angular_velocity);
            }
        }
    }
}

void c_grounded_friction_component::notify_of_acceleration(vector3d const * acceleration, s_grounded_friction_definition * definition)
{
    if (definition && magnitude_squared3d(acceleration) > 0.2f * 0.2f)
    {
        m_grounded_ticks = 0;
    }
}

/* ---------- private code */

bool c_grounded_friction_component::find_flattest_contact_surface(float * slope)
{
    float best_normal_k = k_real_min;
    bool found_surface = false;

    assert_tag_debug_untracked_jul_11_2011(204, slope);

    for (c_havok_contact_point_iterator contact_point_iterator(m_object_index, false); contact_point_iterator.valid(); contact_point_iterator.next())
    {
        c_havok_contact_point const * contact_point = contact_point_iterator.get_contact_point();
        vector3d const * contact_normal = contact_point->get_normal();

        if (contact_normal->k > best_normal_k)
        {
            best_normal_k = contact_normal->k;
            found_surface = true;
        }
    }

    if (found_surface)
    {
        *slope = arccosine(PIN(best_normal_k, 0.0f, 1.0f));
    }

    return found_surface;
}
