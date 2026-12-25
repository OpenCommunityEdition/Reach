/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\walker_physics.cpp"

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\real_math.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\models.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_contact_points.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\physics\physics_models.h"
#include "omaha\physics\walker_physics.h"
#include "omaha\physics\walker_physics_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_walker_physics::keyframe_leg_group(s_walker_physics_definition const * walker_physics_definition, matrix3x3 const * rotation, long object_index, long leg_group, long planted_leg_group, long const * stuck_foot_bit_vector, vector3d const * foot_displacement, float turn)
{
    real_matrix4x3 pivot_matrix;
    real_matrix4x3 inverse_pivot_matrix;
    real_point3d pivot_center = *global_origin3d;
    long valid_leg_count = 0;

    for (long leg_index = 0; leg_index < walker_physics_definition->legs.count; leg_index++)
    {
        s_walker_physics_leg const * leg = static_cast<s_walker_physics_leg const *>(tag_block_get_element_with_size(&walker_physics_definition->legs, leg_index, sizeof(s_walker_physics_leg)));

        if (leg->valid && leg->leg_group == planted_leg_group)
        {
            point_from_line3d(&pivot_center, reinterpret_cast<vector3d const *>(&object_get_node_matrix(object_index, leg->runtime_hip_node_index)->position), 1.0f, &pivot_center);
            valid_leg_count++;
        }
    }

    if (static_cast<float>(valid_leg_count) > 0.0f)
    {
        scale_vector3d(reinterpret_cast<vector3d const *>(&pivot_center), 1.0f / static_cast<float>(valid_leg_count), reinterpret_cast<vector3d *>(&pivot_center));
    }

    pivot_matrix.matrix3x3 = *rotation;
    pivot_matrix.position = pivot_center;
    pivot_matrix.scale = 1.0f;
    matrix4x3_inverse(&pivot_matrix, &inverse_pivot_matrix);

    for (long leg_index = 0; leg_index < walker_physics_definition->legs.count; leg_index++)
    {
        s_walker_physics_leg const * leg = static_cast<s_walker_physics_leg const *>(tag_block_get_element_with_size(&walker_physics_definition->legs, leg_index, sizeof(s_walker_physics_leg)));

        if (leg->valid && leg->leg_group == leg_group)
        {
            keyframe_leg(walker_physics_definition, object_index, leg_index, TEST_BIT(*stuck_foot_bit_vector, leg_index), &pivot_matrix, &inverse_pivot_matrix, foot_displacement, turn);
        }
    }
}

