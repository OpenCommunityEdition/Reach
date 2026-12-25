/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_kd_hierarchy_collision_internal.cpp"

#include "omaha\physics\collision_kd_hierarchy_collision_internal.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "graphicslib\render_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\objects\lights.h"
#include "omaha\objects\object_marking.inl"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_features.h"
#include "omaha\physics\collision_kd_hierarchy_static_definitions.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\cluster_marker.h"
#include "omaha\structures\cluster_reference_packed.h"
#include "omaha\structures\instance_geometry_marker.inl"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\visibility\visibility_collection_objects.h"

#include <string.h>

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

static s_collision_hierarchy_node_header_empty const k_collision_hierarchy_node_header_empty;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long collision_hierarchy_kd_node_test_vector(
    s_collision_hierarchy_test_arguements * args,
    c_collision_bsp_test_vector_full_result * full_result,
    real_rectangle3d const * bounds,
    long first_reference_index,
    long cluster_reference_packed,
    s_collision_test_flags flags,
    s_object_marking_data * marking_data)
{
    s_static_array<long, k_structure_context_storage_count> local_storage;
    structure_context const * context = structure_context_get(cluster_reference_packed_valid_bsp_index_get(cluster_reference_packed), &local_storage);
    s_collision_kd_hierarchy_static const * static_kd_hierarchy = context->collision_hierarchy;
    long current_reference_index = first_reference_index;
    bool dynamic_done = !flags.object_flags.test(_collision_test_objects_bit);
    bool static_finished = !flags.collision_flags.test(_collision_test_instanced_geometry_bit);
    vector3d vector = *args->vector;
    long hit_result_index = NONE;

    collision_result_normalize_t_and_vector(args->collision, &vector);
    while (current_reference_index != NONE
        && full_result->leaf_cluster_indices[current_reference_index] != cluster_reference_packed_cluster_index_get(cluster_reference_packed)
        && (!dynamic_done || !static_finished))
    {
        long super_node_index = full_result->super_node_references[current_reference_index].super_node_index;
        long internal_node_index = full_result->super_node_references[current_reference_index].node_index;
        unsigned long static_node_mask = *static_cast<unsigned long const *>(tag_block_get_element_with_size(&static_kd_hierarchy->in_use_masks, super_node_index, sizeof(unsigned long)));

        full_result->leaf_cluster_indices[current_reference_index] = static_cast<short>(cluster_reference_packed_cluster_index_get(cluster_reference_packed));
        args->collision->kd_node_test_count++;
        if (!dynamic_done)
        {
            unsigned long dynamic_result = collision_hierarchy_dynamic_kd_node_test_vector(args, full_result, bounds, flags, &vector, current_reference_index, cluster_reference_packed, marking_data);
            dynamic_done |= TEST_BIT(dynamic_result, 0) != 0;
            if (TEST_BIT(dynamic_result, 1))
            {
                long dynamic_reference_index = dynamic_result >> 16;
                collision_result_normalize_t_and_vector(args->collision, &vector);
                hit_result_index = MAX(dynamic_reference_index, hit_result_index);
                assert_tag_debug_untracked_jul_11_2011(132, hit_result_index!=NONE);
                if (flags.collision_flags.test(_collision_test_allow_early_out_bit))
                {
                    break;
                }
            }
        }
        if (!static_finished && (static_node_mask & FLAG(internal_node_index)))
        {
            unsigned long static_result = collision_hierarchy_static_kd_node_test_vector(args, full_result, bounds, flags.collision_flags, &vector, current_reference_index, cluster_reference_packed);
            static_finished |= TEST_BIT(static_result, 0) != 0;
            if (TEST_BIT(static_result, 1))
            {
                long static_reference_index = static_result >> 16;
                collision_result_normalize_t_and_vector(args->collision, &vector);
                hit_result_index = MAX(static_reference_index, hit_result_index);
                assert_tag_debug_untracked_jul_11_2011(153, args->collision->type!=_collision_result_none);
                assert_tag_debug_untracked_jul_11_2011(154, hit_result_index!=NONE);
                if (flags.collision_flags.test(_collision_test_allow_early_out_bit))
                {
                    break;
                }
            }
        }
        current_reference_index = full_result->super_node_references[current_reference_index].next_reference_index;
    }
    collision_result_denormalize_t_and_vector(args->collision, args->vector, &vector);
    while (current_reference_index != NONE)
    {
        full_result->leaf_cluster_indices[current_reference_index] = static_cast<short>(cluster_reference_packed_cluster_index_get(cluster_reference_packed));
        current_reference_index = full_result->super_node_references[current_reference_index].next_reference_index;
    }
    return hit_result_index;
}

void collision_result_normalize_t_and_vector(collision_result * collision, vector3d * vector)
{
    scale_vector3d(vector, collision->t, vector);
    collision->t = 1.0f;
}

void collision_result_denormalize_t_and_vector(collision_result * collision, vector3d const * original_vector, vector3d * vector)
{
    float original_length = magnitude3d(original_vector);
    float magnitude = magnitude3d(vector);

    assert_tag_debug_untracked_jul_11_2011(193, collision->t==1.0f);
    collision->t = !realcmp(original_length, 0.0f) ? magnitude / original_length : 1.0f;
}

unsigned long collision_hierarchy_dynamic_kd_node_test_vector(
    s_collision_hierarchy_test_arguements * args,
    c_collision_bsp_test_vector_full_result const * full_result,
    real_rectangle3d const * bounds,
    s_collision_test_flags flags,
    vector3d const * vector,
    long reference_index,
    long cluster_reference_packed,
    s_object_marking_data * marking_data)
{
    long super_node_index = full_result->super_node_references[reference_index].super_node_index;
    long internal_super_node_index = full_result->super_node_references[reference_index].node_index;
    unsigned short type_mask = static_cast<unsigned short>((flags.object_flags.get_unsafe() & 0x7FFF) >> 1);
    bool hit = false;
    unsigned long result = 0;
    long node_datum_index = collision_hierarchy_hash_table_find(super_node_index, internal_super_node_index, cluster_reference_packed);

    if (node_datum_index != NONE)
    {
        result |= FLAG(0);
        assert_tag_debug_untracked_jul_11_2011(232, node_datum_index!=NONE);
        do
        {
            s_collision_hierarchy_node_header const * node_header = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, node_datum_index);
            long header_index = node_header->first_element_index;
            while (header_index != NONE)
            {
                s_collision_hierarchy_element_header const * element = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, header_index);
                switch (element->payload.reference.type)
                {
                case _collision_hierarchy_element_type_object:
                {
                    s_collision_hierarchy_object_payload const * object_payload = buffer_cast_const<s_collision_hierarchy_object_payload>(&element->payload);
                    s_collision_hierarchy_object_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_reference>(&element->payload.reference);
                    s_object_cluster_payload const * payload = object_payload;
                    if (object_mark(object_reference->object_index, marking_data)
                        && ((type_mask & FLAG(static_cast<char>(payload->object_type))) || flags.object_flags.test(_collision_test_objects_bit_15))
                        && (args->object_cull_flags & payload->collision_cull_flags).is_clear()
                        && fast_vector_intersects_sphere(args->point, vector, &payload->bounding_sphere_center, payload->bounding_sphere_radius)
                        && object_test_vector(object_reference->object_index, false, flags, args->bsp_flags, args->point, vector, args->first_ignore_object_index, args->second_ignore_object_index, args->third_ignore_object_index, NULL, args->collision))
                    {
                        assert_tag_debug_untracked_jul_11_2011(263, args->collision->type!=_collision_result_none);
                        result |= FLAG(1);
                        result |= reference_index << 16;
                        hit = true;
                    }
                    if (hit && flags.collision_flags.test(_collision_test_allow_early_out_bit))
                    {
                        goto finished;
                    }
                    break;
                }
                }
                header_index = element->next_element_index;
            }
            node_datum_index = node_header->parent_index;
            reference_index = full_result->super_node_references[reference_index].next_reference_index;
        }
        while (node_datum_index != NONE && full_result->leaf_cluster_indices[reference_index] != cluster_reference_packed_cluster_index_get(cluster_reference_packed));
    }
finished:
    return result;
}

