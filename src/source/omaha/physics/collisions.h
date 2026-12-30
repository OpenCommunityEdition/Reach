#pragma once
#ifndef __COLLISIONS_H__
#define __COLLISIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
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

struct structure_context;
struct collision_feature_list;
struct collision_plane;
struct s_collision_materials_extant_flags;

struct s_collision_materials_extant_flags
{
    unsigned long flags[16];
};

struct s_structure_bounds_collision_result
{
    float t;
    long structure_bsp_index;
};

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

struct s_collision_test_point_result
{
    long type;
    long structure_bsp_index;
    long instanced_geometry_instance_index;
    void initialize(void);
    long object_index;
};

class c_collision_bsp_test_vector_full_result
{
public:
    enum
    {
        k_maximum_super_node_references = 256,
    };

    struct s_super_node_reference
    {
        short next_reference_index;
        short super_node_index;
        short node_index;
        short result_parent_index;
        short unknown_08;
        unsigned char terminal;
    };

    unsigned char unknown_000[0x1C];
    s_static_array<short, k_maximum_super_node_references> leaf_cluster_indices;
    unsigned char unknown_21C[0xA28 - 0x21C];
    s_static_array<s_super_node_reference, k_maximum_super_node_references> super_node_references;
    long get_first_leaf_index(void) const;
    long get_last_leaf_index(void) const;
};

class c_collision_bsp_test_vector_full_attached_result
{
public:
    c_collision_bsp_test_vector_full_attached_result(long attached_object_index);
    unsigned char unknown_0000[0x1628];
    long attached_object_index;
};

/* ---------- prototypes */

extern bool collision_test_vector(s_collision_test_flags flags, real_point3d const * point, vector3d const * vector, long first_ignore_object_index, long second_ignore_object_index, collision_result * collision);
extern bool collision_test_vector_exit(collision_result const * entry_collision, s_collision_test_flags flags, real_point3d const * point, vector3d const * vector, collision_result * exit_collision);
extern c_instance_collision_cull_flags collision_instance_cull_flags_from_instance(structure_instanced_geometry_instance const * instance, structure_instanced_geometry_definition const * definition);
extern bool object_test_point_internal(long object_index, bool test_children, s_collision_test_flags flags, real_point3d const * point, long first_ignore_object_index, long second_ignore_object_index);
extern bool object_test_vector(long object_index, bool test_children, s_collision_test_flags flags, unsigned long bsp_flags, real_point3d const * point, vector3d const * vector, long first_ignore_object_index, long second_ignore_object_index, long third_ignore_object_index, s_collision_materials_extant_flags const * material_flags, collision_result * collision);
extern void object_get_features_in_sphere(long object_index, s_collision_test_flags flags, real_point3d const * center, float radius, float height, float width, long first_ignore_object_index, long second_ignore_object_index, collision_feature_list * features);
extern bool instanced_geometry_test_point_internal(structure_context const * context, long instanced_geometry_instance_index, c_collision_test_flags flags, real_point3d const * point);
extern bool instanced_geometry_test_vector_internal(structure_context const * context, long instanced_geometry_instance_index, c_collision_test_flags flags, unsigned long bsp_flags, real_point3d const * point, vector3d const * vector, collision_result * collision);
extern void instanced_geometry_get_features_in_sphere(structure_context const * context, long instanced_geometry_instance_index, c_collision_test_flags flags, real_point3d const * center, float radius, float height, float width, collision_feature_list * features);
extern bool collision_test_point(s_collision_test_flags flags, real_point3d const * point, long first_ignore_object_index, long second_ignore_object_index);
extern bool collision_test_sphere(s_collision_test_flags flags, real_point3d const * point, float radius, long first_ignore_object_index, long second_ignore_object_index);
extern bool collision_test_point(s_collision_test_flags flags, real_point3d const * point, long first_ignore_object_index, long second_ignore_object_index, e_collision_result_type * collision_type);
extern short collision_move_sphere(s_collision_test_flags flags, real_point3d const * origin, vector3d const * vector, float radius, long first_ignore_object_index, long second_ignore_object_index, real_point3d * new_origin, vector3d * new_vector, short maximum_plane_count, collision_plane * planes);

/* ---------- globals */

/* ---------- public code */


extern bool collision_test_line(
    s_collision_test_flags flags,
    real_point3d const * start_point,
    real_point3d const * end_point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_result * collision);

