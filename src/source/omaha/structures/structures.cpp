/* ---------- headers */

#include <string.h>

#include "omaha\structures\structures.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\physics\havok_mopp_code_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_pvs.h"
#include "omaha\structures\cluster_reference_packed.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structure_seams.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\visibility\visibility_cluster_portal_iterator.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\structures.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void component_vectors_from_normal3d(vector3d const * vector, vector3d const * normal, vector3d * parallel, vector3d * perpendicular);

/* ---------- globals */

bool g_structure_contexts_dirty;
s_scenario_portal_context g_scenario_portal_context;
s_static_array<structure_context, 16> g_structure_contexts;

/* ---------- public code */

void structures_initialize(void)
{
}

void structures_dispose(void)
{
}

void structures_initialize_for_new_map(void)
{
}

void structures_dispose_from_old_map(void)
{
}

void structures_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask)
{
    structures_context_cache_initialize();
    scenario * scenario_definition = global_scenario_get();
    for (long structure_bsp_index = 0; structure_bsp_index < scenario_definition->structure_bsp_references.count; structure_bsp_index++)
    {
        long tag_index = global_structure_bsp_tag_index_get(scenario_definition, structure_bsp_index);
        if (tag_index != NONE)
        {
            structure_bsp * bsp = static_cast<structure_bsp *>(tag_get('sbsp', tag_index));
            for (long instance_index = 0; instance_index < bsp->instanced_geometry_instances.count; instance_index++)
            {
                structure_instanced_geometry_instance * instance = static_cast<structure_instanced_geometry_instance *>(
                    tag_block_get_element_with_size(&bsp->instanced_geometry_instances, instance_index, sizeof(structure_instanced_geometry_instance)));
                if (instance->bsp_physics.count == 1)
                {
                    s_instanced_geometry_physics_definition * physics_definition = static_cast<s_instanced_geometry_physics_definition *>(
                        tag_block_get_element_with_size(&instance->bsp_physics, 0, sizeof(s_instanced_geometry_physics_definition)));
                    instanced_geometry_physics_initialize_for_new_bsp(physics_definition, structure_bsp_index, instance_index);
                }
            }
        }
    }
}

void structures_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask)
{
    memset(&g_structure_contexts, 0, sizeof(g_structure_contexts));
}

void structures_prepare_for_new_zone_set(unsigned long old_zone_set_mask, unsigned long new_zone_set_mask)
{
}

void structures_attach_resources_to_bsp_zone(long structure_bsp_index, long zone_index, c_game_system_resource_registrar * registrar)
{
}

void structures_prepare_for_non_bsp_zone_set_switch(s_game_non_bsp_zone_set const * old_set, s_game_non_bsp_zone_set const * new_set, c_scenario_resource_registry * registry)
{
    structures_context_cache_initialize();
}

void structures_initialize_for_new_non_bsp_zone_set(s_game_non_bsp_zone_set const * zone_set)
{
    structures_context_cache_initialize();
}

void structures_dispose_from_old_non_bsp_zone_set(s_game_non_bsp_zone_set const * zone_set)
{
}

void structures_context_cache_load_from_game_state(long game_state_version)
{
    structures_context_cache_initialize();
}

void structures_context_cache_initialize(void)
{
    memset(&g_scenario_portal_context, 0, sizeof(g_scenario_portal_context));
    memset(&g_structure_contexts, 0, sizeof(g_structure_contexts));
    g_structure_contexts_dirty = false;
    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        structure_context_build(structure_bsp_index, &g_structure_contexts.element(structure_bsp_index));
    }
    scenario_portal_context_build(&g_scenario_portal_context, &g_structure_contexts);
}

void structures_context_cache_dirty(void)
{
    memset(&g_structure_contexts, 0, sizeof(g_structure_contexts));
    g_structure_contexts_dirty = true;
}