unsigned long collision_hierarchy_static_kd_node_test_vector(
    s_collision_hierarchy_test_arguements * args,
    c_collision_bsp_test_vector_full_result const * full_result,
    real_rectangle3d const * bounds,
    c_collision_test_flags flags,
    vector3d const * vector,
    long reference_index,
    long cluster_reference_packed)
{
    s_static_array<long, k_structure_context_storage_count> local_storage;
    structure_context const * context = structure_context_get(cluster_reference_packed_valid_bsp_index_get(cluster_reference_packed), &local_storage);
    long super_node_index = full_result->super_node_references[reference_index].super_node_index;
    long internal_node_index = full_result->super_node_references[reference_index].node_index;
    s_collision_kd_hierarchy_static const * kd_hierarchy = context->collision_hierarchy;
    bool hit = false;
    unsigned long result = 0;
    long entry_index = t_collision_hierarchy_static_hash_table::find_entry(&kd_hierarchy->hash_data, cluster_reference_packed_cluster_index_get(cluster_reference_packed), super_node_index, internal_node_index);

    if (entry_index != NONE)
    {
        unsigned long bsp_mask = global_structure_bsp_active_mask_get();
        long node_index = *kd_hierarchy->hash_data.get_element(entry_index);
        assert_tag_debug_untracked_jul_11_2011(317, node_index!=NONE);
        result |= FLAG(0);
        do
        {
            s_collision_kd_hierarchy_static_node const * node = static_cast<s_collision_kd_hierarchy_static_node const *>(tag_block_get_element_with_size(&kd_hierarchy->nodes, node_index, sizeof(s_collision_kd_hierarchy_static_node)));
            for (long instance_index = 0; instance_index < node->collidable_headers.count; instance_index++)
            {
                s_collision_kd_hierarchy_static_header const * instance_reference = static_cast<s_collision_kd_hierarchy_static_header const *>(tag_block_get_element_with_size(&node->collidable_headers, instance_index, sizeof(s_collision_kd_hierarchy_static_header)));
                s_static_array<long, k_structure_context_storage_count> instance_context_storage;
                args->collision->instance_test_count++;
                if ((bsp_mask & instance_reference->bsp_mask)
                    && structure_instanced_geometry_mark(instance_reference->bsp_index, instance_reference->instance_index, instance_reference->instance_index_dword_mask)
                    && (args->instance_cull_flags & instance_reference->cull_flags).is_clear())
                {
                    if (instanced_geometry_test_vector_internal(structure_context_get(instance_reference->bsp_index, &instance_context_storage), instance_reference->instance_index, flags, args->bsp_flags, args->point, vector, args->collision))
                    {
                        assert_tag_debug_untracked_jul_11_2011(339, args->collision->type!=_collision_result_none);
                        result |= FLAG(1);
                        result |= reference_index << 16;
                        hit = true;
                        if (flags.test(_collision_test_allow_early_out_bit))
                        {
                            goto finished;
                        }
                    }
                }
            }
            node_index = node->parent_index;
            reference_index = full_result->super_node_references[reference_index].next_reference_index;
        }
        while (node_index != NONE && full_result->leaf_cluster_indices[reference_index] != cluster_reference_packed_cluster_index_get(cluster_reference_packed));
    }
finished:
    return result;
}

bool collision_hierarchy_test_point_against_cluster(
    s_collision_test_flags flags,
    c_object_collision_cull_flags object_cull_flags,
    c_instance_collision_cull_flags instance_cull_flags,
    real_point3d const * point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    s_cluster_reference cluster_reference,
    s_collision_test_point_result * result,
    s_object_marking_data * marking_data)
{
    bool hit = false;

    if (flags.collision_flags.test(_collision_test_instanced_geometry_bit))
    {
        hit = collision_hierarchy_static_point_against_cluster(flags, instance_cull_flags, point, cluster_reference, result);
    }
    if (flags.object_flags.test(_collision_test_objects_bit) && !hit)
    {
        s_static_array<long, k_structure_context_storage_count> context_storage;
        hit = collision_hierarchy_dynamic_point_against_cluster(flags, object_cull_flags, point, first_ignore_object_index, second_ignore_object_index, structure_context_get(cluster_reference.bsp_index, &context_storage), cluster_reference, result, marking_data);
    }
    return hit;
}

bool collision_hierarchy_static_point_against_cluster(
    s_collision_test_flags flags,
    c_instance_collision_cull_flags cull_flags,
    real_point3d const * point,
    s_cluster_reference cluster_reference,
    s_collision_test_point_result * result)
{
    s_static_array<long, k_structure_context_storage_count> local_storage;
    structure_context const * structure_bsp_context = structure_context_get(cluster_reference.bsp_index, &local_storage);
    s_collision_kd_hierarchy_static const * kd_hierarchy = structure_bsp_context->collision_hierarchy;
    unsigned long bsp_mask = global_structure_bsp_active_mask_get();
    long super_node_index = 0;
    long internal_super_node_index = 0;
    long entry_index = t_collision_hierarchy_static_hash_table::find_entry(&kd_hierarchy->hash_data, cluster_reference.cluster_index, super_node_index, internal_super_node_index);
    bool hit = false;

    structure_instanced_geometry_marker_begin();
    if (entry_index != NONE)
    {
        long node_index = *kd_hierarchy->hash_data.get_element(entry_index);
        while (node_index != NONE)
        {
            s_collision_kd_hierarchy_static_node const * node = static_cast<s_collision_kd_hierarchy_static_node const *>(tag_block_get_element_with_size(&kd_hierarchy->nodes, node_index, sizeof(s_collision_kd_hierarchy_static_node)));
            for (long instance_index = 0; instance_index < node->collidable_headers.count; instance_index++)
            {
                s_collision_kd_hierarchy_static_header const * instance = static_cast<s_collision_kd_hierarchy_static_header const *>(tag_block_get_element_with_size(&node->collidable_headers, instance_index, sizeof(s_collision_kd_hierarchy_static_header)));
                if ((bsp_mask & instance->bsp_mask)
                    && (cull_flags & instance->cull_flags).is_clear()
                    && structure_instanced_geometry_mark(instance->bsp_index, instance->instance_index, instance->instance_index_dword_mask))
                {
                    s_static_array<long, k_structure_context_storage_count> instance_context_storage;
                    structure_context const * context = structure_context_get(instance->bsp_index, &instance_context_storage);
                    if ((cull_flags & instance->cull_flags).is_clear()
                        && instanced_geometry_test_point_internal(context, instance->instance_index, flags.collision_flags, point))
                    {
                        hit = true;
                        result->type = _collision_result_instanced_geometry;
                        result->structure_bsp_index = instance->bsp_index;
                        result->instanced_geometry_instance_index = instance->instance_index;
                        break;
                    }
                }
            }
            if (super_node_index != NONE)
            {
                s_bsp3d_kd_super_node const * super_node = structure_context_get_super_node(structure_bsp_context, super_node_index);
                long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, internal_super_node_index);
                bool above = point->n[dimension_index] > super_node->planes[internal_super_node_index];
                node_index = node->child_indices[above];
                if (node_index != NONE)
                {
                    internal_super_node_index = bsp3d_kd_super_node_child_index_get(internal_super_node_index, above);
                    if (!VALID_INDEX(internal_super_node_index, k_super_node_node_count))
                    {
                        long child_index = super_node->child_indices[internal_super_node_index];
                        assert_tag_debug_untracked_jul_11_2011(426, child_index!=k_super_node_unused_super_node_child_index);
                        if (!BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index))
                        {
                            super_node_index = child_index;
                            internal_super_node_index = 0;
                        }
                        else
                        {
                            super_node_index = NONE;
                        }
                    }
                }
            }
            else
            {
                break;
            }
        }
    }
    structure_instanced_geometry_marker_end();
    return hit;
}

inline s_bsp3d_kd_super_node const * structure_context_get_super_node(structure_context const * context, long super_node_index)
{
    assert_tag_debug_untracked_jul_11_2011(204, context->super_nodes!=NULL && VALID_INDEX(super_node_index, context->super_node_count));
    return &context->super_nodes[super_node_index];
}

bool collision_hierarchy_dynamic_point_against_cluster(
    s_collision_test_flags flags,
    c_object_collision_cull_flags cull_flags,
    real_point3d const * point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    structure_context const * structure_context,
    s_cluster_reference cluster_reference,
    s_collision_test_point_result * result,
    s_object_marking_data * marking_data)
{
    long super_node_index = 0;
    long internal_node_index = 0;
    s_collision_hierarchy_hash_table_key root_key = collision_hierarchy_hash_table_key_get(cluster_reference, super_node_index, internal_node_index);
    bool hit = false;

    assert_tag_debug_untracked_jul_11_2011(469, structure_context->structure_bsp_index==cluster_reference.bsp_index);
    long current_node_index;
    if ((current_node_index = collision_hierarchy_hash_table_find(root_key)) != NONE)
    {
        unsigned short object_type_mask = static_cast<unsigned short>((flags.object_flags.get_unsafe() & 0x7FFF) >> 1);
        while (current_node_index != NONE)
        {
            s_collision_hierarchy_node_header const * node_header = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, current_node_index);
            s_bsp3d_kd_super_node const * super_node = structure_context_get_super_node(structure_context, super_node_index);
            long header_index = node_header->first_element_index;
            while (header_index != NONE)
            {
                s_collision_hierarchy_element_header const * element = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, header_index);
                switch (element->payload.reference.type)
                {
                case _collision_hierarchy_element_type_object:
                {
                    s_collision_hierarchy_object_payload const * object_payload = buffer_cast_const<s_collision_hierarchy_object_payload>(&element->payload);
                    s_collision_hierarchy_object_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_reference>(&element->payload.reference);
                    s_object_cluster_payload const * payload = object_payload;
                    long object_index = object_reference->object_index;
                    if (object_mark(object_reference->object_index, marking_data)
                        && (object_type_mask & FLAG(static_cast<char>(payload->object_type)))
                        && (cull_flags & payload->collision_cull_flags).is_clear()
                        && point_in_sphere(point, &payload->bounding_sphere_center, payload->bounding_sphere_radius)
                        && object_index != first_ignore_object_index
                        && object_index != second_ignore_object_index
                        && object_test_point_internal(object_index, true, flags, point, first_ignore_object_index, second_ignore_object_index))
                    {
                        hit = true;
                        result->type = _collision_result_object;
                        result->object_index = object_index;
                        goto finished;
                    }
                    break;
                }
                }
                header_index = element->next_element_index;
            }
            if (node_header->child_indices[0] != NONE || node_header->child_indices[1] != NONE)
            {
                long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, internal_node_index);
                bool above = point->n[dimension_index] > super_node->planes[internal_node_index];
                current_node_index = node_header->child_indices[above];
                if (current_node_index != NONE)
                {
                    super_node_child_get(super_node, &super_node_index, &internal_node_index, above);
                }
            }
            else
            {
                current_node_index = NONE;
            }
        }
    }
