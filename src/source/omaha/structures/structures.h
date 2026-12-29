#ifndef __STRUCTURES_H__
#define __STRUCTURES_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\structures\cluster_reference_packed.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_structure_context_storage_count = 280,
    k_maximum_structure_bsps_per_scenario = 16,
    k_maximum_portal_lists = 2048,
    k_maximum_portals = 8192,
};

/* ---------- definitions */

struct s_game_non_bsp_zone_set;
class c_game_system_resource_registrar;
class c_scenario_resource_registry;
struct structure_bsp;
struct cluster_portal;
struct structure_instanced_geometry_instance;
struct s_collision_kd_hierarchy_static;
struct s_structure_bsp_resources;
struct pathfinding_data;
struct s_bsp3d_kd_super_node;

struct s_scenario_portal_context
{
    struct s_portal_list
    {
        short first_portal_index;
        short last_portal_index;
    };

    struct s_portal_and_cluster_reference
    {
        short cluster_reference_packed;
        short portal_index;
    };

    long portal_list_count;
    long portal_count;
    s_static_array<s_portal_list, 2048> portal_lists;
    s_static_array<s_portal_and_cluster_reference, 8192> portals;
};

struct structure_context
{
    structure_context(void) :
        collision_bsp_reference()
    {
    }

    long structure_bsp_index;
    union
    {
        long unknown_04;
        long pvs_index;
    };
    union
    {
        structure_bsp const * bsp;
        struct structure_bsp const * structure_bsp;
    };
    union
    {
        unsigned char unknown_0C[0x08];
        struct
        {
            structure_instanced_geometry_instance const * instances;
            long instance_count;
        };
    };
    union
    {
        s_collision_kd_hierarchy_static const * collision_hierarchy;
        s_collision_kd_hierarchy_static const * kd_hierarchy;
    };
    union
    {
        s_tag_block super_node_mappings;
        real_point3d bounds_x;
    };
    real_point3d bounds_y;
    real_point3d bounds_z;
    plane3d const * planes;
    long plane_count;
    s_structure_bsp_resources * structure_resources;
    c_collision_bsp_reference collision_bsp_reference;
    pathfinding_data * pf_data;
    s_bsp3d_kd_super_node const * super_nodes;
    long super_node_count;
    long bsp_version_or_flags;
    s_static_array<short, 256> root_cluster_references;
    s_static_array<short, 256> portal_list_index;
};

/* ---------- prototypes */

extern float structure_distance_to_closest_portal(real_point3d const * position, struct s_cluster_reference cluster_reference);

extern void structures_initialize(void);
extern void structures_dispose(void);
extern void structures_initialize_for_new_map(void);
extern void structures_dispose_from_old_map(void);
extern void structures_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
extern void structures_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
extern void structures_prepare_for_new_zone_set(unsigned long old_zone_set_mask, unsigned long new_zone_set_mask);
extern void structures_attach_resources_to_bsp_zone(long structure_bsp_index, long zone_index, c_game_system_resource_registrar * registrar);
extern void structures_prepare_for_non_bsp_zone_set_switch(s_game_non_bsp_zone_set const * old_set, s_game_non_bsp_zone_set const * new_set, c_scenario_resource_registry * registry);
extern void structures_initialize_for_new_non_bsp_zone_set(s_game_non_bsp_zone_set const * zone_set);
extern void structures_dispose_from_old_non_bsp_zone_set(s_game_non_bsp_zone_set const * zone_set);
extern void structures_context_cache_load_from_game_state(long game_state_proc_flags);
extern void structures_context_cache_initialize(void);
extern void structures_context_cache_dirty(void);
extern void structures_context_cache_validate(void);
extern void structure_context_build(long structure_bsp_index, structure_context * context);
extern void scenario_portal_context_build(s_scenario_portal_context * scenario_portal_context, s_static_array<structure_context, 16> * structure_contexts);
extern s_scenario_portal_context const * scenario_portal_context_get(void);
extern structure_context const * structure_context_get(long structure_bsp_index, s_static_array<long, k_structure_context_storage_count> * storage);
extern structure_instanced_geometry_instance const * structure_context_cache_get_instance(long structure_bsp_index, long instance_index);

struct structure_bsp;
struct cluster_portal;
union real_point3d;

extern float structure_distance_to_portal(structure_bsp const * structure, cluster_portal const * portal, real_point3d const * point);
extern structure_bsp const * global_structure_bsp_get(long structure_bsp_index);

/* ---------- globals */

extern bool g_structure_contexts_dirty;
extern s_scenario_portal_context g_scenario_portal_context;
extern s_static_array<structure_context, 16> g_structure_contexts;

/* ---------- public code */

#endif // __STRUCTURES_H__