void structure_context_build(long structure_bsp_index, structure_context * context)
{
    c_bsp3d_reference bsp3d_reference;
    scenario * current_scenario = global_scenario_get();
    s_scenario_zone_set * zone_set = static_cast<s_scenario_zone_set *>(
        tag_block_get_element_with_size(&current_scenario->zone_sets, scenario_zone_set_index_get(), sizeof(s_scenario_zone_set)));

#line 182
    assert_tag_debug_untracked_jul_11_2011(182, context);

    memset(context, 0, sizeof(*context));
    context->structure_bsp_index = structure_bsp_index;
    context->pvs_index = scenario_pvs_bsp_pvs_index_get(zone_set->bsp_zone_flags, structure_bsp_index);
    context->bsp = global_structure_bsp_get(structure_bsp_index);
    context->structure_resources = structure_bsp_get_resources(context->bsp);
    context->collision_bsp_reference = c_collision_bsp_reference(context->bsp);
    bsp3d_reference = context->collision_bsp_reference.get_bsp3d_reference();
    context->planes = bsp3d_reference.get_plane_count() != 0 ? bsp3d_reference.get_plane(0) : NULL;
    context->plane_count = bsp3d_reference.get_plane_count();
    context->pf_data = pathfinding_data_get_from_resources(static_cast<short>(structure_bsp_index));
    context->super_node_count = bsp3d_reference.get_super_node_count();
    context->super_nodes = context->super_node_count != 0 ? bsp3d_reference.get_super_node(0) : NULL;
    context->bsp_version_or_flags = context->bsp->import_version;
    context->instance_count = context->bsp->instanced_geometry_instances.count;
    context->instances = context->instance_count != 0 ?
        static_cast<structure_instanced_geometry_instance const *>(
            tag_block_get_element_with_size(&context->bsp->instanced_geometry_instances, 0, sizeof(structure_instanced_geometry_instance))) :
        NULL;
    context->kd_hierarchy = context->bsp->collision_kd_hierarchy.get_const();
    context->bounds_x = *reinterpret_cast<real_point3d const *>(&context->structure_bsp->super_node_mappings);
    context->bounds_y = *reinterpret_cast<real_point3d const *>(&context->structure_bsp->super_node_recursable_masks);
    context->bounds_z = *reinterpret_cast<real_point3d const *>(&context->structure_bsp->super_node_traversal_geometry);

    memset(&context->portal_list_index, -1, sizeof(context->portal_list_index));
    for (long cluster_index = 0; cluster_index < context->bsp->clusters.count; cluster_index++)
    {
        context->root_cluster_references[cluster_index] = *reinterpret_cast<short const *>(&structure_seams_root_cluster_reference_get(
            global_scenario_index_get(),
            global_structure_bsp_active_mask_get(),
            context->pvs_index,
            structure_bsp_index,
            cluster_index));
#line 213
        assert_tag_debug_untracked_jul_11_2011(213, context->portal_list_index[cluster_index]==NONE);
    }
}

void scenario_portal_context_build(s_scenario_portal_context * scenario_portal_context, s_static_array<structure_context, 16> * structure_contexts)
{
    memset(scenario_portal_context, 0, sizeof(*scenario_portal_context));
    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        structure_context * context = &structure_contexts->element(structure_bsp_index);
        for (long cluster_index = 0; cluster_index < context->bsp->clusters.count; cluster_index++)
        {
            long cluster_reference_packed = cluster_reference_packed_get(structure_bsp_index, cluster_index);
            bool is_root = structure_seams_is_root_cluster_reference(
                global_scenario_index_get(),
                global_structure_bsp_active_mask_get(),
                cluster_reference_get(cluster_reference_packed));
#line 234
            assert_tag_debug_untracked_jul_11_2011(234, context->portal_list_index[cluster_index]==NONE);
            if (is_root)
            {
                c_cluster_portal_iterator portal_iterator(cluster_reference_packed);
                long cluster_portal_iterator_index = portal_iterator.init();
                s_scenario_portal_context::s_portal_list * portal_list = &scenario_portal_context->portal_lists[scenario_portal_context->portal_list_count];
                context->portal_list_index[cluster_index] = static_cast<short>(scenario_portal_context->portal_list_count);
                portal_list->first_portal_index = portal_list->last_portal_index = static_cast<short const &>(scenario_portal_context->portal_count);
#line 245
                assert_tag_debug_untracked_jul_11_2011(245, cluster_portal_iterator_index!=c_cluster_portal_iterator::k_none);
                while ((cluster_portal_iterator_index = portal_iterator.next(cluster_portal_iterator_index)) != c_cluster_portal_iterator::k_none)
                {
                    scenario_portal_context->portals[scenario_portal_context->portal_count].cluster_reference_packed = static_cast<short>(portal_iterator.get_cluster_reference(cluster_portal_iterator_index));
                    scenario_portal_context->portals[scenario_portal_context->portal_count].portal_index = static_cast<short>(portal_iterator.get_portal_index(cluster_portal_iterator_index));
                    scenario_portal_context->portal_count++;
                }
                portal_list->last_portal_index = static_cast<short>(scenario_portal_context->portal_count);
                scenario_portal_context->portal_list_count++;
            }
            if (scenario_portal_context->portal_list_count > 2048 || scenario_portal_context->portal_count > 8192)
            {
                *reinterpret_cast<long *>(0) = 0x666;
            }
        }
    }
}