finished:
    return hit;
}

void collision_hierarchy_test_sphere_against_cluster(
    s_collision_test_flags flags,
    c_object_collision_cull_flags object_cull_flags,
    c_instance_collision_cull_flags instance_cull_flags,
    real_point3d const * center,
    float radius,
    float height,
    float width,
    long first_ignore_object_index,
    long second_ignore_object_index,
    s_cluster_reference cluster_reference,
    collision_feature_list * features,
    s_object_marking_data * marking_data)
{
    real_rectangle3d bounds = *global_null_rectangle3d;

    real_rectangle3d_enclose_point(&bounds, center);
    real_rectangle3d_expand(&bounds, radius, &bounds);
    if (flags.object_flags.test(_collision_test_objects_bit))
    {
        s_collision_hierarchy_element_reference object_elements[2048];
        s_static_array<long, k_structure_context_storage_count> context_storage;
        long element_count = collision_hierarhcy_dynamic_test_aabb_against_cluster(
            flags,
            object_cull_flags,
            packed_object_mask_from_object_mask(flags.object_flags),
            FLAG(_collision_hierarchy_element_type_object_spatial),
            &bounds,
            center,
            radius,
            structure_context_get(cluster_reference.bsp_index, &context_storage),
            cluster_reference,
            object_elements,
            NUMBEROF(object_elements),
            marking_data,
            NULL,
            NULL);
        for (long element_index = 0; element_index < element_count; element_index++)
        {
            s_collision_hierarchy_object_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_reference>(&object_elements[element_index]);
            object_get_features_in_sphere(object_reference->object_index, flags, center, radius, height, width, first_ignore_object_index, second_ignore_object_index, features);
        }
    }
    if (flags.collision_flags.test(_collision_test_instanced_geometry_bit))
    {
        s_structure_instance_reference instances[1024];
        s_static_array<long, k_structure_context_storage_count> local_storage;
        s_static_array<long, k_structure_context_storage_count> instance_storage;
        long found_instance_count = collision_hierarhcy_static_test_aabb_against_cluster(
            &bounds,
            center,
            radius,
            instance_cull_flags,
            structure_context_get(cluster_reference.bsp_index, &local_storage),
            cluster_reference,
            instances,
            NUMBEROF(instances));
        for (long instance_index = 0; instance_index < found_instance_count; instance_index++)
        {
            instanced_geometry_get_features_in_sphere(structure_context_get(instances[instance_index].structure_bsp_index, &instance_storage), instances[instance_index].instance_index, flags.collision_flags, center, radius, height, width, features);
        }
    }
}

long collision_hierarhcy_static_test_aabb_against_cluster(
    real_rectangle3d const * bounds,
    real_point3d const * center,
    float radius,
    c_instance_collision_cull_flags cull_flags,
    structure_context const * context,
    s_cluster_reference cluster_reference,
    s_structure_instance_reference * instances,
    long maximum_instance_count)
{
    s_collision_kd_hierarchy_static const * static_kd_hierarchy = context->collision_hierarchy;
    unsigned long bsp_mask = global_structure_bsp_active_mask_get();
    long entry_index = t_collision_hierarchy_static_hash_table::find_entry(&static_kd_hierarchy->hash_data, cluster_reference.cluster_index, 0, 0);
    long stack_size = 0;
    long output_count = 0;
    s_static_array<s_hierarchy_stack_element, k_collision_hiearchy_traversal_stack_size> stack;

    if (entry_index != NONE)
    {
        static_stack_element_get(&stack[stack_size++], bounds, 0, 0, *static_kd_hierarchy->hash_data.get_element(entry_index), false);
        while (stack_size != 0)
        {
            s_hierarchy_stack_element element_header = stack[--stack_size];
            s_collision_kd_hierarchy_static_node const * node = static_cast<s_collision_kd_hierarchy_static_node const *>(tag_block_get_element_with_size(&static_kd_hierarchy->nodes, element_header.node_index, sizeof(s_collision_kd_hierarchy_static_node)));
            s_bsp3d_kd_super_node const * super_node = structure_context_get_super_node(context, element_header.super_node_index);
            for (long instance_index = 0; instance_index < node->collidable_headers.count; instance_index++)
            {
                s_collision_kd_hierarchy_static_header const * instance = static_cast<s_collision_kd_hierarchy_static_header const *>(tag_block_get_element_with_size(&node->collidable_headers, instance_index, sizeof(s_collision_kd_hierarchy_static_header)));
                if ((cull_flags & instance->cull_flags).is_clear()
                    && (bsp_mask & instance->bsp_mask)
                    && structure_instanced_geometry_mark(instance->bsp_index, instance->instance_index, instance->instance_index_dword_mask)
                    && output_count < maximum_instance_count)
                {
                    structure_instance_reference_set(&instances[output_count++], instance->bsp_index, instance->instance_index);
                }
            }
            if (VALID_COUNT(stack_size + NUMBEROF(node->child_indices), k_collision_hiearchy_traversal_stack_size))
            {
                for (long child_index = 0; child_index < NUMBEROF(node->child_indices); child_index++)
                {
                    if (node->child_indices[child_index] != NONE)
                    {
                        long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, element_header.internal_node_index);
                        bool above = child_index != 0;
                        real_rectangle3d child_bounds;
                        if (rectangle_split_by_plane(&element_header.bounds, dimension_index, super_node->planes[element_header.internal_node_index], above, &child_bounds))
                        {
                            long internal_node_index = element_header.internal_node_index;
                            long super_node_index = element_header.super_node_index;
                            super_node_child_get(super_node, &super_node_index, &internal_node_index, above);
                            static_stack_element_get(&stack[stack_size++], &child_bounds, super_node_index, internal_node_index, node->child_indices[child_index], false);
                        }
                    }
                }
            }
            else
            {
                generate_event(_event_critical, "collision hiearchy k_collision_hiearchy_traversal_stack_size exceeded");
            }
        }
    }
    return output_count;
}

inline void structure_instance_reference_set(s_structure_instance_reference * reference, long structure_bsp_index, long instance_index)
{
    reference->structure_bsp_index = static_cast<short>(structure_bsp_index);
    reference->instance_index = static_cast<short>(instance_index);
}

inline s_hierarchy_stack_element const * static_stack_element_get(
    s_hierarchy_stack_element * element,
    real_rectangle3d const * bounds,
    long super_node_index,
    long internal_node_index,
    long node_index,
    bool attached_seams_read)
{
    element->bounds = *bounds;
    element->super_node_index = static_cast<short>(super_node_index);
    element->internal_node_index = static_cast<short>(internal_node_index);
    element->node_index = node_index;
    element->attached_seams_read = attached_seams_read;
    return element;
}

inline bool rectangle_split_by_plane(
    real_rectangle3d const * rectangle,
    long dimension_index,
    float distance,
    bool above,
    real_rectangle3d * result)
{
    bool split = false;
    bool is_above = distance < rectangle->m[dimension_index][0] + 0.000244140625f;
    bool below = distance > rectangle->m[dimension_index][1] - 0.000244140625f;

    if (is_above || below)
    {
        if (above == is_above)
        {
            *result = *rectangle;
            split = true;
        }
    }
    else if (IN_RANGE_EXCLUSIVE(distance, rectangle->m[dimension_index][0], rectangle->m[dimension_index][1]))
    {
        *result = *rectangle;
        result->m[dimension_index][!above] = distance;
        split = true;
    }
    return split;
}

long collision_hierarhcy_dynamic_test_aabb_against_cluster(
    s_collision_test_flags flags,
    c_object_collision_cull_flags cull_flags,
    unsigned char packed_object_mask,
    unsigned long element_type_mask,
    real_rectangle3d const * bounds,
    real_point3d const * center,
    float radius,
    structure_context const * context,
    s_cluster_reference cluster_reference,
    s_collision_hierarchy_element_reference * elements,
    long maximum_element_count,
    s_object_marking_data * marking_data,
    s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> * cluster_references,
    long * cluster_reference_count)
{
    s_dynamic_test_aabb_against_cluster_input input(
        context,
        flags,
        cull_flags,
        packed_object_mask,
        element_type_mask,
        bounds,
        center,
        radius,
        cluster_reference,
        elements,
        maximum_element_count,
        marking_data,
        cluster_reference_count,
        cluster_references);

    return collision_hierarhcy_dynamic_test_aabb_against_cluster(&input, context->super_nodes);
}