void c_walker_physics::keyframe_leg(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_index, bool stuck, real_matrix4x3 const * pivot_matrix, real_matrix4x3 const * inverse_pivot_matrix, vector3d const * pivot_center_foot_offset, float turn)
{
    s_walker_physics_leg const * leg = static_cast<s_walker_physics_leg const *>(tag_block_get_element_with_size(&walker_physics_definition->legs, leg_index, sizeof(s_walker_physics_leg)));
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    struct object_definition const * object_definition = static_cast<struct object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, object_definition->object.model.index));
    s_physics_model_definition * physics_model = static_cast<s_physics_model_definition *>(tag_get(k_physics_model_definition_tag, model_definition->physics_model.index));
    s_model_node const * hip_node = static_cast<s_model_node const *>(tag_block_get_element_with_size(&model_definition->runtime_nodes, leg->runtime_hip_node_index, sizeof(s_model_node)));
    s_model_node const * knee_node = static_cast<s_model_node const *>(tag_block_get_element_with_size(&model_definition->runtime_nodes, leg->runtime_knee_node_index, sizeof(s_model_node)));
    c_havok_component * havok_component = get_havok_component(object->object.havok_component_index);
    c_havok_component::s_powered_chain_link_reference knee_constraint_reference = k_invalid_powered_chain_link_reference;
    c_havok_component::s_powered_chain_link_reference hip_constraint_reference = k_invalid_powered_chain_link_reference;

    if (hip_node->parent_node_index != NONE && leg->runtime_hip_node_index != NONE)
    {
        hip_constraint_reference = havok_component->find_powered_chain_reference_connecting_nodes(hip_node->parent_node_index, leg->runtime_hip_node_index);
    }

    if (knee_node->parent_node_index != NONE && leg->runtime_knee_node_index != NONE)
    {
        knee_constraint_reference = havok_component->find_powered_chain_reference_connecting_nodes(knee_node->parent_node_index, leg->runtime_knee_node_index);
    }

    vector3d initial_hip_to_foot_offset = leg->initial_hip_to_foot_offset;
    real_matrix4x3 const * hip_matrix = object_get_node_matrix(object_index, leg->runtime_hip_node_index);
    real_matrix4x3 initial_hip_matrix;
    matrix4x3_multiply(inverse_pivot_matrix, hip_matrix, &initial_hip_matrix);

    vector3d hip_to_foot_offset = initial_hip_to_foot_offset;
    add_vectors3d(&hip_to_foot_offset, reinterpret_cast<vector3d const *>(&initial_hip_matrix.position), &hip_to_foot_offset);

    {
        vector3d normalized_foot_offset = hip_to_foot_offset;
        float foot_offset_length = normalize3d(&normalized_foot_offset);

        if (foot_offset_length != 0.0f)
        {
            rotate_vector_about_axis(&normalized_foot_offset, global_up3d, sine(turn), cosine(turn));
            scale_vector3d(&normalized_foot_offset, foot_offset_length, &hip_to_foot_offset);
        }
    }

    subtract_vectors3d(&hip_to_foot_offset, reinterpret_cast<vector3d const *>(&initial_hip_matrix.position), &hip_to_foot_offset);
    add_vectors3d(&hip_to_foot_offset, pivot_center_foot_offset, &hip_to_foot_offset);

    float hip_yaw;
    float hip_pitch_delta;
    float knee_pitch_delta;

    {
        real_point2d initial_foot2d;
        real_point2d current_foot2d;

        set_real_point2d(&current_foot2d, square_root(hip_to_foot_offset.i * hip_to_foot_offset.i + hip_to_foot_offset.j * hip_to_foot_offset.j), hip_to_foot_offset.k);
        set_real_point2d(&initial_foot2d, square_root(initial_hip_to_foot_offset.i * initial_hip_to_foot_offset.i + initial_hip_to_foot_offset.j * initial_hip_to_foot_offset.j), initial_hip_to_foot_offset.k);

        float current_hip_to_foot_distance = distance2d(global_origin2d, &current_foot2d);
        float initial_hip_to_foot_distance = distance2d(global_origin2d, &initial_foot2d);

        {
            float current_interior_knee_angle = calculate_law_off_cosines_angle(current_hip_to_foot_distance, leg->upper_leg_length, leg->lower_leg_length);
            float initial_interior_knee_angle = calculate_law_off_cosines_angle(initial_hip_to_foot_distance, leg->upper_leg_length, leg->lower_leg_length);

            knee_pitch_delta = current_interior_knee_angle - initial_interior_knee_angle;
        }

        {
            vector2d initial_hip_to_foot2d;
            vector2d hip_to_foot2d;

            set_real_vector2d(&initial_hip_to_foot2d, initial_hip_to_foot_offset.i, initial_hip_to_foot_offset.j);
            set_real_vector2d(&hip_to_foot2d, hip_to_foot_offset.i, hip_to_foot_offset.j);
            normalize2d(&initial_hip_to_foot2d);
            normalize2d(&hip_to_foot2d);
            hip_yaw = signed_angle_between_vectors2d(&initial_hip_to_foot2d, &hip_to_foot2d);
        }

        {
            float current_hip_lower_exterior_angle = arctangent(current_foot2d.y, current_foot2d.x);
            float initial_hip_lower_exterior_angle = arctangent(initial_foot2d.y, initial_foot2d.x);
            float current_interior_hip_angle = calculate_law_off_cosines_angle(leg->lower_leg_length, leg->upper_leg_length, current_hip_to_foot_distance);
            float initial_interior_hip_angle = calculate_law_off_cosines_angle(leg->lower_leg_length, leg->upper_leg_length, initial_hip_to_foot_distance);

            hip_pitch_delta = (current_interior_hip_angle + current_hip_lower_exterior_angle) - (initial_interior_hip_angle + initial_hip_lower_exterior_angle);
        }
    }

    if (hip_constraint_reference.constraint_index != NONE)
    {
        long const pitch_dim = 2;
        float sine_hip_yaw = sine(hip_yaw);
        float cosine_hip_yaw = cosine(hip_yaw);
        float sine_hip_pitch = sine(hip_pitch_delta);
        float cosine_hip_pitch = cosine(hip_pitch_delta);
        matrix3x3 hip_rotation = global_identity4x3->matrix3x3;

        if (hip_pitch_delta != 0.0f)
        {
            rotate_vector_about_axis(&hip_rotation.up, &hip_rotation.left, sine_hip_yaw, cosine_hip_yaw);
            rotate_vector_about_axis(&hip_rotation.forward, &hip_rotation.left, sine_hip_yaw, cosine_hip_yaw);
        }
        else
        {
            rotate_vector_about_axis(&hip_rotation.forward, &pivot_matrix->basis[pitch_dim], sine_hip_yaw, cosine_hip_yaw);
            rotate_vector_about_axis(&hip_rotation.left, &pivot_matrix->basis[pitch_dim], sine_hip_yaw, cosine_hip_yaw);
            rotate_vector_about_axis(&hip_rotation.up, &pivot_matrix->basis[pitch_dim], sine_hip_yaw, cosine_hip_yaw);
        }

        rotate_vector_about_axis(&hip_rotation.basis[0], &hip_rotation.basis[pitch_dim], sine_hip_pitch, cosine_hip_pitch);
        rotate_vector_about_axis(&hip_rotation.basis[1], &hip_rotation.basis[pitch_dim], sine_hip_pitch, cosine_hip_pitch);

        {
            s_physics_model_constraint_reference physics_model_constraint_reference = havok_component->get_physics_model_constraint_reference(hip_constraint_reference.constraint_index);
            s_physics_model_powered_chain const * powered_chain = static_cast<s_physics_model_powered_chain const *>(tag_block_get_element_with_size(&physics_model->powered_chains, physics_model_constraint_reference.index, sizeof(s_physics_model_powered_chain)));
            s_physics_model_powered_chain_constraint const * chain_constraint = static_cast<s_physics_model_powered_chain_constraint const *>(tag_block_get_element_with_size(&powered_chain->constraints, hip_constraint_reference.link_index, sizeof(s_physics_model_powered_chain_constraint)));
            s_physics_model_constraint_bodies const * bodies = physics_model_constraint_reference_get_constraint_bodies(physics_model, &chain_constraint->constraint_reference);
            real_matrix4x3 const * transform_a = bodies->node_index_b > bodies->node_index_a ? &bodies->transform_a : &bodies->transform_b;
            real_matrix4x3 const * transform_b = bodies->node_index_b > bodies->node_index_a ? &bodies->transform_b : &bodies->transform_b;
            matrix3x3 default_rotation;

            matrix3x3_multiply(&transform_a->matrix3x3, &transform_b->matrix3x3, &default_rotation);
            matrix3x3_multiply(&default_rotation, &hip_rotation, &hip_rotation);
        }

        havok_component->keyframe_powered_chain_link(hip_constraint_reference, &hip_rotation);
    }

    if (knee_constraint_reference.constraint_index != NONE)
    {
        long const dim = 2;
        matrix3x3 knee_rotation;
        float sine_knee_pitch = sine(knee_pitch_delta);
        float cosine_knee_pitch = cosine(knee_pitch_delta);

        knee_rotation = global_identity4x3->matrix3x3;
        rotate_vector_about_axis(&knee_rotation.basis[0], &knee_rotation.basis[dim], sine_knee_pitch, cosine_knee_pitch);
        rotate_vector_about_axis(&knee_rotation.basis[1], &knee_rotation.basis[dim], sine_knee_pitch, cosine_knee_pitch);

        {
            s_physics_model_constraint_reference physics_model_constraint_reference = havok_component->get_physics_model_constraint_reference(knee_constraint_reference.constraint_index);
            s_physics_model_powered_chain const * powered_chain = static_cast<s_physics_model_powered_chain const *>(tag_block_get_element_with_size(&physics_model->powered_chains, physics_model_constraint_reference.index, sizeof(s_physics_model_powered_chain)));
            s_physics_model_powered_chain_constraint const * chain_constraint = static_cast<s_physics_model_powered_chain_constraint const *>(tag_block_get_element_with_size(&powered_chain->constraints, knee_constraint_reference.link_index, sizeof(s_physics_model_powered_chain_constraint)));
            s_physics_model_constraint_bodies const * bodies = physics_model_constraint_reference_get_constraint_bodies(physics_model, &chain_constraint->constraint_reference);
            real_matrix4x3 const * transform_a = bodies->node_index_b > bodies->node_index_a ? &bodies->transform_a : &bodies->transform_b;
            real_matrix4x3 const * transform_b = bodies->node_index_b > bodies->node_index_a ? &bodies->transform_b : &bodies->transform_b;
            matrix3x3 default_rotation;

            matrix3x3_multiply(&transform_a->matrix3x3, &transform_b->matrix3x3, &default_rotation);
            matrix3x3_multiply(&default_rotation, &knee_rotation, &knee_rotation);
        }

        havok_component->keyframe_powered_chain_link(knee_constraint_reference, &knee_rotation);
    }
}