s_scenario_portal_context const * scenario_portal_context_get(void)
{
#line 273
    assert_tag_debug_untracked_jul_11_2011(273, !g_structure_contexts_dirty);
    return &g_scenario_portal_context;
}

void structures_context_cache_validate(void)
{
    s_scenario_portal_context scenario_portal_context;
    s_static_array<structure_context, 16> structure_contexts;
    c_tag_resources_game_lock resources_lock;

#line 289
    assert_tag_debug_untracked_jul_11_2011(289, !g_structure_contexts_dirty);

    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        structure_context_build(structure_bsp_index, &structure_contexts[structure_bsp_index]);
    }
    scenario_portal_context_build(&scenario_portal_context, &structure_contexts);

    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        structure_context & context = structure_contexts[structure_bsp_index];
#line 302
        assert_tag_debug_untracked_jul_11_2011(302, context.structure_bsp==g_structure_contexts.element(structure_bsp_index).structure_bsp);
#line 303
        assert_tag_debug_untracked_jul_11_2011(303, context.super_nodes==g_structure_contexts.element(structure_bsp_index).super_nodes);
#line 304
        vassert_tag_debug_untracked_jul_11_2011(304, memcmp(&context, &g_structure_contexts.element(structure_bsp_index), sizeof(context))==0, c_string_builder("context %d,0x%x does not match 0x%x", structure_bsp_index, &g_structure_contexts.element(structure_bsp_index), &context));

        for (long instance_index = 0; instance_index < context.instance_count; instance_index++)
        {
            structure_instanced_geometry_instance const * instance = structure_context_cache_get_instance(structure_bsp_index, instance_index);
            structure_instanced_geometry_definition const * instance_definition = static_cast<structure_instanced_geometry_definition const *>(
                tag_block_get_element_with_size(&context.structure_resources->instanced_geometry_definitions, instance->definition_index, sizeof(structure_instanced_geometry_definition)));
            if (instance->bsp_physics.count != 0 && instance_definition->mopp_codes.count != 0)
            {
                s_havok_mopp_code_definition const * mopp_definition;
                hkpMoppCode const * shape_mopp_code;
                hkpMoppCode const * instance_mopp_code;
                hkpMoppBvTreeShape const * mopp_bv_tree_shape;
                mopp_bv_tree_shape = static_cast<hkpMoppBvTreeShape const *>(
                    tag_block_get_element_with_size(&instance->bsp_physics, 0, sizeof(s_instanced_geometry_physics_definition)));
                instance_mopp_code = havok_mopp_code_definitions_get_mopp_code(&instance_definition->mopp_codes, 0);
                shape_mopp_code = mopp_bv_tree_shape->getMoppCode();
                mopp_definition = static_cast<s_havok_mopp_code_definition const *>(
                    tag_block_get_element_with_size(&instance_definition->mopp_codes, 0, sizeof(s_havok_mopp_code_definition)));
#line 319
                assert_tag_debug_untracked_jul_11_2011(319, instance_mopp_code==shape_mopp_code);
#line 321
                assert_tag_debug_untracked_jul_11_2011(321, mopp_definition->mopp_code.address==&instance_mopp_code->m_data[0]);
            }
        }
    }