s_dynamic_test_aabb_against_cluster_input::s_dynamic_test_aabb_against_cluster_input(
    structure_context const * context,
    s_collision_test_flags flags,
    c_object_collision_cull_flags cull_flags,
    unsigned char packed_object_mask,
    unsigned long element_type_mask,
    real_rectangle3d const * bounds,
    real_point3d const * center,
    float radius,
    s_cluster_reference cluster_reference,
    s_collision_hierarchy_element_reference * elements,
    long maximum_element_count,
    s_object_marking_data * marking_data,
    long * cluster_reference_count,
    s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> * cluster_references) :
    context(context),
    flags(flags),
    cull_flags(cull_flags),
    packed_object_mask(packed_object_mask),
    element_type_mask(element_type_mask),
    bounds(bounds),
    center(center),
    radius(radius),
    cluster_reference(cluster_reference),
    elements(elements),
    maximum_element_count(maximum_element_count),
    marking_data(marking_data),
    element_count(0),
    cluster_reference_count(cluster_reference_count),
    cluster_references(cluster_references)
{
    this->object_type_mask = (this->flags.object_flags.get_unsafe() & 0x7FFF) >> 1;
    this->bsp = this->context->bsp;
    this->super_node_count = this->context->super_node_count;
}

long collision_hierarhcy_dynamic_test_aabb_against_cluster(s_dynamic_test_aabb_against_cluster_input * input, s_bsp3d_kd_super_node const * super_nodes)
{
    structure_cluster const * cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&input->context->bsp->clusters, input->cluster_reference.cluster_index, sizeof(structure_cluster)));

    if (rectangle_intersects_rectangle3d(&cluster->bounds, input->bounds))
    {
        long node_index;
        if ((node_index = collision_hierarchy_cluster_root_element_get(collision_hierarchy_hash_table_key_get(input->cluster_reference, 0, 0))) != NONE)
        {
            s_hierarchy_stack_element root_element;
            static_stack_element_get(&root_element, input->bounds, 0, 0, node_index, input->cluster_references == NULL);
            collision_hierarhcy_dynamic_test_aabb(&root_element, input, super_nodes);
        }
    }
    return input->element_count;
}

void collision_hierarhcy_dynamic_test_aabb(
    s_hierarchy_stack_element const * root_element,
    s_dynamic_test_aabb_against_cluster_input * input,
    s_bsp3d_kd_super_node const * super_nodes)
{
    s_static_array<s_hierarchy_stack_element, k_collision_hiearchy_traversal_stack_size> stack;
    long stack_size = 0;

    stack[stack_size++] = *root_element;
    while (stack_size != 0)
    {
        s_hierarchy_stack_element const * stack_entry = &stack[--stack_size];
        real_rectangle3d test_bounds = stack_entry->bounds;
        long top_super_node_index = stack_entry->super_node_index;
        long top_node_index = stack_entry->node_index;
        long top_internal_super_node_index = stack_entry->internal_node_index;
        bool seams_read = stack_entry->attached_seams_read;

    test_node:
        s_collision_hierarchy_node_header const * node = top_node_index != NONE ? DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, top_node_index) : &k_collision_hierarchy_node_header_empty;
        s_structure_super_node_mapping const * super_node_mapping = static_cast<s_structure_super_node_mapping const *>(tag_block_get_element_with_size(&input->context->super_node_mappings, top_super_node_index, sizeof(s_structure_super_node_mapping)));
        s_bsp3d_kd_super_node const * super_node = &super_nodes[top_super_node_index];

        assert_tag_debug_untracked_jul_11_2011(868, VALID_INDEX(top_internal_super_node_index, k_super_node_node_count));
        if (!seams_read && (super_node_mapping->has_traversal_geometry_mask & FLAG(top_internal_super_node_index)))
        {
            if (collision_hierarchy_read_attached_seam_cluster_info(input->context, input->cluster_reference, input->center, input->radius, input->cluster_references, input->cluster_reference_count, top_super_node_index, top_internal_super_node_index))
            {
                seams_read = true;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(885, super_nodes!=NULL && VALID_INDEX(top_super_node_index, input->super_node_count));
        if ((node->element_type_mask & input->element_type_mask) && (node->object_type_mask & input->packed_object_mask))
        {
            collision_hierarhcy_dynamic_test_aabb_test_element_headers(node->first_element_index, input);
        }
        if (VALID_COUNT(stack_size + NUMBEROF(node->child_indices), k_collision_hiearchy_traversal_stack_size))
        {
            if ((node->child_element_type_mask & input->element_type_mask)
                && (node->child_object_type_mask & input->packed_object_mask)
                && (node->child_indices[0] != NONE || node->child_indices[1] != NONE))
            {
                long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, top_internal_super_node_index);
                float distance = super_node->planes[top_internal_super_node_index];
                if (IN_RANGE_EXCLUSIVE(distance, test_bounds.m[dimension_index][0], test_bounds.m[dimension_index][1]))
                {
                    if (node->child_indices[0] != NONE || !seams_read)
                    {
                        long internal_super_node_index = top_internal_super_node_index;
                        long super_node_index = top_super_node_index;
                        if (super_node_child_get(super_node, &super_node_index, &internal_super_node_index, false))
                        {
                            assert_tag_debug_untracked_jul_11_2011(916, VALID_INDEX(internal_super_node_index, k_super_node_node_count));
                            static_stack_element_get(&stack[stack_size], &test_bounds, super_node_index, internal_super_node_index, node->child_indices[0], seams_read);
                            stack[stack_size].bounds.m[dimension_index][1] = distance;
                            stack_size++;
                        }
                        else
                        {
                            collision_hierarhcy_dynamic_test_aabb_read_leaf(super_node_mapping, node->child_indices[0], super_node_index, internal_super_node_index, seams_read, input);
                        }
                    }
                    if (node->child_indices[1] != NONE || !seams_read)
                    {
                        if (super_node_child_get(super_node, &top_super_node_index, &top_internal_super_node_index, true))
                        {
                            assert_tag_debug_untracked_jul_11_2011(933, VALID_INDEX(top_internal_super_node_index, k_super_node_node_count));
                            top_node_index = node->child_indices[1];
                            test_bounds.m[dimension_index][0] = distance;
                            goto test_node;
                        }
                        else
                        {
                            collision_hierarhcy_dynamic_test_aabb_read_leaf(super_node_mapping, node->child_indices[1], top_super_node_index, top_internal_super_node_index, seams_read, input);
                        }
                    }
                }
                else
                {
                    bool above = distance <= test_bounds.m[dimension_index][0];
                    if (node->child_indices[above] != NONE || !seams_read)
                    {
                        if (super_node_child_get(super_node, &top_super_node_index, &top_internal_super_node_index, above))
                        {
                            assert_tag_debug_untracked_jul_11_2011(956, VALID_INDEX(top_internal_super_node_index, k_super_node_node_count));
                            top_node_index = node->child_indices[above];
                            goto test_node;
                        }
                        else
                        {
                            collision_hierarhcy_dynamic_test_aabb_read_leaf(super_node_mapping, node->child_indices[above], top_super_node_index, top_internal_super_node_index, seams_read, input);
                        }
                    }
                }
            }
            else if (!seams_read)
            {
                collision_hierarchy_read_attached_seam_cluster_info(input->context, input->cluster_reference, input->center, input->radius, input->cluster_references, input->cluster_reference_count, super_node_mapping->non_terminal_traversal_geometry_index);
                seams_read = true;
            }
        }
        else
        {
            generate_event(_event_critical, "collision hiearchy k_collision_hiearchy_traversal_stack_size exceeded");
        }
    }
}

void collision_hierarhcy_dynamic_test_aabb_test_element_headers(long element_index, s_dynamic_test_aabb_against_cluster_input * input)
{
    while (element_index != NONE)
    {
        s_collision_hierarchy_element_header const * element = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, element_index);
        if (input->element_count < input->maximum_element_count && (input->element_type_mask & FLAG(element->payload.reference.type)))
        {
            switch (element->payload.reference.type)
            {
            case _collision_hierarchy_element_type_object_spatial:
            {
                s_collision_hierarchy_object_spatial_payload const * object_payload = buffer_cast_const<s_collision_hierarchy_object_spatial_payload>(&element->payload);
                s_collision_hierarchy_object_spatial_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_spatial_reference>(&element->payload.reference);
                if (object_mark(object_reference->object_index, input->marking_data))
                {
                    s_object_cluster_payload const * payload = object_payload;
                    if (((input->object_type_mask & FLAG(static_cast<char>(payload->object_type))) || input->flags.object_flags.test(_collision_test_objects_bit_15))
                        && (input->cull_flags & payload->collision_cull_flags).is_clear()
                        && point_in_sphere(input->center, &payload->bounding_sphere_center, (input->radius) + payload->bounding_sphere_radius)
                        && ((payload->visibility_flags & FLAG(1))
                            || point_in_sphere(
                                input->center,
                                &static_cast<s_object_data const *>(object_get_and_verify_type(object_reference->object_index, NONE))->bounding_sphere_center,
                                (input->radius) + static_cast<s_object_data const *>(object_get_and_verify_type(object_reference->object_index, NONE))->bounding_sphere_radius)))
                    {
                        input->elements[input->element_count] = element->payload.reference;
                        input->element_count++;
                    }
                }
                break;
            }
            }
        }
        element_index = element->next_element_index;
    }
}

void collision_hierarhcy_dynamic_test_aabb_read_leaf(
    s_structure_super_node_mapping const * super_node_mapping,
    long node_index,
    long super_node_index,
    long internal_node_index,
    bool attached_seams_read,
    s_dynamic_test_aabb_against_cluster_input * input)
{
    if (!attached_seams_read && (super_node_mapping->has_traversal_geometry_mask & FLAG(internal_node_index)))
    {
        collision_hierarchy_read_attached_seam_cluster_info(input->context, input->cluster_reference, input->center, input->radius, input->cluster_references, input->cluster_reference_count, super_node_index, internal_node_index);
    }
    if (node_index != NONE)
    {
        s_collision_hierarchy_node_header const * node = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, node_index);
        if (node->element_type_mask & input->element_type_mask)
        {
            collision_hierarhcy_dynamic_test_aabb_test_element_headers(node->first_element_index, input);
        }
    }
}