float calculate_law_off_cosines_angle(float opposite_angle_to_solve_length, float a_length, float b_length)
{
    float denominator = 2.0f * a_length * b_length;
    float numerator = a_length * a_length + b_length * b_length - opposite_angle_to_solve_length * opposite_angle_to_solve_length;
    float fraction = realcmp(denominator, 0.0f) ? 0.0f : numerator / denominator;

    return arccosine(PIN(fraction, -1.0f, 1.0f));
}

long c_walker_physics::change_leg_group_stuck_state(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_group, bool stuck)
{
    long stuck_foot_bit_vector = 0;
    s_physics_model_instance instance;

    if (physics_model_instance_new(&instance, object_index))
    {
        c_runtime_node_to_havok_component_rigid_body_index_mapping mapping(object_index);

        for (long leg_index = 0; leg_index < walker_physics_definition->legs.count; leg_index++)
        {
            s_walker_physics_leg const * leg = static_cast<s_walker_physics_leg const *>(tag_block_get_element_with_size(&walker_physics_definition->legs, leg_index, sizeof(s_walker_physics_leg)));

            if (leg->valid && leg->leg_group == leg_group && leg->runtime_foot_node_index != NONE)
            {
                long foot_rigid_body_index = mapping.get_rigid_body_index(leg->runtime_foot_node_index);

                if (foot_rigid_body_index != NONE)
                {
                    for (c_havok_contact_point_iterator iterator(object_index, false); iterator.valid(); iterator.next())
                    {
                        if (iterator.get_contact_point()->get_rigid_body_index_a() == foot_rigid_body_index)
                        {
                            SET_FLAG(stuck_foot_bit_vector, leg_index, true);
                        }
                    }
                }
            }
        }
    }

    return stuck_foot_bit_vector;
}

