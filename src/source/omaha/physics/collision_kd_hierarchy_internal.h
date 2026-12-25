#ifndef __COLLISION_KD_HIERARCHY_INTERNAL_H__
#define __COLLISION_KD_HIERARCHY_INTERNAL_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\math\xboxmath_collision.h"
#include "omaha\physics\collision_kd_hierarchy_types_internal.h"
#include "omaha\structures\structures.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_collision_hierarchy_cluster_reference_count = 512,
};

/* ---------- definitions */

struct s_collision_hierarchy_hash_table_key
{
    unsigned long super_node_index : 11;
    unsigned long internal_node_index : 5;
    long cluster_reference : 16;
};

struct s_collision_hierarchy_node_header
{
    long identifier;
    s_collision_hierarchy_hash_table_key key;
    long first_element_index;
    long parent_index;
    long child_indices[2];
    unsigned char element_type_mask;
    unsigned char child_element_type_mask;
    unsigned char child_object_type_mask;
    unsigned char object_type_mask;
};

struct s_collision_hierarchy_node_header_empty : public s_collision_hierarchy_node_header
{
    s_collision_hierarchy_node_header_empty(void)
    {
        memset(this, 0, sizeof(*this));
        child_indices[0] = NONE;
        child_indices[1] = NONE;
        first_element_index = NONE;
        parent_index = NONE;
    }
};

struct s_collision_hierarchy_element_header
{
    long identifier;
    s_collision_hierarchy_element_payload payload;
    long node_index;
    long next_reference_element_index;
    long next_element_index;
    unsigned char unknown_2C[0x30 - 0x2C]; // size 0x30 is proven by determinism_debug_consumers.cpp
};

/* ---------- prototypes */

extern long collision_hierarchy_cluster_root_element_get(s_collision_hierarchy_hash_table_key key);
extern long collision_hierarchy_hash_table_find(s_collision_hierarchy_hash_table_key key);
extern long collision_hierarchy_hash_table_find(long super_node_index, long internal_node_index, long cluster_reference_packed);
extern s_collision_hierarchy_hash_table_key collision_hierarchy_hash_table_key_get(s_cluster_reference cluster_reference, long super_node_index, long internal_node_index);
extern bool collision_hierarchy_read_attached_seam_cluster_info(structure_context const * context, s_cluster_reference cluster_reference, real_point3d const * center, float radius, s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> * cluster_references, long * cluster_reference_count, long attached_seam_index);
extern bool collision_hierarchy_read_attached_seam_cluster_info(structure_context const * context, s_cluster_reference cluster_reference, real_point3d const * center, float radius, s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> * cluster_references, long * cluster_reference_count, long super_node_index, long internal_node_index);
extern bool collision_hierarchy_read_attached_seam_cluster_info(structure_context const * context, s_cluster_reference cluster_reference, long super_node_index, long internal_node_index, XMVECTOR * planes, real_point3d const * origin, vector3d const * direction, float length, float sine_angle, float cosine_angle, s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> * cluster_references, long * cluster_reference_count);
extern bool intersect_sphere_6_planes(XMVECTOR const * planes, real_point3d const * center, float radius);
extern AxisAlignedBox const * AxisAlignedBox_from_real_rectangle3d(AxisAlignedBox * box, real_rectangle3d const * rectangle);
extern bool rectangle_intersects_rectangle3d(real_rectangle3d const * a, real_rectangle3d const * b);

/* ---------- globals */

extern __declspec(thread) s_data_array * g_collision_hierarchy_node_data;
extern __declspec(thread) s_data_array * g_collision_hierarchy_element_data;

/* ---------- public code */

#endif // __COLLISION_KD_HIERARCHY_INTERNAL_H__