long collision_hierarchy_test_sphere_against_cluster_instances(
    c_instance_collision_cull_flags cull_flags,
    real_point3d const * center,
    float radius,
    s_cluster_reference cluster_reference,
    s_structure_instance_reference * instances,
    long maximum_instance_count)
{
    real_rectangle3d bounds = *global_null_rectangle3d;
    s_static_array<long, k_structure_context_storage_count> context_storage;

    real_rectangle3d_enclose_point(&bounds, center);
    real_rectangle3d_expand(&bounds, radius, &bounds);
    long instance_count = 0;
    instance_count = collision_hierarhcy_static_test_aabb_against_cluster(&bounds, center, radius, cull_flags, structure_context_get(cluster_reference.bsp_index, &context_storage), cluster_reference, instances, maximum_instance_count);
    return instance_count;
}

long collision_hierarchy_objects_in_sphere(
    s_collision_test_flags flags,
    c_object_collision_cull_flags cull_flags,
    real_point3d const * center,
    float radius,
    s_cluster_reference cluster_reference,
    long * object_indices,
    long maximum_object_count,
    s_object_marking_data * marking_data)
{
    long object_count = 0;

    if (cluster_reference_valid(cluster_reference))
    {
        s_static_array<long, k_structure_context_storage_count> structure_context_buffer;
        unsigned char packed_mask = packed_object_mask_from_object_mask(flags.object_flags);
        s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> cluster_references;
        real_rectangle3d bounds = *global_null_rectangle3d;
        long cluster_count = 0;
        cluster_references[cluster_count++] = cluster_reference;
        long total_cluster_reference_count = cluster_count;

        real_rectangle3d_enclose_point(&bounds, center);
        real_rectangle3d_expand(&bounds, radius, &bounds);
        structure_cluster_marker_begin(true);
        for (long cluster_index = 0; cluster_index < cluster_count; cluster_index++)
        {
            s_cluster_reference current_cluster_reference = cluster_references[cluster_index];
            long first_object_index = object_count;
            long element_index = 0;
            s_collision_hierarchy_element_reference element_buffer[2048];
            long element_count = collision_hierarhcy_dynamic_test_aabb_against_cluster(
                flags,
                cull_flags,
                packed_mask,
                FLAG(_collision_hierarchy_element_type_object_spatial),
                &bounds,
                center,
                radius,
                structure_context_get(current_cluster_reference.bsp_index, &structure_context_buffer),
                current_cluster_reference,
                element_buffer,
                NUMBEROF(element_buffer),
                marking_data,
                &cluster_references,
                &total_cluster_reference_count);
            cluster_count = total_cluster_reference_count;
            object_count = object_count + element_count > maximum_object_count ? maximum_object_count : object_count + element_count;
            for (long object_index = first_object_index; object_index < object_count; object_index++)
            {
                s_collision_hierarchy_object_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_reference>(&element_buffer[element_index]);
                assert_tag_debug_untracked_jul_11_2011(1184, VALID_INDEX(element_index, element_count));
                object_indices[object_index] = object_reference->object_index;
                element_index++;
            }
            assert_tag_debug_untracked_jul_11_2011(1190, element_index==element_count || object_count==maximum_object_count);
        }
        structure_cluster_marker_end();
    }
    return object_count;
}

long collision_hierarchy_objects_in_sphere_attached(
    long attached_element_index,
    s_collision_test_flags flags,
    c_object_collision_cull_flags cull_flags,
    real_point3d const * center,
    float radius,
    s_cluster_reference cluster_reference,
    long * object_indices,
    long maximum_object_count,
    s_object_marking_data * marking_data)
{
    real_rectangle3d aabb = *global_null_rectangle3d;
    long object_count = 0;

    real_rectangle3d_enclose_point(&aabb, center);
    real_rectangle3d_expand(&aabb, radius, &aabb);
    while (attached_element_index != NONE)
    {
        s_collision_hierarchy_element_header const * element_header = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, attached_element_index);
        s_collision_hierarchy_node_header const * node_header = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, element_header->node_index);
        long first_index = object_count;
        long element_index = 0;
        s_collision_hierarchy_element_reference element_references[2048];
        s_static_array<long, k_structure_context_storage_count> local_storage;
        long element_count = collision_hierarhcy_dynamic_test_aabb_against_node(
            element_header->node_index,
            flags,
            cull_flags,
            packed_object_mask_from_object_mask(flags.object_flags),
            FLAG(_collision_hierarchy_element_type_object_spatial),
            &aabb,
            center,
            radius,
            structure_context_get(cluster_reference_packed_valid_bsp_index_get(node_header->key.cluster_reference), &local_storage),
            element_references,
            NUMBEROF(element_references),
            marking_data);
        object_count = object_count + element_count > maximum_object_count ? maximum_object_count : object_count + element_count;
        for (long object_index = first_index; object_index < object_count; object_index++)
        {
            s_collision_hierarchy_object_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_reference>(&element_references[element_index]);
            assert_tag_debug_untracked_jul_11_2011(1317, VALID_INDEX(element_index, element_count));
            object_indices[object_index] = object_reference->object_index;
            element_index++;
        }
        assert_tag_debug_untracked_jul_11_2011(1323, element_index==element_count || object_count==maximum_object_count);
        attached_element_index = element_header->next_reference_element_index;
    }
    return object_count;
}

long collision_hierarhcy_dynamic_test_aabb_against_node(
    long node_index,
    s_collision_test_flags flags,
    c_object_collision_cull_flags cull_flags,
    unsigned char packed_object_mask,
    unsigned long element_type_mask,
    real_rectangle3d const * bounds,
    real_point3d const * center,
    float radius,
    structure_context const * context,
    s_collision_hierarchy_element_reference * elements,
    long maximum_element_count,
    s_object_marking_data * marking_data)
{
    s_collision_hierarchy_node_header const * node = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, node_index);
    s_dynamic_test_aabb_against_cluster_input input(
        context,
        flags,
        cull_flags,
        packed_object_mask,
        element_type_mask,
        bounds,
        center,
        radius,
        cluster_reference_get(node->key.cluster_reference),
        elements,
        maximum_element_count,
        marking_data,
        NULL,
        NULL);

    return collision_hierarhcy_dynamic_test_aabb_against_node(&input, node_index);
}

long collision_hierarhcy_dynamic_test_aabb_against_node(s_dynamic_test_aabb_against_cluster_input * input, long node_index)
{
    s_collision_hierarchy_node_header const * node = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, node_index);

    // test the elements attached to every ancestor of the node
    {
        long parent_index = node->parent_index;
        while (parent_index != NONE)
        {
            s_collision_hierarchy_node_header const * parent = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, parent_index);
            if (parent->element_type_mask & input->element_type_mask)
            {
                collision_hierarhcy_dynamic_test_aabb_test_element_headers(parent->first_element_index, input);
            }
            parent_index = parent->parent_index;
        }
    }

    // test the node and everything below it
    {
        long super_node_index = node->key.super_node_index;
        long internal_node_index = node->key.internal_node_index;
        if (internal_node_index >= k_super_node_node_count)
        {
            assert_tag_debug_untracked_jul_11_2011(1229, node->child_indices[0]==NONE && node->child_indices[1]==NONE);
            if (node->element_type_mask & input->element_type_mask)
            {
                collision_hierarhcy_dynamic_test_aabb_test_element_headers(node->first_element_index, input);
            }
        }
        else
        {
            s_hierarchy_stack_element root_element;
            static_stack_element_get(&root_element, input->bounds, super_node_index, internal_node_index, node_index, true);
            collision_hierarhcy_dynamic_test_aabb(&root_element, input, input->context->super_nodes);
        }
    }

    return input->element_count;
}