bool c_walker_physics::calculate_leg_in_contact_with_world(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_index, vector3d * leg_normal, real_point3d * contact_point)
{
    collision_result collision;
    float ray_cast_length = 0.35f;
    real_matrix4x3 foot_matrix;
    vector3d vector;

    calculate_foot_matrix(walker_physics_definition, object_index, leg_index, true, &foot_matrix);
    scale_vector3d(&foot_matrix.forward, ray_cast_length, &vector);

    bool result = collision_test_vector(_collision_test_for_vehicles_flags, &foot_matrix.position, &vector, object_index, NONE, &collision);

    if (result)
    {
        *leg_normal = foot_matrix.forward;
        *contact_point = collision.point;
    }

    return result;
}

bool c_walker_physics::calculate_foot_group_center_matrix(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_group, real_matrix4x3 * matrix)
{
    long forward_most_left_side_order_index = NONE;
    long forward_most_left_side_leg_index = NONE;
    long rear_most_left_side_order_index = NONE;
    long rear_most_left_side_leg_index = NONE;
    long forward_most_right_side_order_index = NONE;
    long forward_most_right_side_leg_index = NONE;
    long rear_most_right_side_order_index = NONE;
    long rear_most_right_side_leg_index = NONE;
    bool success = false;

    for (long leg_index = 0; leg_index < walker_physics_definition->legs.count; leg_index++)
    {
        s_walker_physics_leg const * leg = static_cast<s_walker_physics_leg const *>(tag_block_get_element_with_size(&walker_physics_definition->legs, leg_index, sizeof(s_walker_physics_leg)));

        if (leg->valid && leg->leg_group == leg_group)
        {
            if (leg->leg_side == s_walker_physics_leg::_leg_side_left)
            {
                if (forward_most_left_side_leg_index == NONE || leg->leg_side_order < forward_most_left_side_order_index)
                {
                    forward_most_left_side_order_index = leg->leg_side_order;
                    forward_most_left_side_leg_index = leg_index;
                }

                if (rear_most_left_side_leg_index == NONE || leg->leg_side_order > rear_most_left_side_order_index)
                {
                    rear_most_left_side_order_index = leg->leg_side_order;
                    rear_most_left_side_leg_index = leg_index;
                }
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(440, leg->leg_side==s_walker_physics_leg::_leg_side_right);

                if (forward_most_right_side_leg_index == NONE || leg->leg_side_order < forward_most_right_side_order_index)
                {
                    forward_most_right_side_order_index = leg->leg_side_order;
                    forward_most_right_side_leg_index = leg_index;
                }

                if (rear_most_right_side_leg_index == NONE || leg->leg_side_order > rear_most_right_side_order_index)
                {
                    rear_most_right_side_order_index = leg->leg_side_order;
                    rear_most_right_side_leg_index = leg_index;
                }
            }
        }
    }

    if (forward_most_left_side_leg_index != NONE && forward_most_right_side_leg_index != NONE && rear_most_left_side_leg_index != NONE && rear_most_right_side_leg_index != NONE)
    {
        real_matrix4x3 forward_most_left_side_foot_matrix;
        real_matrix4x3 rear_most_left_side_foot_matrix;
        real_matrix4x3 forward_most_right_side_foot_matrix;
        real_matrix4x3 rear_most_right_side_foot_matrix;
        vector3d left_center_position;
        vector3d right_center_position;

        calculate_foot_matrix(walker_physics_definition, object_index, forward_most_left_side_leg_index, false, &forward_most_left_side_foot_matrix);
        calculate_foot_matrix(walker_physics_definition, object_index, rear_most_left_side_leg_index, false, &rear_most_left_side_foot_matrix);
        calculate_foot_matrix(walker_physics_definition, object_index, forward_most_right_side_leg_index, false, &forward_most_right_side_foot_matrix);
        calculate_foot_matrix(walker_physics_definition, object_index, rear_most_right_side_leg_index, false, &rear_most_right_side_foot_matrix);

        add_vectors3d(reinterpret_cast<vector3d const *>(&forward_most_left_side_foot_matrix.position), reinterpret_cast<vector3d const *>(&rear_most_left_side_foot_matrix.position), &left_center_position);
        add_vectors3d(reinterpret_cast<vector3d const *>(&forward_most_right_side_foot_matrix.position), reinterpret_cast<vector3d const *>(&rear_most_right_side_foot_matrix.position), &right_center_position);
        scale_vector3d(&right_center_position, 0.5f, &right_center_position);
        scale_vector3d(&left_center_position, 0.5f, &left_center_position);

        if (forward_most_left_side_order_index != rear_most_left_side_order_index)
        {
            vector_from_points3d(&rear_most_left_side_foot_matrix.position, &forward_most_left_side_foot_matrix.position, &matrix->forward);
            success = true;
        }

        if (forward_most_right_side_order_index != rear_most_right_side_order_index)
        {
            vector_from_points3d(&rear_most_right_side_foot_matrix.position, &forward_most_right_side_foot_matrix.position, &matrix->forward);
            success = true;
        }

        if (success)
        {
            vector3d left_vector_forward_component;

            vector_from_points3d(reinterpret_cast<real_point3d const *>(&right_center_position), reinterpret_cast<real_point3d const *>(&left_center_position), &matrix->left);
            normalize3d_with_default(&matrix->forward, global_forward3d);
            normalize3d_with_default(&matrix->left, global_left3d);
            scale_vector3d(&matrix->forward, dot_product3d(&matrix->left, &matrix->forward), &left_vector_forward_component);
            subtract_vectors3d(&matrix->left, &left_vector_forward_component, &matrix->left);
            normalize3d_with_default(&matrix->left, global_left3d);
            matrix->scale = 1.0f;
            cross_product3d(&matrix->forward, &matrix->left, &matrix->up);
            add_vectors3d(&left_center_position, &right_center_position, reinterpret_cast<vector3d *>(&matrix->position));
            scale_vector3d(reinterpret_cast<vector3d const *>(&matrix->position), 0.5f, reinterpret_cast<vector3d *>(&matrix->position));
        }
    }

    return success;
}

