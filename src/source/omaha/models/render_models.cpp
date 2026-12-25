/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\models\\render_models.cpp"

#include <stddef.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\math\real_math.h"
#include "omaha\models\models.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_string_id_empty_string = 0,
    k_model_root_node_index = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

static long render_model_get_markers_by_group_index(long render_model_index, long marker_group_index, char const * region_permutation_indices, long node_remap_count, long const * node_remapping_table, long node_count, real_matrix4x3 const * node_matrices, bool mirrored_flag, object_marker * markers, long maximum_marker_count);
static long render_model_get_markers_with_direction_by_group_index(long render_model_index, long marker_group_index, char const * region_permutation_indices, long node_remap_count, long const * node_remapping_table, long node_count, real_matrix4x3 const * node_matrices, bool mirrored_flag, object_marker_with_direction * markers, long maximum_marker_count);

/* ---------- globals */

bool debug_render_model_no_geometry = false;
bool debug_render_model_markers = false;
bool debug_render_model_all_costs = false;
bool debug_render_model_geometry_usage = false;
bool debug_render_model_texture_usage = false;
bool debug_render_model_collision_surface_counts = false;
bool debug_render_model_collision_vertex_counts = false;
bool debug_render_model_triangle_counts = false;
bool debug_render_model_vertex_counts = false;
bool debug_render_model_point_counts = false;
bool debug_render_model_nodes_old = false;
bool debug_render_model_nodes = false;
bool debug_render_model_names = false;
extern bool debug_ik_child_fixup_disable;

/* ---------- public code */

long render_model_find_marker_group_by_name(long render_model_index, long name)
{
    long matching_marker_group_index = NONE;

    if (render_model_index != NONE && name != k_string_id_invalid && name != k_string_id_empty_string)
    {
        render_model_definition const * render_model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));

        for (long marker_group_index = 0; marker_group_index < render_model->marker_groups.count; marker_group_index++)
        {
            render_model_marker_group const * marker_group = static_cast<render_model_marker_group *>(tag_block_get_element_with_size(&render_model->marker_groups, marker_group_index, sizeof(render_model_marker_group)));

            if (marker_group->name == name)
            {
                matching_marker_group_index = marker_group_index;
                break;
            }
        }
    }
    return matching_marker_group_index;
}

long render_model_get_markers_by_name(long render_model_index, long name, char const * region_permutation_indices, long node_remap_count, long const * node_remapping_table, long node_count, real_matrix4x3 const * node_matrices, bool mirrored_flag, object_marker * markers, long maximum_marker_count)
{
    long marker_group_index = render_model_find_marker_group_by_name(render_model_index, name);
    long marker_count = render_model_get_markers_by_group_index(render_model_index, marker_group_index, region_permutation_indices, node_remap_count, node_remapping_table, node_count, node_matrices, mirrored_flag, markers, maximum_marker_count);
    return marker_count;
}

long render_model_get_markers_with_direction_by_name(long render_model_index, long name, char const * region_permutation_indices, long node_remap_count, long const * node_remapping_table, long node_count, real_matrix4x3 const * node_matrices, bool mirrored_flag, object_marker_with_direction * markers, long maximum_marker_count)
{
    long marker_group_index = render_model_find_marker_group_by_name(render_model_index, name);
    long marker_count = render_model_get_markers_with_direction_by_group_index(render_model_index, marker_group_index, region_permutation_indices, node_remap_count, node_remapping_table, node_count, node_matrices, mirrored_flag, markers, maximum_marker_count);
    return marker_count;
}