void collision_hierarhcy_dynamic_test_cone_against_cluster(s_dynamic_test_cone_against_cluster_input * input, s_cluster_reference cluster_reference)
{
    s_static_array<s_hierarchy_stack_element, k_collision_hiearchy_traversal_stack_size> node_stack;
    long stack_top = 0;
    s_bsp3d_kd_super_node const * super_nodes = input->context->super_nodes;
    s_collision_hierarchy_hash_table_key hash_table_key;

    hash_table_key.super_node_index = 0;
    hash_table_key.internal_node_index = 0;
    hash_table_key.cluster_reference = cluster_reference.packed_value;

    long node_index = collision_hierarchy_cluster_root_element_get(hash_table_key);
    structure_cluster const * cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&input->context->bsp->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)));
    AxisAlignedBox box;

    AxisAlignedBox_from_real_rectangle3d(&box, &cluster->bounds);
    if (IntersectAxisAlignedBox6Planes(&box, input->planes[0], input->planes[1], input->planes[2], input->planes[3], input->planes[4], input->planes[5]))
    {
        static_stack_element_get(&node_stack[stack_top++], &static_cast<structure_cluster const *>(tag_block_get_element_with_size(&input->context->bsp->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)))->bounds, 0, 0, node_index, true);
    }
    while (stack_top != 0)
    {
        s_hierarchy_stack_element const * stack_entry = &node_stack[--stack_top];
        real_rectangle3d test_bounds = stack_entry->bounds;
        long top_super_node_index = stack_entry->super_node_index;
        long top_node_index = stack_entry->node_index;
        long top_internal_super_node_index = stack_entry->internal_node_index;
        bool seams_read = stack_entry->attached_seams_read;

    test_node:
        s_collision_hierarchy_node_header const * node = top_node_index != NONE ? DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, top_node_index) : &k_collision_hierarchy_node_header_empty;
        s_structure_super_node_mapping const * super_node_mapping = static_cast<s_structure_super_node_mapping const *>(tag_block_get_element_with_size(&input->context->super_node_mappings, top_super_node_index, sizeof(s_structure_super_node_mapping)));
        s_bsp3d_kd_super_node const * super_node = &super_nodes[top_super_node_index];

        assert_tag_debug_untracked_jul_11_2011(1488, VALID_INDEX(top_internal_super_node_index, k_super_node_node_count));
        if (!seams_read && (super_node_mapping->has_traversal_geometry_mask & FLAG(top_internal_super_node_index)))
        {
            if (collision_hierarchy_read_attached_seam_cluster_info(input->context, cluster_reference, top_super_node_index, top_internal_super_node_index, input->planes, input->origin, input->direction, input->length, input->sine_angle, input->cosine_angle, &input->cluster_references, &input->cluster_count))
            {
                seams_read = true;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(1509, super_nodes!=NULL && VALID_INDEX(top_super_node_index, input->context->super_node_count));
        if ((node->element_type_mask & input->element_type_mask) && (node->object_type_mask & input->packed_object_mask))
        {
            collision_hierarhcy_dynamic_test_frustum_test_element_headers(node->first_element_index, input);
        }
        if (VALID_COUNT(stack_top + NUMBEROF(node->child_indices), k_collision_hiearchy_traversal_stack_size))
        {
            if (!seams_read
                || ((node->child_element_type_mask & input->element_type_mask)
                    && (node->child_object_type_mask & input->packed_object_mask)
                    && (node->child_indices[0] != NONE || node->child_indices[1] != NONE)))
            {
                long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, top_internal_super_node_index);
                float distance = super_node->planes[top_internal_super_node_index];
                if (IN_RANGE_EXCLUSIVE(distance, test_bounds.m[dimension_index][0], test_bounds.m[dimension_index][1]))
                {
                    if (node->child_indices[0] != NONE || !seams_read)
                    {
                        long internal_super_node_index = top_internal_super_node_index;
                        long super_node_index = top_super_node_index;
                        if (super_node_child_get(super_node, &super_node_index, &internal_super_node_index, false))
                        {
                            assert_tag_debug_untracked_jul_11_2011(1539, VALID_INDEX(internal_super_node_index, k_super_node_node_count));
                            static_stack_element_get(&node_stack[stack_top], &test_bounds, super_node_index, internal_super_node_index, node->child_indices[0], seams_read);
                            node_stack[stack_top].bounds.m[dimension_index][1] = distance;
                            stack_top++;
                        }
                        else
                        {
                            collision_hierarhcy_dynamic_test_frustum_read_leaf(super_node_mapping, cluster_reference, node->child_indices[0], super_node_index, internal_super_node_index, seams_read, input);
                        }
                    }
                    if (node->child_indices[1] != NONE || !seams_read)
                    {
                        if (super_node_child_get(super_node, &top_super_node_index, &top_internal_super_node_index, true))
                        {
                            assert_tag_debug_untracked_jul_11_2011(1556, VALID_INDEX(top_internal_super_node_index, k_super_node_node_count));
                            top_node_index = node->child_indices[1];
                            test_bounds.m[dimension_index][0] = distance;
                            goto test_node;
                        }
                        else
                        {
                            collision_hierarhcy_dynamic_test_frustum_read_leaf(super_node_mapping, cluster_reference, node->child_indices[1], top_super_node_index, top_internal_super_node_index, seams_read, input);
                        }
                    }
                }
                else
                {
                    bool above = distance <= test_bounds.m[dimension_index][0];
                    if (node->child_indices[above] != NONE || !seams_read)
                    {
                        if (super_node_child_get(super_node, &top_super_node_index, &top_internal_super_node_index, above))
                        {
                            assert_tag_debug_untracked_jul_11_2011(1579, VALID_INDEX(top_internal_super_node_index, k_super_node_node_count));
                            top_node_index = node->child_indices[above];
                            goto test_node;
                        }
                        else
                        {
                            collision_hierarhcy_dynamic_test_frustum_read_leaf(super_node_mapping, cluster_reference, node->child_indices[above], top_super_node_index, top_internal_super_node_index, seams_read, input);
                        }
                    }
                }
            }
        }
        else
        {
            generate_event(_event_critical, "collision hiearchy k_collision_hiearchy_traversal_stack_size exceeded");
        }
    }
}

void collision_hierarhcy_dynamic_test_frustum_test_element_headers(long element_index, s_dynamic_test_cone_against_cluster_input * input)
{
    while (element_index != NONE)
    {
        s_collision_hierarchy_element_header const * element = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, element_index);
        if (input->element_count < input->maximum_element_count && (input->element_type_mask & FLAG(element->payload.reference.type)))
        {
            switch (element->payload.reference.type)
            {
            case _collision_hierarchy_element_type_object_spatial:
            {
                s_collision_hierarchy_object_spatial_payload const * object_payload = buffer_cast_const<s_collision_hierarchy_object_spatial_payload>(&element->payload);
                s_collision_hierarchy_object_spatial_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_spatial_reference>(&element->payload.reference);
                if (object_mark(object_reference->object_index, input->marking_data))
                {
                    s_object_cluster_payload const * payload = object_payload;
                    if ((input->flags.object_flags.get_unsafe() & FLAG(static_cast<char>(payload->object_type) + _collision_test_objects_first_type_bit))
                        && (input->cull_flags & payload->collision_cull_flags).is_clear()
                        && intersect_sphere_6_planes(input->planes, &payload->bounding_sphere_center, payload->bounding_sphere_radius))
                    {
                        if (payload->visibility_flags & FLAG(1))
                        {
                            if (sphere_intersects_cone3d(&payload->bounding_sphere_center, payload->bounding_sphere_radius, input->origin, input->direction, input->length, input->sine_angle, input->cosine_angle))
                            {
                                input->elements[input->element_count] = element->payload.reference;
                                input->element_count++;
                            }
                        }
                        else
                        {
                            s_object_data const * object = static_cast<s_object_data const *>(object_get_and_verify_type(object_reference->object_index, NONE));
                            if (sphere_intersects_cone3d(&object->bounding_sphere_center, object->bounding_sphere_radius, input->origin, input->direction, input->length, input->sine_angle, input->cosine_angle))
                            {
                                input->elements[input->element_count] = element->payload.reference;
                                input->element_count++;
                            }
                        }
                    }
                }
                break;
            }
            }
        }
        element_index = element->next_element_index;
    }
}

void FastIntersectSpherePlane(FXMVECTOR center, FXMVECTOR radius, FXMVECTOR plane, XMVECTOR & outside, XMVECTOR & inside)
{
    XMVECTOR distance = XMVector4Dot(center, plane);

    outside = XMVectorGreater(distance, radius);
    inside = XMVectorLess(distance, -radius);
}

void collision_hierarhcy_dynamic_test_frustum_read_leaf(
    s_structure_super_node_mapping const * super_node_mapping,
    s_cluster_reference cluster_reference,
    long node_index,
    long super_node_index,
    long internal_node_index,
    bool attached_seams_read,
    s_dynamic_test_cone_against_cluster_input * input)
{
    if (!attached_seams_read && (super_node_mapping->has_traversal_geometry_mask & FLAG(internal_node_index)))
    {
        collision_hierarchy_read_attached_seam_cluster_info(input->context, cluster_reference, super_node_index, internal_node_index, input->planes, input->origin, input->direction, input->length, input->sine_angle, input->cosine_angle, &input->cluster_references, &input->cluster_count);
    }
    if (node_index != NONE)
    {
        s_collision_hierarchy_node_header const * node = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, node_index);
        if (node->element_type_mask & input->element_type_mask)
        {
            collision_hierarhcy_dynamic_test_frustum_test_element_headers(node->first_element_index, input);
        }
    }
}

