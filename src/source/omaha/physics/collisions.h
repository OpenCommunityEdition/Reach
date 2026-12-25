#pragma once
#ifndef __COLLISIONS_H__
#define __COLLISIONS_H__

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\physics\collision_constants.h"

/* ---------- constants */

enum e_collision_result_type
{
    _collision_result_none = 0,
    _collision_result_structure,
    _collision_result_media,
    _collision_result_instanced_geometry,
    _collision_result_object,
    k_collision_result_type_count,
};

enum e_instance_collision_cull_flag
{
    _instance_collision_cull_non_pathfindable_bit = 0,
    _instance_collision_cull_does_not_block_aoe_bit,
    _instance_collision_cull_render_only_bit,
    k_instance_collision_cull_flag_count,
};

/* ---------- definitions */

struct structure_instanced_geometry_instance;
struct structure_instanced_geometry_definition;

typedef c_flags<e_instance_collision_cull_flag, unsigned short, k_instance_collision_cull_flag_count, s_default_enum_string_resolver> c_instance_collision_cull_flags;

struct collision_result
{
    collision_result(void);

    e_collision_result_type type;               // 0x00
    float t;                                    // 0x04
    real_point3d point;                         // 0x08
    s_location start_location;                  // 0x14
    s_location location;                        // 0x16
    c_collision_bsp_reference bsp;              // 0x18
    c_global_material_type global_material_type; // 0x20
    plane3d plane;                              // 0x24
    long instanced_geometry_instance_index;     // 0x34
    long object_index;                          // 0x38
    short region_index;                         // 0x3C
    short node_index;                           // 0x3E
    long bsp_reference;                         // 0x40
    long structure_bsp_index;                   // 0x44
    long leaf_index;                            // 0x48
    long surface_index;                         // 0x4C
    long plane_designator;                      // 0x50
    unsigned char flags;                        // 0x54
    unsigned char breakable_surface_index;      // 0x55
    unsigned char breakable_surface_set_index;  // 0x56
    short material_index;                       // 0x58
    unsigned char unknown_5a;                   // 0x5A
    long kd_node_test_count;                    // 0x5C
    long instance_test_count;                   // 0x60
    long unknown_64;                            // 0x64
};

/* ---------- prototypes */

extern bool collision_test_vector(s_collision_test_flags flags, real_point3d const * point, vector3d const * vector, long first_ignore_object_index, long second_ignore_object_index, collision_result * collision);
extern c_instance_collision_cull_flags collision_instance_cull_flags_from_instance(structure_instanced_geometry_instance const * instance, structure_instanced_geometry_definition const * definition);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISIONS_H__