void c_walker_physics::calculate_foot_matrix(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_index, bool use_foot_marker_position, real_matrix4x3 * foot_matrix)
{
    s_walker_physics_leg const * leg = static_cast<s_walker_physics_leg const *>(tag_block_get_element_with_size(&walker_physics_definition->legs, leg_index, sizeof(s_walker_physics_leg)));
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    struct object_definition const * object_definition = static_cast<struct object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, object_definition->object.model.index));
    struct render_model_definition const * render_model_definition = static_cast<struct render_model_definition const *>(tag_get(RENDER_MODEL_DEFINITION_TAG, model_definition->render_model.index));
    long marker_group_index = render_model_find_marker_group_by_name(model_definition->render_model.index, leg->foot_marker_group_name);
    render_model_marker_group const * marker_group = static_cast<render_model_marker_group const *>(tag_block_get_element_with_size(&render_model_definition->marker_groups, marker_group_index, sizeof(render_model_marker_group)));
    render_model_marker const * foot_marker = static_cast<render_model_marker const *>(tag_block_get_element_with_size(&marker_group->markers, leg->runtime_foot_marker_group_index, sizeof(render_model_marker)));
    real_matrix4x3 const * foot_node_matrix = object_get_node_matrix(object_index, leg->runtime_foot_node_index);
    real_orientation foot_orientation;
    real_matrix4x3 foot_local_matrix;

    foot_orientation.rotation = foot_marker->rotation;
    foot_orientation.scale = foot_marker->scale;

    if (use_foot_marker_position || !TEST_BIT(leg->flags, s_walker_physics_leg::_physically_constrained_plant_bit))
    {
        foot_orientation.translation = foot_marker->translation;
    }
    else
    {
        foot_orientation.translation = leg->plant_constraint_position;
    }

    matrix4x3_from_orientation(&foot_local_matrix, &foot_orientation);
    matrix4x3_multiply(foot_node_matrix, &foot_local_matrix, foot_matrix);
}

void c_walker_physics::calculate_pivot_matrix(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_index, real_matrix4x3 * pivot_matrix)
{
    real_point3d world_space_pivot_position;

    object_get_world_matrix(object_index, pivot_matrix);
    matrix4x3_transform_point(pivot_matrix, &walker_physics_definition->object_space_pivot_position, &world_space_pivot_position);
    pivot_matrix->position = world_space_pivot_position;
}

/* ---------- private code */