#line 326
    assert_tag_debug_untracked_jul_11_2011(326, memcmp(&scenario_portal_context, &g_scenario_portal_context, sizeof(scenario_portal_context))==0);
}

structure_context const * structure_context_get(long structure_bsp_index, s_static_array<long, 280> * scratch_array)
{
    structure_context * context = &g_structure_contexts.element(structure_bsp_index);
    c_bsp3d_reference bsp3d_reference;
#line 366
    assert_tag_debug_untracked_jul_11_2011(366, context->structure_bsp==global_structure_bsp_get(structure_bsp_index));
#line 367
    assert_tag_debug_untracked_jul_11_2011(367, context->structure_resources==structure_bsp_get_resources(context->structure_bsp));
    bsp3d_reference = c_collision_bsp_reference(context->structure_bsp).get_bsp3d_reference();
    s_bsp3d_kd_super_node const * super_nodes = bsp3d_reference.get_super_node_count() != 0 ? bsp3d_reference.get_super_node(0) : NULL;
#line 372
    assert_tag_debug_untracked_jul_11_2011(372, context->super_nodes==super_nodes);
#line 373
    assert_tag_debug_untracked_jul_11_2011(373, context->pf_data==pathfinding_data_get_from_resources(structure_bsp_index));
    return context;
}

float structure_distance_to_portal(structure_bsp const * structure, cluster_portal const * portal, real_point3d const * point)
{
    plane3d const * portal_plane = c_collision_bsp_reference(structure).get_bsp3d_reference().get_plane(portal->plane_index);
    vector3d distance_vector;
    vector3d parallel_distance_vector;
    vector3d perpendicular_distance_vector;
    float distance_from_plane;
    float distance_from_portal_normal_sq;
    float distance;

    vector_from_points3d(&portal->centroid, point, &distance_vector);
    component_vectors_from_normal3d(&distance_vector, &portal_plane->n, &parallel_distance_vector, &perpendicular_distance_vector);
    distance_from_plane = dot_product3d(&parallel_distance_vector, &portal_plane->n);
    distance_from_portal_normal_sq = magnitude_squared3d(&perpendicular_distance_vector);

    if (distance_from_portal_normal_sq <= (portal->bounding_radius) * (portal->bounding_radius))
    {
        distance = fabs(distance_from_plane);
    }
    else
    {
        distance = square_root((distance_from_plane * distance_from_plane) + ((square_root(distance_from_portal_normal_sq) - portal->bounding_radius) * (square_root(distance_from_portal_normal_sq) - portal->bounding_radius)));
    }
    return distance;
}

float structure_distance_to_closest_portal(real_point3d const * position, s_cluster_reference cluster_reference)
{
    float closest_cluster_distance = k_real_max;
    structure_bsp const * structure = global_structure_bsp_get(cluster_reference.bsp_index);
    structure_cluster * cluster = static_cast<structure_cluster *>(
        tag_block_get_element_with_size(&structure->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)));

    for (long cluster_portal_index = 0; cluster_portal_index < cluster->portal_indices.count; cluster_portal_index++)
    {
        long portal_index = *static_cast<short *>(
            tag_block_get_element_with_size(&cluster->portal_indices, cluster_portal_index, sizeof(short)));
        cluster_portal * portal = static_cast<cluster_portal *>(
            tag_block_get_element_with_size(&structure->cluster_portals, portal_index, sizeof(cluster_portal)));
        float calculated_cluster_distance = structure_distance_to_portal(structure, portal, position);
        closest_cluster_distance = closest_cluster_distance < calculated_cluster_distance ? closest_cluster_distance : calculated_cluster_distance;
    }

    return closest_cluster_distance;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