class c_collision_bsp_test_vector_result;
extern void build_collision_result_from_bsp_result(collision_result * collision, c_collision_bsp_test_vector_result const * result, real_matrix4x3 const * transform);
extern c_object_collision_cull_flags collision_compute_object_cull_flags(long object_index);
extern c_object_collision_cull_flags collision_compute_object_cull_flags(s_collision_test_flags flags);
extern c_instance_collision_cull_flags collision_compute_instance_cull_flags(c_collision_test_flags flags);
extern bool object_is_boarding(long object_index);
extern bool object_should_test_children(long object_index);
extern bool test_object(long object_index, struct object_header_datum const * object_header, struct object_datum const * object, s_collision_test_flags flags, long first_ignore_object_index, long second_ignore_object_index, long third_ignore_object_index);
extern long collision_test_line_attached_find_first_attachment_header(long object_index, real_point3d const * start_point, real_point3d const * end_point);
extern void collision_fix_pill_nudge_collision(s_collision_test_flags flags, real_point3d const * point, vector3d const * vector, long first_ignore_object_index, long second_ignore_object_index, collision_plane * collision);
extern bool collision_find_good_projectile_point(real_point3d const * known_good_point, real_point3d const * desired_point, real_point3d * good_point, long first_ignore_object_index, long second_ignore_object_index);
extern bool collision_get_features_in_sphere(s_collision_test_flags flags, real_point3d const * center, float radius, float height, float width, long first_ignore_object_index, long second_ignore_object_index, collision_feature_list * features);
extern short collision_move_point(real_point3d const * old_position, vector3d const * old_velocity, collision_feature_list const * features, real_point3d * new_position, vector3d * new_velocity, short maximum_plane_count, collision_plane * planes);
extern c_global_material_type collision_calculate_structure_global_material_type(long structure_bsp_index, real_point3d const * position, long surface_index, long instanced_geometry_index, bool use_render_method);
extern c_global_material_type collision_calculate_structure_global_material_type(long structure_bsp_index, c_collision_bsp_reference bsp, real_point3d const * position, long surface_index, long instanced_geometry_index, bool use_render_method);
extern bool collision_test_pill(s_collision_test_flags flags, real_point3d const * point, vector3d const * vector, float radius, long first_ignore_object_index, long second_ignore_object_index, collision_result * collision);
extern bool collision_materials_extant_flags_test(s_collision_materials_extant_flags const * flags, long material_index);
extern bool instanced_geometry_test_point(long structure_bsp_index, long instanced_geometry_instance_index, c_collision_test_flags flags, real_point3d const * point);
extern bool object_test_point(long object_index, s_collision_test_flags flags, real_point3d const * point, long first_ignore_object_index, long second_ignore_object_index);
extern bool collision_test_point(s_collision_test_flags flags, real_point3d const * point, long first_ignore_object_index, long second_ignore_object_index, s_collision_test_point_result * result);
extern bool collision_test_point_against_cluster(s_collision_test_flags flags, c_object_collision_cull_flags object_cull_flags, c_instance_collision_cull_flags instance_cull_flags, real_point3d const * point, long first_ignore_object_index, long second_ignore_object_index, s_cluster_reference cluster_reference, s_collision_test_point_result * result, struct s_object_marking_data * marking_data);
extern bool collision_test_sphere(long structure_bsp_index, s_collision_test_flags flags, real_point3d const * point, float radius, long first_ignore_object_index, long second_ignore_object_index);
extern void initialize_collision_result(collision_result * collision);
extern unsigned long build_bsp_flags_from_collision_flags(c_collision_test_flags flags);
extern bool collision_test_vector(s_collision_test_flags flags, bool allow_attached, real_point3d const * point, vector3d const * vector, long first_ignore_object_index, long second_ignore_object_index, long third_ignore_object_index, collision_result * collision);
extern bool collision_test_vector_attached(long object_index, s_collision_test_flags flags, real_point3d const * point, vector3d const * vector, long first_ignore_object_index, long second_ignore_object_index, collision_result * collision);
extern bool collision_test_vector_attached(long object_index, s_collision_test_flags flags, bool allow_attached, real_point3d const * point, vector3d const * vector, long first_ignore_object_index, long second_ignore_object_index, long third_ignore_object_index, collision_result * collision);
extern bool collision_test_line(s_collision_test_flags flags, bool allow_attached, real_point3d const * start_point, real_point3d const * end_point, long first_ignore_object_index, long second_ignore_object_index, long third_ignore_object_index, collision_result * collision);
extern bool collision_test_line_attached(long object_index, s_collision_test_flags flags, real_point3d const * start_point, real_point3d const * end_point, long first_ignore_object_index, long second_ignore_object_index, collision_result * collision);
extern bool collision_test_line_attached(long object_index, s_collision_test_flags flags, bool allow_attached, real_point3d const * start_point, real_point3d const * end_point, long first_ignore_object_index, long second_ignore_object_index, long third_ignore_object_index, collision_result * collision);
extern bool collision_test_line_exit(collision_result const * entry_collision, s_collision_test_flags flags, real_point3d const * start_point, real_point3d const * end_point, collision_result * exit_collision);
extern bool collision_test_rectangle3d(real_rectangle3d const * bounds, real_point3d const * point, vector3d const * vector, float maximum_t, float * t_min, float * t_max);
extern short collision_move_pill(s_collision_test_flags flags, real_point3d const * origin, vector3d const * vector, float height, float radius, long first_ignore_object_index, long second_ignore_object_index, real_point3d * new_origin, vector3d * new_vector, short maximum_plane_count, collision_plane * planes);
extern void describe_collision_test_point_result(s_collision_test_point_result const * result, char * buffer, long buffer_size);

#endif // __COLLISIONS_H__

