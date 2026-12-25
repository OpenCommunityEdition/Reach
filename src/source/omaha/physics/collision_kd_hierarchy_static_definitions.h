#pragma once
#ifndef __COLLISION_KD_HIERARCHY_STATIC_DEFINITIONS_H__
#define __COLLISION_KD_HIERARCHY_STATIC_DEFINITIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_hash_table.h"
#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_hash_table_tag_data.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collisions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_attached_cluster_references = 512,
    k_maximum_instances_per_bounds = 32,
};

/* ---------- definitions */

struct structure_bsp;
struct structure_instanced_geometry_instance;
struct structure_instanced_geometry_definition;
struct s_structure_bsp_resources;

typedef c_static_hash_table_tag_data<long> c_collision_hierarchy_static_hash_data;
typedef c_static_hash_table<c_collision_hierarchy_static_hash_data, 0x21454574, 0x625E5E26, 0x4C612536> t_collision_hierarchy_static_hash_table;

struct s_collision_kd_hierarchy_static_header
{
    c_instance_collision_cull_flags cull_flags;
    short instance_index;
    unsigned long instance_index_dword_mask;
    short bsp_index;
    unsigned short bsp_mask;
};

struct s_collision_kd_hierarchy_static_node
{
    s_tag_block render_only_headers;
    s_tag_block collidable_headers;
    short child_indices[2];
    short parent_index;
    short cluster_index;
};

struct s_super_node_mapping
{
    s_static_array<short, k_super_node_node_count + k_super_node_child_indices_count> indices;
    short pad;
};

struct s_cluster_table
{
    s_tag_block super_node_mappings;
};

struct s_collision_kd_hierarchy_static_in_use_mask
{
    unsigned long mask;
};

struct s_collision_kd_hierarchy_static
{
    c_collision_hierarchy_static_hash_data hash_data;
    s_tag_block nodes;
    s_tag_block in_use_masks;
    s_tag_block cluster_table;
};

struct s_super_node_aabbs
{
    unsigned long aabb_mask;
    s_static_array<real_rectangle3d, k_super_node_node_count + k_super_node_child_indices_count> aabbs;
};

struct s_attach_element_to_cluster_data
{
    structure_bsp const * structure;
    s_collision_kd_hierarchy_static * hierarchy;
    c_bsp3d_reference bsp;
    s_cluster_reference cluster_reference;
    bool attach_elements;
    bool attached_through_seam;
    long instance_index;
    short instance_bsp_index;
    real_rectangle3d instance_bounds;
    real_point3d instance_center;
    float instance_radius;
    structure_instanced_geometry_instance const * instance;
    structure_instanced_geometry_definition const * definition;
    float minimum_extent;
    float maximum_extent_ratio;
    s_static_array<s_cluster_reference, k_maximum_attached_cluster_references> * cluster_references;
    long * cluster_reference_count;
    mutable long attach_count;
};

/* ---------- prototypes */

extern void collision_kd_hierarchy_static_initialize(void);
extern void collision_kd_hierarchy_static_build(void);
extern void collision_kd_hierarchy_build_non_ternimal_traversal_geometry_recursive(long structure_bsp_tag_index, long super_node_index, long internal_super_node_index, long super_node_level_index, s_static_array<long, 128> & super_node_stack, long & super_node_stack_count);
extern void collision_kd_hierarchy_attach_instance(s_cluster_reference cluster_reference, bool attached_through_seam, real_rectangle3d instance_bounds, long instance_index, long instance_bsp_index);
extern void collision_kd_hierarchy_attach_instance_recursive(s_attach_element_to_cluster_data const * data, real_rectangle3d const * bounds, long parent_dimension_index, long super_node_index, long internal_super_node_index, long super_node_level_index, bool attached, bool read_seam_clusters);
extern bool viable_instance_bounds(s_attach_element_to_cluster_data const * data, real_rectangle3d const * node_bounds, real_rectangle3d const * instance_bounds);
extern bool collision_hierarchy_read_attached_seam_cluster_info(s_attach_element_to_cluster_data const * data, long super_node_index, long internal_super_node_index, long super_node_level_index);
extern void collision_hierarchy_attach_element_to_kd_node(real_rectangle3d const * bounds, s_attach_element_to_cluster_data const * data, long super_node_index, long internal_super_node_index, long super_node_level_index);
extern void collision_hierarchy_create_headers_recursive(s_attach_element_to_cluster_data const * data, long super_node_index, long internal_super_node_index, short * node_index, long child_node_index, bool child_above);
extern void structure_bsp_build_collision_hierarchy_aabbs_recursive(structure_bsp * structure, c_bsp3d_reference bsp, s_static_array<s_super_node_aabbs, k_bsp3d_maximum_super_node_count> & super_node_aabbs, real_rectangle3d const & bounds, long super_node_index, long internal_super_node_index, long super_node_level_index);
extern void structure_bsp_build_collision_hierarchy_aabbs(long structure_bsp_tag_index, s_structure_bsp_resources const * resources);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISION_KD_HIERARCHY_STATIC_DEFINITIONS_H__