long collision_hierarchy_objects_in_cone(
    s_collision_test_flags flags,
    c_object_collision_cull_flags cull_flags,
    real_point3d const * origin,
    vector3d const * direction,
    float length,
    float angle,
    s_cluster_reference cluster_reference,
    long * object_indices,
    long maximum_object_count,
    bool debug_render)
{
    long object_count = 0;

    if (cluster_reference_valid(cluster_reference))
    {
        s_dynamic_test_cone_against_cluster_input input;
        s_object_marking_data marking_data;
        float slope = tangent(angle);
        float adjacent = 1.0f;
        float hypotenuse = square_root(SQR(slope) + SQR(adjacent));
        float inverse_length = 1.0f / hypotenuse;
        adjacent *= inverse_length;
        slope *= inverse_length;
        assert_tag_debug_untracked_jul_11_2011(1651, realcmp(square_root(SQR(slope)+SQR(adjacent)), 1.0f));

        input.context = NULL;
        input.flags = flags;
        input.cull_flags = cull_flags;
        input.packed_object_mask = packed_object_mask_from_object_mask(flags.object_flags);
        input.element_type_mask = FLAG(_collision_hierarchy_element_type_object_spatial);
        input.cluster_count = 1;
        input.cluster_references[0] = cluster_reference;

        plane3d * planes = reinterpret_cast<plane3d *>(input.planes);
        vector3d vertical;
        real_matrix4x3 matrix;
        generate_up_vector3d(direction, &vertical);
        matrix4x3_from_point_and_vectors(&matrix, origin, direction, &vertical);
        set_real_plane3d(&planes[0], -1.0f, 0.0f, 0.0f, 0.0f);
        set_real_plane3d(&planes[1], 1.0f, 0.0f, 0.0f, length);
        set_real_plane3d(&planes[2], -slope, 0.0f, adjacent, 0.0f);
        set_real_plane3d(&planes[3], -slope, 0.0f, -adjacent, 0.0f);
        set_real_plane3d(&planes[4], -slope, adjacent, 0.0f, 0.0f);
        set_real_plane3d(&planes[5], -slope, -adjacent, 0.0f, 0.0f);
        for (long plane_index = 0; plane_index < 6; plane_index++)
        {
            normalize3d(&planes[plane_index].n);
            matrix4x3_transform_plane(&matrix, &planes[plane_index], &planes[plane_index]);
            planes[plane_index].d *= -1.0f;
        }
        if (debug_render)
        {
            plane3d debug_planes[6];
            memcpy(debug_planes, input.planes, sizeof(debug_planes));
            for (long debug_plane_index = 0; debug_plane_index < NUMBEROF(debug_planes); debug_plane_index++)
            {
                debug_planes[debug_plane_index].d *= -1.0f;
                plane3d_negate(&debug_planes[debug_plane_index], &debug_planes[debug_plane_index]);
            }
            render_debug_convex_shape(false, debug_planes, NUMBEROF(debug_planes), global_origin3d, global_real_argb_purple);
        }

        input.origin = origin;
        input.direction = direction;
        input.length = length;
        input.sine_angle = sine(angle);
        input.cosine_angle = cosine(angle);
        input.cluster_count = structure_clusters_in_cone(cluster_reference, origin, direction, length, input.sine_angle, input.cosine_angle, input.planes, input.cluster_references.get_count(), input.cluster_references.get_elements(), NULL);
        input.marking_data = object_marker_begin(&marking_data);
        for (long cluster_index = 0; cluster_index < input.cluster_count; cluster_index++)
        {
            s_cluster_reference current_cluster_reference = input.cluster_references[cluster_index];
            long first_object_index = object_count;
            long element_index = 0;
            s_static_array<long, k_structure_context_storage_count> local_storage;
            s_collision_hierarchy_element_reference element_buffer[2048];
            structure_context const * bsp_context = structure_context_get(current_cluster_reference.bsp_index, &local_storage);

            input.context = bsp_context;
            input.bsp = bsp_context->bsp;
            input.elements = element_buffer;
            input.maximum_element_count = NUMBEROF(element_buffer);
            input.element_count = 0;
            collision_hierarhcy_dynamic_test_cone_against_cluster(&input, current_cluster_reference);
            object_count = object_count + input.element_count > maximum_object_count ? maximum_object_count : object_count + input.element_count;
            for (long object_index = first_object_index; object_index < object_count; object_index++)
            {
                s_collision_hierarchy_object_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_reference>(&element_buffer[element_index]);
                assert_tag_debug_untracked_jul_11_2011(1744, VALID_INDEX(element_index, input.element_count));
                object_indices[object_index] = object_reference->object_index;
                element_index++;
            }
            assert_tag_debug_untracked_jul_11_2011(1750, element_index==input.element_count || object_count==maximum_object_count);
        }
        object_marker_end(input.marking_data);
    }
    return object_count;
}

inline void set_real_plane3d(plane3d * plane, float i, float j, float k, float d)
{
    set_real_vector3d(&plane->n, i, j, k);
    plane->d = d;
}

long collision_hierarchy_cluster_get_first_object_and_payload(
    s_collisoin_hierarchy_cluster_iterator * iterator,
    s_cluster_reference cluster_reference,
    s_object_marking_data * marking_data,
    s_object_cluster_payload const ** payload)
{
    collision_hierarchy_cluster_iterator_initialize(iterator, FLAG(_collision_hierarchy_element_type_object), cluster_reference);
    return collision_hierarchy_cluster_get_next_object_and_payload(iterator, marking_data, payload);
}

void collision_hierarchy_cluster_iterator_initialize(
    s_collisoin_hierarchy_cluster_iterator * iterator,
    unsigned long element_type_mask,
    s_cluster_reference cluster_reference)
{
    s_collision_hierarchy_hash_table_key key = collision_hierarchy_hash_table_key_get(cluster_reference, 0, 0);

    iterator->node_stack.clear();
    iterator->element_index = NONE;
    iterator->element_type_mask = element_type_mask;

    long node_index;
    if ((node_index = collision_hierarchy_hash_table_find(key)) != NONE)
    {
        iterator->node_stack.push_back(node_index);
        iterator->element_index = NONE;
    }
}

long collision_hierarchy_cluster_get_next_object_and_payload(
    s_collisoin_hierarchy_cluster_iterator * iterator,
    s_object_marking_data * marking_data,
    s_object_cluster_payload const ** payload)
{
    long object_index = NONE;

    do
    {
        long element_index = collision_hierarchy_cluster_get_next_element(iterator);
        if (element_index != NONE)
        {
            s_collision_hierarchy_element_header const * element = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, element_index);
            s_collision_hierarchy_object_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_reference>(&element->payload.reference);
            if (object_mark(object_reference->object_index, marking_data))
            {
                s_collision_hierarchy_object_payload const * object_payload = buffer_cast_const<s_collision_hierarchy_object_payload>(&element->payload);
                object_index = object_reference->object_index;
                *payload = object_payload;
            }
        }
        else
        {
            break;
        }
    }
    while (object_index == NONE);
    return object_index;
}

long collision_hierarchy_cluster_get_next_element(s_collisoin_hierarchy_cluster_iterator * iterator)
{
    long result = NONE;

    while (result == NONE && !iterator->node_stack.empty())
    {
        if (iterator->element_index == NONE)
        {
            iterator->element_index = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, *iterator->node_stack.get_top())->first_element_index;
        }
        else
        {
            iterator->element_index = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, iterator->element_index)->next_element_index;
        }
        if (iterator->element_index != NONE)
        {
            do
            {
                long element_type = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, iterator->element_index)->payload.reference.type;
                if (iterator->element_type_mask & FLAG(element_type))
                {
                    result = iterator->element_index;
                    break;
                }
                iterator->element_index = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, iterator->element_index)->next_element_index;
            }
            while (iterator->element_index != NONE);
        }
        if (iterator->element_index == NONE)
        {
            s_collision_hierarchy_node_header const * node = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, *iterator->node_stack.get_top());
            iterator->node_stack.pop();
            for (long child_index = 0; child_index < NUMBEROF(node->child_indices); child_index++)
            {
                if (node->child_indices[child_index] != NONE)
                {
                    iterator->node_stack.push_back(node->child_indices[child_index]);
                }
            }
        }
    }
    return result;
}

void collision_hierarchy_cluster_test_frustum(
    s_cluster_reference cluster_reference,
    c_visibility_collection * collection,
    long region_cluster_index,
    s_object_marking_data * marking_data,
    s_object_user_marking_data * user_marking_data,
    long cluster_light_marker,
    long light_marker,
    bool single_window)
{
    s_static_array<long, k_structure_context_storage_count> local_storage;
    structure_bsp const * bsp = global_structure_bsp_get(cluster_reference.bsp_index);
    s_frustum_test_input input;

    input.region = collection->get_region();
    input.cluster = visibility_region_get_cluster(input.region, region_cluster_index);
    input.cluster_reference = cluster_reference;
    input.region_cluster_index = region_cluster_index;
    input.collection = collection;
    input.marking_data = marking_data;
    input.user_marking_data = user_marking_data;
    input.cluster_light_marker = cluster_light_marker;
    input.light_marker = light_marker;
    input.context = structure_context_get(cluster_reference.bsp_index, &local_storage);
    input.bounding_sphere.Center = XMFLOAT3(collection->get_input()->sphere_center.x, collection->get_input()->sphere_center.y, collection->get_input()->sphere_center.z);
    input.bounding_sphere.Radius = collection->get_input()->sphere_radius;
    input.inscribed_half_extent = input.bounding_sphere.Radius * k_inscribed_box_half_extent_scale;
    input.inscribed_box.Center = input.bounding_sphere.Center;
    input.inscribed_box.Extents = XMFLOAT3(input.inscribed_half_extent, input.inscribed_half_extent, input.inscribed_half_extent);
    input.element_type_mask = single_window ? FLAG(_collision_hierarchy_element_type_object_spatial) | FLAG(_collision_hierarchy_element_type_light) : FLAG(_collision_hierarchy_element_type_object_spatial);
    collision_hierarchy_cluster_test_frustum_stack(&static_cast<structure_cluster const *>(tag_block_get_element_with_size(&bsp->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)))->bounds, &input);
}

