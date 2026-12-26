#ifndef __STRUCTURES_H__
#define __STRUCTURES_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_structure_context_storage_count = 280,
};

/* ---------- definitions */

struct structure_bsp;
struct s_collision_kd_hierarchy_static;

struct structure_context
{
    long structure_bsp_index;
    long unknown_04;
    structure_bsp const * bsp;
    unsigned char unknown_0C[0x08];
    s_collision_kd_hierarchy_static const * collision_hierarchy;
    s_tag_block super_node_mappings;
    union
    {
    unsigned char unknown_24[0x30];
        struct
        {
            unsigned char unknown_24_to_3c[0x18];
            plane3d const * planes;
            long plane_count;
        };
    };
    s_bsp3d_kd_super_node const * super_nodes;
    long super_node_count;
};

/* ---------- prototypes */

extern float structure_distance_to_closest_portal(real_point3d const * position, struct s_cluster_reference cluster_reference);

extern void structures_context_cache_load_from_game_state(long game_state_proc_flags);
extern void structures_context_cache_initialize(void);
extern structure_context const * structure_context_get(long structure_bsp_index, s_static_array<long, k_structure_context_storage_count> * storage);

struct structure_bsp;
struct cluster_portal;
union real_point3d;

extern float structure_distance_to_portal(structure_bsp const * structure, cluster_portal const * portal, real_point3d const * point);
extern structure_bsp const * global_structure_bsp_get(long structure_bsp_index);

/* ---------- globals */

/* ---------- public code */

#endif // __STRUCTURES_H__

