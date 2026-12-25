#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_kd_hierarchy_static_definitions.cpp"

/* ---------- headers */

#include "omaha\physics\collision_kd_hierarchy_static_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\runtime_platform.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\math\integer_math.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\cluster_marker.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structure_seams.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include <math.h>
#include <string.h>

typedef unsigned long dword;

/* ---------- constants */

#define SUPER_NODE_PRECEDING_MASK(internal_super_node_index) static_cast<dword>((1i64 << (internal_super_node_index)) - 1)

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

static float const k_initial_minimum_extent = 0.2f;
static float const k_initial_maximum_extent_ratio = 0.333f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable super_node_mapping_index_array_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition super_node_mapping_index_array_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim super_node_mapping_index_array_struct_definition_vtable_shim(&super_node_mapping_index_array_struct_definition_legacy_vtable, &super_node_mapping_index_array_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable super_node_mappings_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition super_node_mappings_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim super_node_mappings_block_struct_definition_vtable_shim(&super_node_mappings_block_struct_definition_legacy_vtable, &super_node_mappings_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable cluster_table_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition cluster_table_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim cluster_table_block_struct_definition_vtable_shim(&cluster_table_block_struct_definition_legacy_vtable, &cluster_table_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable collision_kd_hierarchy_static_hash_table_headers_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition collision_kd_hierarchy_static_hash_table_headers_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim collision_kd_hierarchy_static_hash_table_headers_block_struct_definition_vtable_shim(&collision_kd_hierarchy_static_hash_table_headers_block_struct_definition_legacy_vtable, &collision_kd_hierarchy_static_hash_table_headers_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable collision_kd_hierarchy_static_nodes_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition collision_kd_hierarchy_static_nodes_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim collision_kd_hierarchy_static_nodes_block_struct_definition_vtable_shim(&collision_kd_hierarchy_static_nodes_block_struct_definition_legacy_vtable, &collision_kd_hierarchy_static_nodes_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable collision_kd_hierarchy_static_hash_table_short_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition collision_kd_hierarchy_static_hash_table_short_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim collision_kd_hierarchy_static_hash_table_short_block_struct_definition_vtable_shim(&collision_kd_hierarchy_static_hash_table_short_block_struct_definition_legacy_vtable, &collision_kd_hierarchy_static_hash_table_short_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable collision_kd_hierarchy_static_hash_table_data_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition collision_kd_hierarchy_static_hash_table_data_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim collision_kd_hierarchy_static_hash_table_data_block_struct_definition_vtable_shim(&collision_kd_hierarchy_static_hash_table_data_block_struct_definition_legacy_vtable, &collision_kd_hierarchy_static_hash_table_data_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable collision_kd_hierarchy_static_in_use_masks_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition collision_kd_hierarchy_static_in_use_masks_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim collision_kd_hierarchy_static_in_use_masks_block_struct_definition_vtable_shim(&collision_kd_hierarchy_static_in_use_masks_block_struct_definition_legacy_vtable, &collision_kd_hierarchy_static_in_use_masks_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable collision_kd_hierarchy_static_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition collision_kd_hierarchy_static_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim collision_kd_hierarchy_static_struct_vtable_shim(&collision_kd_hierarchy_static_struct_legacy_vtable, &collision_kd_hierarchy_static_struct_manual_fixup);

/* ---------- public code */

void collision_kd_hierarchy_static_initialize(void)
{
}

void collision_kd_hierarchy_static_build(void)
{
    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        long structure_tag_index = global_structure_bsp_tag_index_get(global_scenario_get(), structure_bsp_index);
        structure_bsp * structure = static_cast<structure_bsp *>(tag_get(STRUCTURE_BSP_TAG, structure_tag_index));
        s_collision_kd_hierarchy_static * hierarchy = structure->collision_kd_hierarchy.get();
        c_bsp3d_reference bsp = global_collision_bsp_get(structure_bsp_index).get_bsp3d_reference();

        if (hierarchy->nodes.count == 0 || !runtime_platform_building_for_cache_file())
        {
            hierarchy->hash_data.clear_all();
            tag_block_resize(&hierarchy->nodes, 0);
            tag_block_resize(&hierarchy->cluster_table, 0);
            tag_block_resize(&hierarchy->cluster_table, structure->clusters.count);
            for (long cluster_index = 0; cluster_index < structure->clusters.count; cluster_index++)
            {
                s_cluster_table * cluster_table = static_cast<s_cluster_table *>(tag_block_get_element_with_size(&hierarchy->cluster_table, cluster_index, sizeof(s_cluster_table)));
                tag_block_resize(&cluster_table->super_node_mappings, bsp.get_super_node_count());
            }
            tag_block_resize(&hierarchy->in_use_masks, 0);
            tag_block_resize(&hierarchy->in_use_masks, bsp.get_super_node_count());
        }
    }

    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        long structure_tag_index = global_structure_bsp_tag_index_get(global_scenario_get(), structure_bsp_index);
        structure_bsp * structure = static_cast<structure_bsp *>(tag_get(STRUCTURE_BSP_TAG, structure_tag_index));
        assert_tag_debug_untracked_jul_11_2011(208, structure->import_version>=23);

        for (long instance_index = 0; instance_index < structure->instanced_geometry_instances.count; instance_index++)
        {
            structure_instanced_geometry_instance * instance = static_cast<structure_instanced_geometry_instance *>(tag_block_get_element_with_size(&structure->instanced_geometry_instances, instance_index, sizeof(structure_instanced_geometry_instance)));
            c_big_flags_typed_no_init<long, 128> const * seam_mask = &instance->seam_flags;

            for (long cluster_index = 0; cluster_index < structure->clusters.count; cluster_index++)
            {
                structure_cluster * cluster = static_cast<structure_cluster *>(tag_block_get_element_with_size(&structure->clusters, cluster_index, sizeof(structure_cluster)));
                bool instance_found = false;
                s_cluster_reference cluster_reference;
                cluster_reference_set(&cluster_reference, structure_bsp_index, cluster_index);
                s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&structure->meshes, cluster->mesh_index, sizeof(s_mesh)));

                for (long bucket_index = 0; bucket_index < mesh->instance_buckets.count; bucket_index++)
                {
                    s_instance_bucket * bucket = static_cast<s_instance_bucket *>(tag_block_get_element_with_size(&mesh->instance_buckets, bucket_index, sizeof(s_instance_bucket)));
                    for (long bucket_instance_index = 0; bucket_instance_index < bucket->instances.count; bucket_instance_index++)
                    {
                        unsigned short cluster_instance_index = *static_cast<unsigned short *>(tag_block_get_element_with_size(&bucket->instances, bucket_instance_index, sizeof(unsigned short)));
                        if (cluster_instance_index == instance_index)
                        {
                            instance_found = true;
                            goto finish;
                        }
                    }
                }
            finish:
                if (instance_found)
                {
                    collision_kd_hierarchy_attach_instance(cluster_reference, false, instance->bounds, instance_index, structure_bsp_index);
                    for (long cluster_seam_index = 0; cluster_seam_index < cluster->seam_indices.count; cluster_seam_index++)
                    {
                        long seam_index = *static_cast<char *>(tag_block_get_element_with_size(&cluster->seam_indices, cluster_seam_index, sizeof(char)));
                        if (seam_mask->test(seam_index))
                        {
                            s_static_array<s_cluster_reference, 64> connected_cluster_references;
                            long connected_cluster_count = structure_seams_connected_cluster_references_get(cluster_reference, seam_index, &connected_cluster_references);
                            for (long connected_cluster_index = 0; connected_cluster_index < connected_cluster_count; connected_cluster_index++)
                            {
                                if (cluster_reference_valid(connected_cluster_references[connected_cluster_index]))
                                {
                                    collision_kd_hierarchy_attach_instance(connected_cluster_references[connected_cluster_index], true, instance->bounds, instance_index, structure_bsp_index);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        long structure_tag_index = global_structure_bsp_tag_index_get(global_scenario_get(), structure_bsp_index);
        structure_bsp * structure = static_cast<structure_bsp *>(tag_get(STRUCTURE_BSP_TAG, structure_tag_index));
        s_collision_kd_hierarchy_static * hierarchy = structure->collision_kd_hierarchy.get();
        long hash_capacity = hierarchy->nodes.count + (hierarchy->nodes.count >> 2);
        hash_capacity = PIN(hash_capacity, 1, k_int16_max);
        hierarchy->hash_data.resize(hash_capacity);

        for (long cluster_index = 0; cluster_index < structure->clusters.count; cluster_index++)
        {
            s_cluster_table * cluster_table = static_cast<s_cluster_table *>(tag_block_get_element_with_size(&hierarchy->cluster_table, cluster_index, sizeof(s_cluster_table)));
            for (long super_node_index = 0; super_node_index < cluster_table->super_node_mappings.count; super_node_index++)
            {
                s_super_node_mapping * mapping = static_cast<s_super_node_mapping *>(tag_block_get_element_with_size(&cluster_table->super_node_mappings, super_node_index, sizeof(s_super_node_mapping)));
                for (long super_node_internal_index = 0; super_node_internal_index < mapping->indices.get_count(); super_node_internal_index++)
                {
                    if (mapping->indices[super_node_internal_index] != NONE)
                    {
                        SET_FLAG(static_cast<s_collision_kd_hierarchy_static_in_use_mask *>(tag_block_get_element_with_size(&hierarchy->in_use_masks, super_node_index, sizeof(s_collision_kd_hierarchy_static_in_use_mask)))->mask, super_node_internal_index, true);
                        assert_tag_debug_untracked_jul_11_2011(305, t_collision_hierarchy_static_hash_table::find_entry(&hierarchy->hash_data, cluster_index, super_node_index, super_node_internal_index)==NONE);
                        long entry_index = t_collision_hierarchy_static_hash_table::add_entry(&hierarchy->hash_data, cluster_index, super_node_index, super_node_internal_index);
                        *hierarchy->hash_data.get_element(entry_index) = mapping->indices[super_node_internal_index];
                    }
                }
            }
        }

        {
            s_static_array<long, 128> stack;
            long stack_depth = 0;
            collision_kd_hierarchy_build_non_ternimal_traversal_geometry_recursive(structure_tag_index, 0, 0, 0, stack, stack_depth);
        }
    }
}

void collision_kd_hierarchy_build_non_ternimal_traversal_geometry_recursive(
    long structure_bsp_tag_index,
    long super_node_index,
    long internal_super_node_index,
    long super_node_level_index,
    s_static_array<long, 128> & super_node_stack,
    long & super_node_stack_count)
{
    structure_bsp * structure = static_cast<structure_bsp *>(tag_get(STRUCTURE_BSP_TAG, structure_bsp_tag_index));
    c_bsp3d_reference bsp_reference = c_collision_bsp_reference(structure).get_bsp3d_reference();
    s_bsp3d_kd_super_node const * super_node = bsp_reference.get_super_node(super_node_index);
    s_structure_super_node_mapping * mapping = static_cast<s_structure_super_node_mapping *>(tag_block_get_element_with_size(&structure->super_node_mappings, super_node_index, sizeof(s_structure_super_node_mapping)));
    bool recurse_children = true;

    if (TEST_BIT(mapping->has_traversal_geometry_mask, internal_super_node_index))
    {
        long geometry_offset = count_bits<dword>(SUPER_NODE_PRECEDING_MASK(internal_super_node_index) & mapping->has_traversal_geometry_mask);
        s_structure_super_node_traversal_geometry * geometry = static_cast<s_structure_super_node_traversal_geometry *>(tag_block_get_element_with_size(&structure->super_node_traversal_geometry, mapping->first_traversal_geometry_index + geometry_offset, sizeof(s_structure_super_node_traversal_geometry)));

        for (long stack_index = 0; stack_index < super_node_stack_count; stack_index++)
        {
            long stack_super_node_index = super_node_stack[stack_index];
            s_structure_super_node_mapping * stack_mapping = static_cast<s_structure_super_node_mapping *>(tag_block_get_element_with_size(&structure->super_node_mappings, stack_super_node_index, sizeof(s_structure_super_node_mapping)));
            s_structure_super_node_traversal_geometry * stack_geometry = static_cast<s_structure_super_node_traversal_geometry *>(tag_block_get_element_with_size(&structure->super_node_traversal_geometry, stack_mapping->non_terminal_traversal_geometry_index, sizeof(s_structure_super_node_traversal_geometry)));

            for (long portal_index = 0; portal_index < geometry->portal_indices.count; portal_index++)
            {
                long portal = *static_cast<short *>(tag_block_get_element_with_size(&geometry->portal_indices, portal_index, sizeof(short)));
                bool found = false;
                for (long parent_portal_index = 0; parent_portal_index < stack_geometry->portal_indices.count; parent_portal_index++)
                {
                    found |= portal == *static_cast<short *>(tag_block_get_element_with_size(&stack_geometry->portal_indices, parent_portal_index, sizeof(short)));
                }
                if (!found)
                {
                    long new_index = tag_block_add_element(&stack_geometry->portal_indices);
                    *static_cast<short *>(tag_block_get_element_with_size(&stack_geometry->portal_indices, new_index, sizeof(short))) = static_cast<short>(portal);
                }
            }

            for (long seam_index = 0; seam_index < geometry->seam_indices.count; seam_index++)
            {
                long seam = *static_cast<short *>(tag_block_get_element_with_size(&geometry->seam_indices, seam_index, sizeof(short)));
                bool found = false;
                for (long parent_seam_index = 0; parent_seam_index < stack_geometry->seam_indices.count; parent_seam_index++)
                {
                    found |= seam == *static_cast<short *>(tag_block_get_element_with_size(&stack_geometry->seam_indices, parent_seam_index, sizeof(short)));
                }
                if (!found)
                {
                    long new_index = tag_block_add_element(&stack_geometry->seam_indices);
                    *static_cast<short *>(tag_block_get_element_with_size(&stack_geometry->seam_indices, new_index, sizeof(short))) = static_cast<short>(seam);
                }
            }
        }
    }

    if (super_node_level_index >= k_super_node_internal_node_levels)
    {
        long child_index = super_node->child_indices[internal_super_node_index];
        if (!BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index) && child_index != k_super_node_unused_super_node_child_index)
        {
            collision_kd_hierarchy_build_non_ternimal_traversal_geometry_recursive(structure_bsp_tag_index, child_index, 0, 0, super_node_stack, super_node_stack_count);
        }
    }
    else
    {
        if (internal_super_node_index == 0)
        {
            super_node_stack[super_node_stack_count++] = super_node_index;
            if (TEST_BIT(mapping->has_traversal_geometry_mask, internal_super_node_index))
            {
                recurse_children = false;
            }
            else if (mapping->non_terminal_traversal_geometry_index == NONE)
            {
                mapping->non_terminal_traversal_geometry_index = static_cast<short>(tag_block_add_element(&structure->super_node_traversal_geometry));
            }
            else
            {
                s_structure_super_node_traversal_geometry * geometry = static_cast<s_structure_super_node_traversal_geometry *>(tag_block_get_element_with_size(&structure->super_node_traversal_geometry, mapping->non_terminal_traversal_geometry_index, sizeof(s_structure_super_node_traversal_geometry)));
                tag_block_resize(&geometry->seam_indices, 0);
                tag_block_resize(&geometry->portal_indices, 0);
            }
        }

        if (recurse_children)
        {
            collision_kd_hierarchy_build_non_ternimal_traversal_geometry_recursive(structure_bsp_tag_index, super_node_index, bsp3d_kd_super_node_child_index_get(internal_super_node_index, false), super_node_level_index + 1, super_node_stack, super_node_stack_count);
            collision_kd_hierarchy_build_non_ternimal_traversal_geometry_recursive(structure_bsp_tag_index, super_node_index, bsp3d_kd_super_node_child_index_get(internal_super_node_index, true), super_node_level_index + 1, super_node_stack, super_node_stack_count);
        }

        if (internal_super_node_index == 0)
        {
            super_node_stack_count--;
        }
    }
}

void collision_kd_hierarchy_attach_instance(
    s_cluster_reference cluster_reference,
    bool attached_through_seam,
    real_rectangle3d instance_bounds,
    long instance_index,
    long instance_bsp_index)
{
    // s_cluster_reference stores the structure bsp3d index in its first byte and the cluster index in its second
    long cluster_tag_index = global_structure_bsp_tag_index_get(global_scenario_get(), cluster_reference.bsp_index);
    structure_bsp * structure = static_cast<structure_bsp *>(tag_get(STRUCTURE_BSP_TAG, cluster_tag_index));
    c_bsp3d_reference bsp3d = global_collision_bsp_get(cluster_reference.bsp_index).get_bsp3d_reference();
    long instance_structure_tag_index = global_structure_bsp_tag_index_get(global_scenario_get(), instance_bsp_index);
    structure_bsp * instance_structure = static_cast<structure_bsp *>(tag_get(STRUCTURE_BSP_TAG, instance_structure_tag_index));
    structure_instanced_geometry_instance * instance = static_cast<structure_instanced_geometry_instance *>(tag_block_get_element_with_size(&instance_structure->instanced_geometry_instances, instance_index, sizeof(structure_instanced_geometry_instance)));
    structure_instanced_geometry_definition * instance_definition = static_cast<structure_instanced_geometry_definition *>(tag_block_get_element_with_size(&instance_structure->resource_interface.get_resources()->instanced_geometry_definitions, instance->definition_index, sizeof(structure_instanced_geometry_definition)));

    if (bsp3d.get_super_node_count() != 0)
    {
        s_collision_kd_hierarchy_static * hierarchy = structure->collision_kd_hierarchy.get();
        long cluster_count = 0;
        real_rectangle3d cluster_bounds = static_cast<structure_cluster *>(tag_block_get_element_with_size(&structure->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)))->bounds;
        real_rectangle3d intersection;
        s_static_array<s_cluster_reference, k_maximum_attached_cluster_references> clusters;

        if (structure->super_node_traversal_geometry.count != 0 && real_rectangle3d_compute_intersection(&cluster_bounds, &instance_bounds, &intersection))
        {
            clusters[cluster_count++] = cluster_reference;
            for (long cluster_reference_index = 0; cluster_reference_index < cluster_count; cluster_reference_index++)
            {
                s_attach_element_to_cluster_data data;
                data.attach_elements = false;
                data.attached_through_seam = attached_through_seam;
                data.bsp = bsp3d;
                data.instance_index = instance_index;
                data.instance_bsp_index = static_cast<short>(instance_bsp_index);
                data.cluster_reference = clusters[cluster_reference_index];
                data.instance_bounds = intersection;
                data.structure = structure;
                data.hierarchy = hierarchy;
                data.cluster_references = &clusters;
                data.cluster_reference_count = &cluster_count;
                data.instance_center = instance->bounding_sphere_center;
                data.instance_radius = instance->bounding_sphere_radius;
                data.instance = instance;
                data.definition = instance_definition;
                data.attach_count = 0;
                data.minimum_extent = k_initial_minimum_extent;
                data.maximum_extent_ratio = k_initial_maximum_extent_ratio;

                while (true)
                {
                    data.attach_count = 0;
                    collision_kd_hierarchy_attach_instance_recursive(&data, &cluster_bounds, NONE, 0, 0, 0, false, false);
                    if (data.attach_count >= k_maximum_instances_per_bounds)
                    {
                        data.maximum_extent_ratio += 0.1f;
                        data.minimum_extent *= 1.4f;
                    }
                    else
                    {
                        data.attach_elements = true;
                        collision_kd_hierarchy_attach_instance_recursive(&data, &cluster_bounds, NONE, 0, 0, 0, false, false);
                        break;
                    }
                }
            }
        }
    }
}

void collision_kd_hierarchy_attach_instance_recursive(
    s_attach_element_to_cluster_data const * data,
    real_rectangle3d const * bounds,
    long parent_dimension_index,
    long super_node_index,
    long internal_super_node_index,
    long super_node_level_index,
    bool attached,
    bool read_seam_clusters)
{
    s_bsp3d_kd_super_node const * super_node = data->bsp.get_super_node(super_node_index);
    unsigned short recursable_nodes_mask = *static_cast<unsigned short *>(tag_block_get_element_with_size(&data->structure->super_node_recursable_masks, super_node_index, sizeof(unsigned short)));
    bool recursable = TEST_BIT(recursable_nodes_mask, internal_super_node_index) != 0;

    if (!attached && super_node_level_index < k_super_node_internal_node_levels && (!recursable || !viable_instance_bounds(data, bounds, &data->instance_bounds)))
    {
        collision_hierarchy_attach_element_to_kd_node(bounds, data, super_node_index, internal_super_node_index, super_node_level_index);
        attached = true;
    }
    if (data->attached_through_seam)
    {
        read_seam_clusters |= collision_hierarchy_read_attached_seam_cluster_info(data, super_node_index, internal_super_node_index, super_node_level_index);
    }

    if (!attached || !read_seam_clusters)
    {
        if (super_node_level_index < k_super_node_internal_node_levels)
        {
            long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, internal_super_node_index);
            float lower_distance = data->instance_bounds.m[dimension_index][0] - super_node->planes[internal_super_node_index];
            float upper_distance = data->instance_bounds.m[dimension_index][1] - super_node->planes[internal_super_node_index];
            bool const minimum_is_above = lower_distance >= 0.0f;
            bool const maximum_is_above = upper_distance >= 0.0f;

            if (minimum_is_above == maximum_is_above)
            {
                real_rectangle3d child_bounds = *bounds;
                child_bounds.m[dimension_index][!minimum_is_above] = super_node->planes[internal_super_node_index];
                collision_kd_hierarchy_attach_instance_recursive(data, &child_bounds, dimension_index, super_node_index, bsp3d_kd_super_node_child_index_get(internal_super_node_index, minimum_is_above), super_node_level_index + 1, attached, read_seam_clusters);
                return;
            }
            else
            {
                real_rectangle3d below_bounds = *bounds;
                real_rectangle3d above_bounds = *bounds;
                below_bounds.m[dimension_index][1] = super_node->planes[internal_super_node_index];
                above_bounds.m[dimension_index][0] = super_node->planes[internal_super_node_index];
                if (below_bounds.m[dimension_index][1] >= below_bounds.m[dimension_index][0])
                {
                    collision_kd_hierarchy_attach_instance_recursive(data, &below_bounds, dimension_index, super_node_index, bsp3d_kd_super_node_child_index_get(internal_super_node_index, false), super_node_level_index + 1, attached, read_seam_clusters);
                }
                if (above_bounds.m[dimension_index][1] >= above_bounds.m[dimension_index][0])
                {
                    collision_kd_hierarchy_attach_instance_recursive(data, &above_bounds, dimension_index, super_node_index, bsp3d_kd_super_node_child_index_get(internal_super_node_index, true), super_node_level_index + 1, attached, read_seam_clusters);
                }
                return;
            }
        }

        {
            assert_tag_debug_untracked_jul_11_2011(644, super_node_level_index>=k_super_node_internal_node_levels);
            long child_index = super_node->child_indices[internal_super_node_index];
            if (!BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index))
            {
                if (child_index != k_super_node_unused_super_node_child_index && (!attached || !read_seam_clusters))
                {
                    collision_kd_hierarchy_attach_instance_recursive(data, bounds, parent_dimension_index, child_index, 0, 0, attached, read_seam_clusters);
                }
            }
            else
            {
                if (!attached)
                {
                    collision_hierarchy_attach_element_to_kd_node(bounds, data, super_node_index, internal_super_node_index, super_node_level_index);
                    attached = true;
                }
                if (data->attached_through_seam)
                {
                    read_seam_clusters |= collision_hierarchy_read_attached_seam_cluster_info(data, super_node_index, internal_super_node_index, super_node_level_index);
                }
            }
        }
    }
}

bool viable_instance_bounds(
    s_attach_element_to_cluster_data const * data,
    real_rectangle3d const * node_bounds,
    real_rectangle3d const * instance_bounds)
{
    bool viable = false;
    real_rectangle3d intersection;
    if (real_rectangle3d_compute_intersection(node_bounds, instance_bounds, &intersection))
    {
        dword small_dimensions = 0;
        dword covered_dimensions = 0;
        viable = true;
        for (long dimension_index = 0; dimension_index < 3; dimension_index++)
        {
            float instance_width = instance_bounds->m[dimension_index][1] - instance_bounds->m[dimension_index][0];
            float intersection_width = intersection.m[dimension_index][1] - intersection.m[dimension_index][0];
            float node_width = node_bounds->m[dimension_index][1] - node_bounds->m[dimension_index][0];
            instance_width = MIN(instance_width, 0.05f);
            intersection_width = MIN(intersection_width, 0.05f);
            instance_width = MAX(data->minimum_extent, instance_width);
            if (instance_width * data->maximum_extent_ratio > node_width || node_width <= data->minimum_extent)
            {
                SET_FLAG(small_dimensions, dimension_index, true);
            }
            if (intersection_width + data->minimum_extent > node_width)
            {
                SET_FLAG(covered_dimensions, dimension_index, true);
            }
        }
        if (small_dimensions == 7 || covered_dimensions == 7)
        {
            viable = false;
        }
    }
    return viable;
}

bool collision_hierarchy_read_attached_seam_cluster_info(
    s_attach_element_to_cluster_data const * data,
    long super_node_index,
    long internal_super_node_index,
    long super_node_level_index)
{
    s_structure_super_node_mapping * mapping = static_cast<s_structure_super_node_mapping *>(tag_block_get_element_with_size(&data->structure->super_node_mappings, super_node_index, sizeof(s_structure_super_node_mapping)));
    bool result = false;

    if (TEST_BIT(mapping->has_traversal_geometry_mask, internal_super_node_index))
    {
        long geometry_offset = count_bits<dword>(SUPER_NODE_PRECEDING_MASK(internal_super_node_index) & mapping->has_traversal_geometry_mask);
        s_structure_super_node_traversal_geometry * geometry = static_cast<s_structure_super_node_traversal_geometry *>(tag_block_get_element_with_size(&data->structure->super_node_traversal_geometry, mapping->first_traversal_geometry_index + geometry_offset, sizeof(s_structure_super_node_traversal_geometry)));
        result = true;
        for (long geometry_portal_index = 0; geometry_portal_index < geometry->portal_indices.count; geometry_portal_index++)
        {
            long portal_index = *static_cast<short *>(tag_block_get_element_with_size(&geometry->portal_indices, geometry_portal_index, sizeof(short)));
            cluster_portal const * portal = static_cast<cluster_portal const *>(tag_block_get_element_with_size(&data->structure->cluster_portals, portal_index, sizeof(cluster_portal)));
            bool front_side = data->cluster_reference.cluster_index == portal->cluster_indices[1];
            if (data->cluster_reference.cluster_index == portal->cluster_indices[front_side] && sphere_intersects_cluster_portal(data->cluster_reference.bsp_index, portal_index, &data->instance_center, data->instance_radius))
            {
                bool found = false;
                s_cluster_reference connected_cluster_reference;
                cluster_reference_set(&connected_cluster_reference, data->cluster_reference.bsp_index, portal->cluster_indices[!front_side]);
                for (long cluster_reference_index = 0; cluster_reference_index < *data->cluster_reference_count; cluster_reference_index++)
                {
                    found |= cluster_references_equal((*data->cluster_references)[cluster_reference_index], connected_cluster_reference);
                }
                if (!found)
                {
                    if (*data->cluster_reference_count < data->cluster_references->get_count())
                    {
                        (*data->cluster_references)[(*data->cluster_reference_count)++] = connected_cluster_reference;
                    }
                    else
                    {
                        generate_event(_event_error, "collision kd hierarchy traversal cluster overflow");
                    }
                }
            }
        }
    }
    return result;
}

void collision_hierarchy_attach_element_to_kd_node(
    real_rectangle3d const * bounds,
    s_attach_element_to_cluster_data const * data,
    long super_node_index,
    long internal_super_node_index,
    long super_node_level_index)
{
    if (data->attach_elements)
    {
        s_cluster_table * cluster_table = static_cast<s_cluster_table *>(tag_block_get_element_with_size(&data->hierarchy->cluster_table, data->cluster_reference.cluster_index, sizeof(s_cluster_table)));
        s_super_node_mapping * node_mapping = static_cast<s_super_node_mapping *>(tag_block_get_element_with_size(&cluster_table->super_node_mappings, super_node_index, sizeof(s_super_node_mapping)));
        bool duplicate = false;
        collision_hierarchy_create_headers_recursive(data, super_node_index, internal_super_node_index, &node_mapping->indices[internal_super_node_index], NONE, false);
        long node_index = node_mapping->indices[internal_super_node_index];
        s_collision_kd_hierarchy_static_node * node = static_cast<s_collision_kd_hierarchy_static_node *>(tag_block_get_element_with_size(&data->hierarchy->nodes, node_index, sizeof(s_collision_kd_hierarchy_static_node)));
        s_tag_block * headers = TEST_BIT(data->instance->flags, _structure_instanced_geometry_instance_render_only_bit) ? &node->render_only_headers : &node->collidable_headers;

        for (long header_index = 0; header_index < headers->count; header_index++)
        {
            s_collision_kd_hierarchy_static_header * existing_header = static_cast<s_collision_kd_hierarchy_static_header *>(tag_block_get_element_with_size(headers, header_index, sizeof(s_collision_kd_hierarchy_static_header)));
            if (existing_header->instance_index == data->instance_index && existing_header->bsp_index == data->instance_bsp_index)
            {
                duplicate = true;
                break;
            }
        }

        if (!duplicate)
        {
            long new_header_index = tag_block_add_element(headers);
            s_collision_kd_hierarchy_static_header * header = static_cast<s_collision_kd_hierarchy_static_header *>(tag_block_get_element_with_size(headers, new_header_index, sizeof(s_collision_kd_hierarchy_static_header)));
            header->instance_index = static_cast<short>(data->instance_index);
            header->instance_index_dword_mask = FLAG(data->instance_index & 31);
            header->bsp_mask = static_cast<unsigned short>(FLAG(data->instance_bsp_index));
            header->bsp_index = data->instance_bsp_index;
            header->cull_flags = collision_instance_cull_flags_from_instance(data->instance, data->definition);
            assert_tag_debug_untracked_jul_11_2011(781, lowest_bit_set(header->bsp_mask)==data->instance_bsp_index);
        }
    }
    data->attach_count++;
}

void collision_hierarchy_create_headers_recursive(
    s_attach_element_to_cluster_data const * data,
    long super_node_index,
    long internal_super_node_index,
    short * node_index,
    long child_node_index,
    bool child_above)
{
    s_cluster_table * cluster_table = static_cast<s_cluster_table *>(tag_block_get_element_with_size(&data->hierarchy->cluster_table, data->cluster_reference.cluster_index, sizeof(s_cluster_table)));
    s_super_node_mapping * mapping = static_cast<s_super_node_mapping *>(tag_block_get_element_with_size(&cluster_table->super_node_mappings, super_node_index, sizeof(s_super_node_mapping)));
    *node_index = mapping->indices[internal_super_node_index];

    if (*node_index == NONE)
    {
        *node_index = static_cast<short>(tag_block_add_element(&data->hierarchy->nodes));
        mapping->indices[internal_super_node_index] = *node_index;
        s_collision_kd_hierarchy_static_node * node = static_cast<s_collision_kd_hierarchy_static_node *>(tag_block_get_element_with_size(&data->hierarchy->nodes, *node_index, sizeof(s_collision_kd_hierarchy_static_node)));
        node->cluster_index = data->cluster_reference.cluster_index;
        node->parent_index = NONE;
        node->child_indices[0] = NONE;
        node->child_indices[1] = NONE;
        node->child_indices[child_above] = static_cast<short>(child_node_index);

        if (internal_super_node_index != 0)
        {
            short parent_index;
            bool const above_parent = (internal_super_node_index & 1) == 0;
            long parent_internal_super_node_index = bsp3d_kd_super_node_parent_index_get(internal_super_node_index);
            assert_tag_debug_untracked_jul_11_2011(824, bsp3d_kd_super_node_child_index_get(parent_internal_super_node_index, above_parent)==internal_super_node_index);
            collision_hierarchy_create_headers_recursive(data, super_node_index, parent_internal_super_node_index, &parent_index, *node_index, above_parent);
            static_cast<s_collision_kd_hierarchy_static_node *>(tag_block_get_element_with_size(&data->hierarchy->nodes, *node_index, sizeof(s_collision_kd_hierarchy_static_node)))->parent_index = parent_index;
        }
        else if (super_node_index != 0)
        {
            short parent_index;
            s_structure_super_node_mapping * super_node_mapping = static_cast<s_structure_super_node_mapping *>(tag_block_get_element_with_size(&data->structure->super_node_mappings, super_node_index, sizeof(s_structure_super_node_mapping)));
            collision_hierarchy_create_headers_recursive(data, super_node_mapping->parent_super_node_index, super_node_mapping->parent_internal_node_index, &parent_index, *node_index, super_node_mapping->flags.test(s_structure_super_node_mapping::_above_bit));
            static_cast<s_collision_kd_hierarchy_static_node *>(tag_block_get_element_with_size(&data->hierarchy->nodes, *node_index, sizeof(s_collision_kd_hierarchy_static_node)))->parent_index = parent_index;
        }
    }
    else if (child_node_index != NONE)
    {
        s_collision_kd_hierarchy_static_node * node = static_cast<s_collision_kd_hierarchy_static_node *>(tag_block_get_element_with_size(&data->hierarchy->nodes, *node_index, sizeof(s_collision_kd_hierarchy_static_node)));
        assert_tag_debug_untracked_jul_11_2011(859, node->child_indices[child_above]==NONE);
        node->child_indices[child_above] = static_cast<short>(child_node_index);
    }
}

void structure_bsp_build_collision_hierarchy_aabbs_recursive(
    structure_bsp * structure,
    c_bsp3d_reference bsp,
    s_static_array<s_super_node_aabbs, k_bsp3d_maximum_super_node_count> & super_node_aabbs,
    real_rectangle3d const & bounds,
    long super_node_index,
    long internal_super_node_index,
    long super_node_level_index)
{
    s_bsp3d_kd_super_node const * super_node = bsp.get_super_node(super_node_index);

    if (super_node_level_index < k_super_node_internal_node_levels)
    {
        long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, internal_super_node_index);
        float plane_distance = super_node->planes[internal_super_node_index];
        real_rectangle3d child_bounds[2];
        child_bounds[0] = child_bounds[1] = bounds;
        child_bounds[1].m[dimension_index][0] = plane_distance;
        child_bounds[0].m[dimension_index][1] = plane_distance;
        structure_bsp_build_collision_hierarchy_aabbs_recursive(structure, bsp, super_node_aabbs, child_bounds[0], super_node_index, bsp3d_kd_super_node_child_index_get(internal_super_node_index, false), super_node_level_index + 1);
        structure_bsp_build_collision_hierarchy_aabbs_recursive(structure, bsp, super_node_aabbs, child_bounds[1], super_node_index, bsp3d_kd_super_node_child_index_get(internal_super_node_index, true), super_node_level_index + 1);
    }
    else
    {
        long child_index = super_node->child_indices[internal_super_node_index];
        if (!BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index))
        {
            if (child_index != k_super_node_unused_super_node_child_index)
            {
                structure_bsp_build_collision_hierarchy_aabbs_recursive(structure, bsp, super_node_aabbs, bounds, child_index, 0, 0);
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(913, BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF(child_index) || BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_BSP_NODE(child_index));
            super_node_aabbs.element(super_node_index).aabbs.element(internal_super_node_index) = bounds;
            SET_FLAG(super_node_aabbs.element(super_node_index).aabb_mask, internal_super_node_index, true);
        }
    }
}

void structure_bsp_build_collision_hierarchy_aabbs(long structure_bsp_tag_index, s_structure_bsp_resources const * resources)
{
    structure_bsp * structure = static_cast<structure_bsp *>(tag_get(STRUCTURE_BSP_TAG, structure_bsp_tag_index));
    assert_tag_debug_untracked_jul_11_2011(927, structure->import_version>=23);
    {
        c_collision_bsp_reference collision_bsp_reference(resources);
        c_bsp3d_reference bsp3d_reference = collision_bsp_reference.get_bsp3d_reference();

        if (bsp3d_reference.get_super_node_count() != 0)
        {
            long first_aabb_index = 0;
            s_static_array<s_super_node_aabbs, k_bsp3d_maximum_super_node_count> * super_node_aabbs = static_cast<s_static_array<s_super_node_aabbs, k_bsp3d_maximum_super_node_count> *>(debug_malloc(sizeof(s_static_array<s_super_node_aabbs, k_bsp3d_maximum_super_node_count>), _debug_memory_none, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 939, NONE, NULL, NULL, NULL));
            real_rectangle3d bounds;
            set_real_rectangle3d(&bounds, -100000.0f, 100000.0f, -100000.0f, 100000.0f, -100000.0f, 100000.0f);
            memset(super_node_aabbs, 0, sizeof(*super_node_aabbs));
            structure_bsp_build_collision_hierarchy_aabbs_recursive(structure, bsp3d_reference, *super_node_aabbs, bounds, 0, 0, 0);

            for (long super_node_index = 0; super_node_index < bsp3d_reference.get_super_node_count(); super_node_index++)
            {
                s_structure_super_node_mapping * mapping = static_cast<s_structure_super_node_mapping *>(tag_block_get_element_with_size(&structure->super_node_mappings, super_node_index, sizeof(s_structure_super_node_mapping)));
                s_super_node_aabbs * aabbs = &super_node_aabbs->element(super_node_index);
                mapping->aabb_mask = aabbs->aabb_mask;
                mapping->first_aabb_index = static_cast<short>(first_aabb_index);
                first_aabb_index += count_bits(aabbs->aabb_mask);
            }

            tag_block_resize(&structure->super_node_aabbs, first_aabb_index);
            for (long super_node_index = 0; super_node_index < bsp3d_reference.get_super_node_count(); super_node_index++)
            {
                s_structure_super_node_mapping * mapping = static_cast<s_structure_super_node_mapping *>(tag_block_get_element_with_size(&structure->super_node_mappings, super_node_index, sizeof(s_structure_super_node_mapping)));
                s_super_node_aabbs const * unpacked_bounds = &super_node_aabbs->element(super_node_index);
                real_rectangle3d * packed_elements = static_cast<real_rectangle3d *>(tag_block_get_element_with_size(&structure->super_node_aabbs, mapping->first_aabb_index, sizeof(real_rectangle3d)));
                dword aabb_mask = mapping->aabb_mask;
                long packed_index = 0;
                while (aabb_mask != 0)
                {
                    long aabb_index = lowest_bit_set(aabb_mask);
                    packed_elements[packed_index] = unpacked_bounds->aabbs[aabb_index];
                    SET_FLAG(aabb_mask, aabb_index, false);
                    packed_index++;
                }
                assert_tag_debug_untracked_jul_11_2011(975, static_cast<dword>(packed_index)==count_bits(mapping->aabb_mask));
            }
            debug_free(super_node_aabbs, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 978);
        }
    }
}

/* ---------- private code */