void render_model_apply_two_bone_ik(long effector_render_model_index, long effector_node_index, real_matrix4x3 const * effector_marker_matrix, real_matrix4x3 const * target_marker_matrix, float scale, long node_matrices_count, real_matrix4x3 * node_matrices, real_point3d const * bend_target)
{
    render_model_definition const * effector_render_model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, effector_render_model_index));
    render_model_node const * effector_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, effector_node_index, sizeof(render_model_node)));
    short joint_node_index = effector_node->parent_node_index;

    assert_tag_debug_untracked_jul_11_2011(423, effector_render_model->nodes.count==node_matrices_count);

    if (joint_node_index != NONE)
    {
        render_model_node const * joint_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, joint_node_index, sizeof(render_model_node)));
        short base_node_index = joint_node->parent_node_index;

        if (base_node_index != NONE)
        {
            real_matrix4x3 temp_matrix;
            matrix4x3_inverse(effector_marker_matrix, &temp_matrix);

            real_matrix4x3 desired_effector_matrix;
            matrix4x3_multiply(target_marker_matrix, &temp_matrix, &desired_effector_matrix);

            real_matrix4x3 inverse_effector_matrix;
            matrix4x3_inverse(&node_matrices[effector_node_index], &inverse_effector_matrix);

            real_matrix4x3 inverse_joint_matrix;
            matrix4x3_inverse(&node_matrices[joint_node_index], &inverse_joint_matrix);

            real_matrix4x3 inverse_base_matrix;
            matrix4x3_inverse(&node_matrices[base_node_index], &inverse_base_matrix);

            if (fabs(scale - 1.0f) >= k_real_epsilon)
            {
                real_orientation target_orientation;
                float src_scale = 1.0f - scale;
                real_orientation current_orientation;

                desired_effector_matrix.position.x = node_matrices[effector_node_index].position.x * src_scale + desired_effector_matrix.position.x * scale;
                desired_effector_matrix.position.y = node_matrices[effector_node_index].position.y * src_scale + desired_effector_matrix.position.y * scale;
                desired_effector_matrix.position.z = node_matrices[effector_node_index].position.z * src_scale + desired_effector_matrix.position.z * scale;

                matrix4x3_to_orientation(&node_matrices[effector_node_index], &current_orientation);
                matrix4x3_to_orientation(&desired_effector_matrix, &target_orientation);

                real32_quaternion interpolated_rotation;
                quaternions_interpolate_and_normalize(&current_orientation.rotation, &target_orientation.rotation, scale, &interpolated_rotation);
                target_orientation.rotation = interpolated_rotation;
                matrix4x3_from_orientation(&desired_effector_matrix, &target_orientation);
            }

            if (base_node_index == k_model_root_node_index)
            {
                real_matrix4x3 base_matrix = node_matrices[base_node_index];
                matrix4x3_two_bone_ik_adjust_matrices(&desired_effector_matrix, &base_matrix, &node_matrices[joint_node_index], &node_matrices[effector_node_index], bend_target);
            }
            else
            {
                matrix4x3_two_bone_ik_adjust_matrices(&desired_effector_matrix, &node_matrices[base_node_index], &node_matrices[joint_node_index], &node_matrices[effector_node_index], bend_target);
            }

            real_matrix4x3 transform_change;
            matrix4x3_multiply(&node_matrices[effector_node_index], &inverse_effector_matrix, &transform_change);
            model_adjust_node_matrices_children_recursive(effector_render_model, &transform_change, effector_node_index, node_matrices_count, node_matrices);

            if (!debug_ik_child_fixup_disable)
            {
                real_matrix4x3 parent_change_matrix;
                matrix4x3_multiply(&node_matrices[base_node_index], &inverse_base_matrix, &parent_change_matrix);

                render_model_node const * base_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, base_node_index, sizeof(render_model_node)));
                {
                    long child_node_index = base_node->first_child_node_index;
                    while (child_node_index != NONE)
                    {
                        render_model_node const * child_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, child_node_index, sizeof(render_model_node)));
                        if (child_node_index != joint_node_index)
                        {
                            real_matrix4x3 child_change_matrix;
                            real_matrix4x3 inverse_child_matrix;
                            matrix4x3_inverse(&node_matrices[child_node_index], &inverse_child_matrix);
                            matrix4x3_multiply(&parent_change_matrix, &node_matrices[child_node_index], &node_matrices[child_node_index]);
                            matrix4x3_multiply(&node_matrices[child_node_index], &inverse_child_matrix, &child_change_matrix);
                            model_adjust_node_matrices_children_recursive(effector_render_model, &child_change_matrix, child_node_index, node_matrices_count, node_matrices);
                        }
                        child_node_index = child_node->next_sibling_node_index;
                    }

                    matrix4x3_multiply(&node_matrices[joint_node_index], &inverse_joint_matrix, &parent_change_matrix);

                    child_node_index = joint_node->first_child_node_index;
                    while (child_node_index != NONE)
                    {
                        render_model_node const * child_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, child_node_index, sizeof(render_model_node)));
                        if (child_node_index != effector_node_index)
                        {
                            real_matrix4x3 child_change_matrix;
                            real_matrix4x3 inverse_child_matrix;
                            matrix4x3_inverse(&node_matrices[child_node_index], &inverse_child_matrix);
                            matrix4x3_multiply(&parent_change_matrix, &node_matrices[child_node_index], &node_matrices[child_node_index]);
                            matrix4x3_multiply(&node_matrices[child_node_index], &inverse_child_matrix, &child_change_matrix);
                            model_adjust_node_matrices_children_recursive(effector_render_model, &child_change_matrix, child_node_index, node_matrices_count, node_matrices);
                        }
                        child_node_index = child_node->next_sibling_node_index;
                    }
                }
            }
        }
    }
}