void collision_hierarchy_cluster_test_frustum_stack(real_rectangle3d const * bounds, s_frustum_test_input * input)
{
    s_collision_hierarchy_hash_table_key key = collision_hierarchy_hash_table_key_get(input->cluster_reference, 0, 0);
    long root_node_index = collision_hierarchy_cluster_root_element_get(key);

    if (root_node_index != NONE)
    {
        s_static_array<s_hierarchy_stack_element, k_collision_hiearchy_traversal_visibility_stack_size> stack;
        long stack_size = 0;
        static_stack_element_get(&stack[stack_size++], bounds, 0, 0, root_node_index, false);
        while (stack_size != 0)
        {
            s_hierarchy_stack_element const * stack_entry = &stack[--stack_size];
            long top_super_node_index = stack_entry->super_node_index;
            long internal_node_index = stack_entry->internal_node_index;
            s_collision_hierarchy_node_header const * node = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, stack_entry->node_index);
            s_bsp3d_kd_super_node const * super_node = structure_context_get_super_node(input->context, stack_entry->super_node_index);
            long element_header_index = node->first_element_index;
            real_rectangle3d child_bounds[2];
            child_bounds[0] = child_bounds[1] = stack_entry->bounds;

            while (element_header_index != NONE)
            {
                s_collision_hierarchy_element_header const * visible_element = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, element_header_index);
                if (input->element_type_mask & FLAG(visible_element->payload.reference.type))
                {
                    collision_hierarchy_cluster_visibility_consume_header(false, visible_element, input);
                }
                element_header_index = visible_element->next_element_index;
            }

            bool room_on_stack = VALID_COUNT(stack_size + NUMBEROF(node->child_indices), k_collision_hiearchy_traversal_visibility_stack_size);
            if ((node->child_element_type_mask & input->element_type_mask)
                && (node->child_indices[0] != NONE || node->child_indices[1] != NONE)
                && room_on_stack)
            {
                long below_node_index = node->child_indices[0];
                long above_node_index = node->child_indices[1];
                long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, internal_node_index);
                child_bounds[0].m[dimension_index][1] = child_bounds[1].m[dimension_index][0] = super_node->planes[internal_node_index];
                child_bounds[0].m[dimension_index][0] = real_min(child_bounds[0].m[dimension_index][0], child_bounds[0].m[dimension_index][1]);
                child_bounds[1].m[dimension_index][1] = real_max(child_bounds[1].m[dimension_index][0], child_bounds[1].m[dimension_index][1]);
                if (below_node_index != NONE)
                {
                    stack_size = collision_hierarchy_cluster_test_frustum_stack_test_child(top_super_node_index, internal_node_index, below_node_index, &child_bounds[0], false, stack, stack_size, super_node, input);
                }
                if (above_node_index != NONE)
                {
                    stack_size = collision_hierarchy_cluster_test_frustum_stack_test_child(top_super_node_index, internal_node_index, above_node_index, &child_bounds[1], true, stack, stack_size, super_node, input);
                }
            }
            else if (!room_on_stack)
            {
                generate_event(_event_critical, "collision hiearchy k_colli`sion_hiearchy_traversal_visibility_stack_size exceeded in visibility");
            }
        }
    }
}

void collision_hierarchy_cluster_visibility_consume_header(bool force_visible, s_collision_hierarchy_element_header const * element, s_frustum_test_input * input)
{
    switch (element->payload.reference.type)
    {
    case _collision_hierarchy_element_type_object_spatial:
    {
        s_collision_hierarchy_object_spatial_payload const * object_payload = buffer_cast_const<s_collision_hierarchy_object_spatial_payload>(&element->payload);
        s_collision_hierarchy_object_spatial_reference const * object_reference = buffer_cast_const<s_collision_hierarchy_object_spatial_reference>(&element->payload.reference);
        if (!(object_payload->visibility_flags & FLAG(0)) || (object_payload->visibility_flags & FLAG(5)) || render_invisible_models)
        {
            if (object_mark(object_reference->object_index, input->marking_data))
            {
                bool is_sky = (object_payload->visibility_flags & FLAG(4)) != 0;
                if (!is_sky)
                {
                    force_visible |= (object_payload->visibility_flags & FLAG(6)) != 0;
                    input->collection->root_object_try_and_add_to_collection(object_reference->object_index, input->region_cluster_index, force_visible, input->cluster_reference, object_payload, input->user_marking_data);
                }
                else if (render_sky_enabled)
                {
                    input->collection->sky_object_try_and_add_to_collection(object_reference->object_index, input->user_marking_data);
                }
            }
        }
        break;
    }
    case _collision_hierarchy_element_type_light:
    {
        s_collision_hierarchy_light_reference const * light_reference = buffer_cast_const<s_collision_hierarchy_light_reference>(&element->payload.reference);
        if (light_mark(light_reference->light_index, input->cluster_light_marker))
        {
            input->collection->light_try_and_add_to_collection(light_reference->light_index, input->light_marker, input->region_cluster_index, force_visible);
        }
        break;
    }
    }
}

long collision_hierarchy_cluster_test_frustum_stack_test_child(
    long super_node_index,
    long internal_node_index,
    long node_index,
    real_rectangle3d const * bounds,
    bool above,
    s_static_array<s_hierarchy_stack_element, k_collision_hiearchy_traversal_visibility_stack_size> & stack,
    long stack_count,
    s_bsp3d_kd_super_node const * super_node,
    s_frustum_test_input * input)
{
    long intersection = _frustum_intersection_none;

    switch (input->collection->get_input()->collection_shape)
    {
    case _visibility_collection_shape_projections:
    {
        AxisAlignedBox box;
        AxisAlignedBox_from_real_rectangle3d(&box, bounds);
        for (long projection_index = 0; projection_index < input->region->projection_count && intersection < _frustum_intersection_contained; projection_index++)
        {
            for (long volume_index = 0; volume_index < input->cluster->projection_volume_counts[projection_index] && intersection < _frustum_intersection_contained; volume_index++)
            {
                visibility_volume const * volume = visibility_region_get_cluster_volume(input->region, input->cluster, projection_index, volume_index);
                XMVECTOR const * projection_planes = reinterpret_cast<XMVECTOR const *>(volume);
                long volume_intersection = IntersectAxisAlignedBox6Planes(&box, projection_planes[0], projection_planes[1], projection_planes[2], projection_planes[3], projection_planes[4], projection_planes[5]);
                intersection = MAX(volume_intersection, intersection);
            }
        }
        break;
    }
    case _visibility_collection_shape_sphere:
    {
        AxisAlignedBox box;
        if (IntersectSphereAxisAlignedBox(&input->bounding_sphere, AxisAlignedBox_from_real_rectangle3d(&box, bounds)))
        {
            intersection = _frustum_intersection_partial;
            if (box.Center.x + box.Extents.x < input->bounding_sphere.Center.x + input->inscribed_half_extent
                && box.Center.x - box.Extents.x > input->bounding_sphere.Center.x - input->inscribed_half_extent
                && box.Center.y + box.Extents.y < input->bounding_sphere.Center.y + input->inscribed_half_extent
                && box.Center.y - box.Extents.y > input->bounding_sphere.Center.y - input->inscribed_half_extent
                && box.Center.z + box.Extents.z < input->bounding_sphere.Center.z + input->inscribed_half_extent
                && box.Center.z - box.Extents.z > input->bounding_sphere.Center.z - input->inscribed_half_extent)
            {
                intersection = _frustum_intersection_contained;
            }
        }
        break;
    }
    case _visibility_collection_shape_pvs:
        intersection = _frustum_intersection_contained;
        break;
    }

    switch (static_cast<e_frustum_intersection>(intersection))
    {
    case _frustum_intersection_none:
        break;
    case _frustum_intersection_partial:
    {
        long child_internal_node_index = internal_node_index;
        long child_super_node_index = super_node_index;
        super_node_child_get(super_node, &child_super_node_index, &child_internal_node_index, above);
        static_stack_element_get(&stack[stack_count++], bounds, child_super_node_index, child_internal_node_index, node_index, false);
        break;
    }
    case _frustum_intersection_contained:
        collision_hierarchy_cluster_visibility_consume_fully_contained_node_recursive(node_index, input);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(2083, "unreachable");
        break;
    }
    return stack_count;
}

void collision_hierarchy_cluster_visibility_consume_fully_contained_node_recursive(long node_index, s_frustum_test_input * input)
{
    s_collision_hierarchy_node_header const * node = DATUM_GET(g_collision_hierarchy_node_data, s_collision_hierarchy_node_header const, node_index);
    long element_index = node->first_element_index;

    if (node->element_type_mask & input->element_type_mask)
    {
        while (element_index != NONE)
        {
            s_collision_hierarchy_element_header const * element = DATUM_GET(g_collision_hierarchy_element_data, s_collision_hierarchy_element_header const, element_index);
            if (input->element_type_mask & FLAG(element->payload.reference.type))
            {
                collision_hierarchy_cluster_visibility_consume_header(true, element, input);
            }
            element_index = element->next_element_index;
        }
    }
    if (node->child_element_type_mask & input->element_type_mask)
    {
        for (long child_index = 0; child_index < 2; child_index++)
        {
            long child_node_index = node->child_indices[child_index];
            if (child_node_index != NONE)
            {
                collision_hierarchy_cluster_visibility_consume_fully_contained_node_recursive(child_node_index, input);
            }
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */
