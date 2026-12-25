#pragma once
#ifndef __COLLISION_KD_HIERARCHY_TYPES_INTERNAL_H__
#define __COLLISION_KD_HIERARCHY_TYPES_INTERNAL_H__

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\visibility\visibility_collection.h"

/* ---------- constants */

enum e_collision_hierarchy_element_type
{
    _collision_hierarchy_element_type_object = 0,
    _collision_hierarchy_element_type_object_spatial,
    _collision_hierarchy_element_type_light,
    k_collision_hierarchy_element_type_count,
};

/* ---------- definitions */

struct s_collision_hierarchy_node_header
{
    unsigned short identifier;
    unsigned char pad_02[0x1C - 0x02];
};

struct s_collision_hierarchy_element_header
{
    unsigned short identifier;
    unsigned char pad_02[0x30 - 0x02];
};

struct s_collision_hierarchy_element_reference
{
    long type;
    long buffer;
};

struct s_collision_hierarchy_element_payload
{
    s_collision_hierarchy_element_reference reference;
    unsigned char buffer[0x14];
};

struct s_collision_hierarchy_object_reference
{
    long object_index;
};

struct s_collision_hierarchy_object_spatial_reference
{
    long object_index;
};

struct s_collision_hierarchy_light_reference
{
    long light_index;
};

struct s_collision_hierarchy_object_payload : public s_object_cluster_payload
{
};

struct s_collision_hierarchy_object_spatial_payload : public s_object_cluster_payload
{
};

/* ---------- prototypes */

extern unsigned char packed_object_mask_from_object_mask(c_collision_test_objects_flags object_flags);
extern bool super_node_child_get(s_bsp3d_kd_super_node const * super_node, long * super_node_index, long * internal_node_index, bool above);

template<typename t_reference>
extern t_reference const * buffer_cast_const(s_collision_hierarchy_element_reference const * reference);
template<typename t_payload>
extern t_payload const * buffer_cast_const(s_collision_hierarchy_element_payload const * payload);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISION_KD_HIERARCHY_TYPES_INTERNAL_H__