void render_model_apply_three_bone_ik(long effector_render_model_index, long effector_node_index, real_matrix4x3 const * effector_marker_matrix, real_matrix4x3 const * target_marker_matrix, float scale, long node_matrices_count, real_matrix4x3 * node_matrices, real_point3d const * bend_target)
{
    assert_tag_debug_untracked_jul_11_2011(551, effector_render_model_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(552, effector_node_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(553, effector_marker_matrix);
    assert_tag_debug_untracked_jul_11_2011(554, target_marker_matrix);

    render_model_definition const * effector_render_model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, effector_render_model_index));
    assert_tag_debug_untracked_jul_11_2011(557, effector_render_model->nodes.count==node_matrices_count);

    render_model_node const * effector_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, effector_node_index, sizeof(render_model_node)));
    short joint_2_node_index = effector_node->parent_node_index;
    assert_tag_debug_untracked_jul_11_2011(569, joint_2_node_index!=NONE);

    render_model_node const * joint_2_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, joint_2_node_index, sizeof(render_model_node)));
    short joint_1_node_index = joint_2_node->parent_node_index;
    assert_tag_debug_untracked_jul_11_2011(573, joint_1_node_index!=NONE);

    render_model_node const * joint_1_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, joint_1_node_index, sizeof(render_model_node)));
    short base_node_index = joint_1_node->parent_node_index;
    assert_tag_debug_untracked_jul_11_2011(577, base_node_index!=NONE);

    real_matrix4x3 temp_matrix;
    matrix4x3_inverse(effector_marker_matrix, &temp_matrix);

    real_matrix4x3 desired_effector_matrix;
    matrix4x3_multiply(target_marker_matrix, &temp_matrix, &desired_effector_matrix);

    real_matrix4x3 inverse_effector_matrix;
    matrix4x3_inverse(&node_matrices[effector_node_index], &inverse_effector_matrix);

    real_matrix4x3 inverse_joint_2_matrix;
    matrix4x3_inverse(&node_matrices[joint_2_node_index], &inverse_joint_2_matrix);

    real_matrix4x3 inverse_joint_1_matrix;
    matrix4x3_inverse(&node_matrices[joint_1_node_index], &inverse_joint_1_matrix);

    real_matrix4x3 inverse_base_matrix;
    matrix4x3_inverse(&node_matrices[base_node_index], &inverse_base_matrix);

    if (fabs(scale - 1.0f) >= k_real_epsilon)
    {
        real_orientation target_orientation;
        float src_scale = 1.0f - scale;
        real_orientation current_orientation;

        desired_effector_matrix.position.x = node_matrices[effector_node_index].position.x * src_scale + desired_effector_matrix.position.x * scale;
        desired_effector_matrix.position.y = node_matrices[effector_node_index].position.y * src_scale + desired_effector_matrix.position.y * scale;
        desired_effector_matrix.position.z = node_matrices[effector_node_index].position.z * src_scale + desired_effector_matrix.position.z * scale;

        matrix4x3_to_orientation(&node_matrices[effector_node_index], &current_orientation);
        matrix4x3_to_orientation(&desired_effector_matrix, &target_orientation);

        real32_quaternion interpolated_rotation;
        quaternions_interpolate_and_normalize(&current_orientation.rotation, &target_orientation.rotation, scale, &interpolated_rotation);
        target_orientation.rotation = interpolated_rotation;
        matrix4x3_from_orientation(&desired_effector_matrix, &target_orientation);
    }

    if (base_node_index == k_model_root_node_index)
    {
        real_matrix4x3 base_matrix = node_matrices[base_node_index];
        matrix4x3_three_bone_ik_adjust_matrices(&desired_effector_matrix, &base_matrix, &node_matrices[joint_1_node_index], &node_matrices[joint_2_node_index], &node_matrices[effector_node_index], bend_target);
    }
    else
    {
        matrix4x3_three_bone_ik_adjust_matrices(&desired_effector_matrix, &node_matrices[base_node_index], &node_matrices[joint_1_node_index], &node_matrices[joint_2_node_index], &node_matrices[effector_node_index], bend_target);
    }

    real_matrix4x3 transform_change;
    matrix4x3_multiply(&node_matrices[effector_node_index], &inverse_effector_matrix, &transform_change);
    model_adjust_node_matrices_children_recursive(effector_render_model, &transform_change, effector_node_index, node_matrices_count, node_matrices);

    if (!debug_ik_child_fixup_disable)
    {
        real_matrix4x3 parent_change_matrix;
        matrix4x3_multiply(&node_matrices[base_node_index], &inverse_base_matrix, &parent_change_matrix);

        render_model_node const * base_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, base_node_index, sizeof(render_model_node)));
        {
            long child_node_index = base_node->first_child_node_index;
            while (child_node_index != NONE)
            {
                render_model_node const * child_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, child_node_index, sizeof(render_model_node)));
                if (child_node_index != joint_1_node_index)
                {
                    real_matrix4x3 child_change_matrix;
                    real_matrix4x3 inverse_child_matrix;
                    matrix4x3_inverse(&node_matrices[child_node_index], &inverse_child_matrix);
                    matrix4x3_multiply(&parent_change_matrix, &node_matrices[child_node_index], &node_matrices[child_node_index]);
                    matrix4x3_multiply(&node_matrices[child_node_index], &inverse_child_matrix, &child_change_matrix);
                    model_adjust_node_matrices_children_recursive(effector_render_model, &child_change_matrix, child_node_index, node_matrices_count, node_matrices);
                }
                child_node_index = child_node->next_sibling_node_index;
            }

            matrix4x3_multiply(&node_matrices[joint_1_node_index], &inverse_joint_1_matrix, &parent_change_matrix);

            child_node_index = joint_1_node->first_child_node_index;
            while (child_node_index != NONE)
            {
                render_model_node const * child_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, child_node_index, sizeof(render_model_node)));
                if (child_node_index != joint_2_node_index)
                {
                    real_matrix4x3 child_change_matrix;
                    real_matrix4x3 inverse_child_matrix;
                    matrix4x3_inverse(&node_matrices[child_node_index], &inverse_child_matrix);
                    matrix4x3_multiply(&parent_change_matrix, &node_matrices[child_node_index], &node_matrices[child_node_index]);
                    matrix4x3_multiply(&node_matrices[child_node_index], &inverse_child_matrix, &child_change_matrix);
                    model_adjust_node_matrices_children_recursive(effector_render_model, &child_change_matrix, child_node_index, node_matrices_count, node_matrices);
                }
                child_node_index = child_node->next_sibling_node_index;
            }

            matrix4x3_multiply(&node_matrices[joint_2_node_index], &inverse_joint_2_matrix, &parent_change_matrix);

            child_node_index = joint_2_node->first_child_node_index;
            while (child_node_index != NONE)
            {
                render_model_node const * child_node = static_cast<render_model_node *>(tag_block_get_element_with_size(&effector_render_model->nodes, child_node_index, sizeof(render_model_node)));
                if (child_node_index != effector_node_index)
                {
                    real_matrix4x3 child_change_matrix;
                    real_matrix4x3 inverse_child_matrix;
                    matrix4x3_inverse(&node_matrices[child_node_index], &inverse_child_matrix);
                    matrix4x3_multiply(&parent_change_matrix, &node_matrices[child_node_index], &node_matrices[child_node_index]);
                    matrix4x3_multiply(&node_matrices[child_node_index], &inverse_child_matrix, &child_change_matrix);
                    model_adjust_node_matrices_children_recursive(effector_render_model, &child_change_matrix, child_node_index, node_matrices_count, node_matrices);
                }
                child_node_index = child_node->next_sibling_node_index;
            }
        }
    }
}

/* ---------- private code */

static long render_model_get_markers_by_group_index(long render_model_index, long marker_group_index, char const * region_permutation_indices, long node_remap_count, long const * node_remapping_table, long node_count, real_matrix4x3 const * node_matrices, bool mirrored_flag, object_marker * markers, long maximum_marker_count)
{
    long marker_count = 0;

    if (node_remap_count == NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(76, node_remapping_table==NULL);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(80, node_remap_count>0 && node_remap_count<=MAXIMUM_NODES_PER_MODEL);
        assert_tag_debug_untracked_jul_11_2011(81, node_remapping_table!=NULL);
    }
    assert_tag_debug_untracked_jul_11_2011(83, node_count>0 && node_count<=MAXIMUM_NODES_PER_MODEL);
    assert_tag_debug_untracked_jul_11_2011(84, markers);

    if (marker_group_index != NONE)
    {
        render_model_definition const * model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));
        long marker_index;
        render_model_marker_group const * marker_group = static_cast<render_model_marker_group *>(tag_block_get_element_with_size(&model->marker_groups, marker_group_index, sizeof(render_model_marker_group)));

        if (node_remapping_table != NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(95, node_remap_count==model->nodes.count);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(100, node_count==model->nodes.count);
        }

        for (marker_index = 0; marker_index < marker_group->markers.count; marker_index++)
        {
            render_model_marker const * marker = static_cast<render_model_marker *>(tag_block_get_element_with_size(&marker_group->markers, marker_index, sizeof(render_model_marker)));
            bool marker_active = true;

            if (region_permutation_indices != NULL && marker->region_index != NONE)
            {
                assert_tag_debug_untracked_jul_11_2011(111, marker->region_index>=0 && marker->region_index<MAXIMUM_REGIONS_PER_MODEL);

                marker_active = region_permutation_indices[marker->region_index] == marker->permutation_index;
            }

            if (marker_active)
            {
                if (marker_count < maximum_marker_count)
                {
                    struct object_marker * object_marker = &markers[marker_count++];
                    long node_index = marker->node_index;

                    assert_tag_debug_untracked_jul_11_2011(122, node_index>=0 && node_index<model->nodes.count);

                    if (node_remapping_table != NULL)
                    {
                        node_index = node_remapping_table[marker->node_index];
                    }

                    if (node_index < 0 || node_index >= node_count)
                    {
                        generate_event(_event_critical, "node_index %d out of bounds [0,%d)", node_index, node_count);
                    }

                    object_marker->node_index = static_cast<short>(node_index);
                    matrix4x3_from_point_and_quaternion(&object_marker->node_matrix, &marker->translation, &marker->rotation);

                    if (node_matrices != NULL)
                    {
                        matrix4x3_multiply(&node_matrices[object_marker->node_index], &object_marker->node_matrix, &object_marker->matrix);
                    }
                    else
                    {
                        render_model_node const * node = static_cast<render_model_node *>(tag_block_get_element_with_size(&model->nodes, node_index, sizeof(render_model_node)));
                        real_matrix4x3 default_node_transform;

                        matrix4x3_from_point_and_quaternion(&default_node_transform, &node->default_translation, &node->default_rotation);
                        matrix4x3_multiply(&default_node_transform, &object_marker->node_matrix, &object_marker->matrix);
                    }

                    object_marker->radius = marker->scale;

                    if (mirrored_flag)
                    {
                        negate_vector3d(&object_marker->matrix.left, &object_marker->matrix.left);
                    }
                }
                else
                {
                    break;
                }
            }
        }
    }
    return marker_count;
}

static long render_model_get_markers_with_direction_by_group_index(long render_model_index, long marker_group_index, char const * region_permutation_indices, long node_remap_count, long const * node_remapping_table, long node_count, real_matrix4x3 const * node_matrices, bool mirrored_flag, object_marker_with_direction * markers, long maximum_marker_count)
{
    long marker_count = 0;

    if (node_remap_count == NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(185, node_remapping_table==NULL);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(189, node_remap_count>0 && node_remap_count<=MAXIMUM_NODES_PER_MODEL);
        assert_tag_debug_untracked_jul_11_2011(190, node_remapping_table!=NULL);
    }
    assert_tag_debug_untracked_jul_11_2011(192, node_count>0 && node_count<=MAXIMUM_NODES_PER_MODEL);
    assert_tag_debug_untracked_jul_11_2011(193, markers);

    if (marker_group_index != NONE)
    {
        render_model_definition const * model = static_cast<render_model_definition *>(tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));
        long marker_index;
        render_model_marker_group const * marker_group = static_cast<render_model_marker_group *>(tag_block_get_element_with_size(&model->marker_groups, marker_group_index, sizeof(render_model_marker_group)));

        if (node_remapping_table != NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(204, node_remap_count==model->nodes.count);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(209, node_count==model->nodes.count);
        }

        for (marker_index = 0; marker_index < marker_group->markers.count; marker_index++)
        {
            render_model_marker const * marker = static_cast<render_model_marker *>(tag_block_get_element_with_size(&marker_group->markers, marker_index, sizeof(render_model_marker)));
            bool marker_active = true;

            if (region_permutation_indices != NULL && marker->region_index != NONE)
            {
                assert_tag_debug_untracked_jul_11_2011(220, marker->region_index>=0 && marker->region_index<MAXIMUM_REGIONS_PER_MODEL);

                marker_active = region_permutation_indices[marker->region_index] == marker->permutation_index;
            }

            if (marker_active)
            {
                if (marker_count < maximum_marker_count)
                {
                    struct object_marker_with_direction * object_marker = &markers[marker_count++];
                    long node_index = marker->node_index;

                    assert_tag_debug_untracked_jul_11_2011(231, node_index>=0 && node_index<model->nodes.count);

                    if (node_remapping_table != NULL)
                    {
                        node_index = node_remapping_table[marker->node_index];
                    }

                    if (node_index < 0 || node_index >= node_count)
                    {
                        generate_event(_event_critical, "node_index %d out of bounds [0,%d)", node_index, node_count);
                    }

                    object_marker->node_index = static_cast<short>(node_index);
                    matrix4x3_from_point_and_quaternion(&object_marker->node_matrix, &marker->translation, &marker->rotation);

                    if (node_matrices != NULL)
                    {
                        matrix4x3_multiply(&node_matrices[object_marker->node_index], &object_marker->node_matrix, &object_marker->matrix);
                        object_marker->direction = marker->direction;
                    }
                    else
                    {
                        render_model_node const * node = static_cast<render_model_node *>(tag_block_get_element_with_size(&model->nodes, node_index, sizeof(render_model_node)));
                        real_matrix4x3 default_node_transform;

                        matrix4x3_from_point_and_quaternion(&default_node_transform, &node->default_translation, &node->default_rotation);
                        matrix4x3_multiply(&default_node_transform, &object_marker->node_matrix, &object_marker->matrix);
                        object_marker->direction = marker->direction;
                    }

                    object_marker->radius = marker->scale;

                    if (mirrored_flag)
                    {
                        negate_vector3d(&object_marker->matrix.left, &object_marker->matrix.left);
                    }
                }
                else
                {
                    break;
                }
            }
        }
    }
    return marker_count;
}
