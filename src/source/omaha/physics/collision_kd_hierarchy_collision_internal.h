#pragma once
#ifndef __COLLISION_KD_HIERARCHY_COLLISION_INTERNAL_H__
#define __COLLISION_KD_HIERARCHY_COLLISION_INTERNAL_H__

/* ---------- headers */

#include "omaha\physics\collision_kd_hierarchy_internal.h"
#include "omaha\physics\collisions.h"

/* ---------- constants */

enum
{
    k_collision_hiearchy_traversal_stack_size = 2048,
    k_collision_hiearchy_traversal_visibility_stack_size = 1024,
};

enum e_frustum_intersection
{
    _frustum_intersection_none = 0,
    _frustum_intersection_partial,
    _frustum_intersection_contained,
};

static float const k_inscribed_box_half_extent_scale = 0.70710677f;

/* ---------- definitions */

struct s_structure_super_node_mapping;

struct s_collision_hierarchy_test_arguements
{
    real_point3d const * point;
    vector3d const * vector;
    long first_ignore_object_index;
    long second_ignore_object_index;
    long third_ignore_object_index;
    collision_result * collision;
    c_object_collision_cull_flags object_cull_flags;
    c_instance_collision_cull_flags instance_cull_flags;
    unsigned long bsp_flags;
    s_object_marking_data * marking_data;
    s_collision_hierarchy_test_arguements(
        real_point3d const * _point,
        vector3d const * _vector,
        long _first_ignore_object_index,
        long _second_ignore_object_index,
        long _third_ignore_object_index,
        collision_result * _collision,
        c_object_collision_cull_flags _object_cull_flags,
        c_instance_collision_cull_flags _instance_cull_flags,
        unsigned long _bsp_flags,
        s_object_marking_data * _marking_data);
};

struct s_structure_instance_reference
{
    short structure_bsp_index;
    short instance_index;
};

struct s_hierarchy_stack_element
{
    real_rectangle3d bounds;
    short super_node_index;
    short internal_node_index;
    long node_index;
    bool attached_seams_read;
};

struct s_dynamic_test_aabb_against_cluster_input
{
    s_dynamic_test_aabb_against_cluster_input(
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
        s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> * cluster_references);

    structure_context const * context;
    structure_bsp const * bsp;
    long super_node_count;
    s_collision_test_flags flags;
    c_flags_no_init<e_object_collision_cull_flag, unsigned short, k_object_collision_cull_flags_count> cull_flags;
    unsigned char packed_object_mask;
    unsigned long element_type_mask;
    real_rectangle3d const * bounds;
    real_point3d const * center;
    float radius;
    s_cluster_reference cluster_reference;
    s_collision_hierarchy_element_reference * elements;
    long maximum_element_count;
    s_object_marking_data * marking_data;
    unsigned long object_type_mask;
    long element_count;
    long * cluster_reference_count;
    s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> * cluster_references;
};

struct s_dynamic_test_cone_against_cluster_input
{
    structure_context const * context;
    structure_bsp const * bsp;
    s_collision_test_flags flags;
    c_object_collision_cull_flags cull_flags;
    unsigned char packed_object_mask;
    unsigned long element_type_mask;
    s_object_marking_data * marking_data;
    long cluster_count;
    s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> cluster_references;
    XMVECTOR planes[6];
    real_point3d const * origin;
    vector3d const * direction;
    float length;
    float sine_angle;
    float cosine_angle;
    s_collision_hierarchy_element_reference * elements;
    long maximum_element_count;
    long element_count;
};

struct s_frustum_test_input
{
    s_cluster_reference cluster_reference;
    long region_cluster_index;
    c_visibility_collection * collection;
    s_object_marking_data * marking_data;
    s_object_user_marking_data * user_marking_data;
    long cluster_light_marker;
    long light_marker;
    structure_context const * context;
    Sphere bounding_sphere;
    AxisAlignedBox inscribed_box;
    float inscribed_half_extent;
    s_visibility_region const * region;
    visibility_cluster const * cluster;
    unsigned long element_type_mask;
};

/* ---------- prototypes */

extern long collision_hierarchy_kd_node_test_vector(s_collision_hierarchy_test_arguements * args, c_collision_bsp_test_vector_full_result * full_result, real_rectangle3d const * bounds, long first_reference_index, long cluster_reference_packed, s_collision_test_flags flags, s_object_marking_data * marking_data);
extern void collision_result_normalize_t_and_vector(collision_result * collision, vector3d * vector);
extern void collision_result_denormalize_t_and_vector(collision_result * collision, vector3d const * original_vector, vector3d * vector);
extern unsigned long collision_hierarchy_dynamic_kd_node_test_vector(s_collision_hierarchy_test_arguements * args, c_collision_bsp_test_vector_full_result const * full_result, real_rectangle3d const * bounds, s_collision_test_flags flags, vector3d const * vector, long reference_index, long cluster_reference_packed, s_object_marking_data * marking_data);
extern unsigned long collision_hierarchy_static_kd_node_test_vector(s_collision_hierarchy_test_arguements * args, c_collision_bsp_test_vector_full_result const * full_result, real_rectangle3d const * bounds, c_collision_test_flags flags, vector3d const * vector, long reference_index, long cluster_reference_packed);
extern bool collision_hierarchy_test_point_against_cluster(s_collision_test_flags flags, c_object_collision_cull_flags object_cull_flags, c_instance_collision_cull_flags instance_cull_flags, real_point3d const * point, long first_ignore_object_index, long second_ignore_object_index, s_cluster_reference cluster_reference, s_collision_test_point_result * result, s_object_marking_data * marking_data);
extern bool collision_hierarchy_static_point_against_cluster(s_collision_test_flags flags, c_instance_collision_cull_flags cull_flags, real_point3d const * point, s_cluster_reference cluster_reference, s_collision_test_point_result * result);
extern s_bsp3d_kd_super_node const * structure_context_get_super_node(structure_context const * context, long super_node_index);
extern bool collision_hierarchy_dynamic_point_against_cluster(s_collision_test_flags flags, c_object_collision_cull_flags cull_flags, real_point3d const * point, long first_ignore_object_index, long second_ignore_object_index, structure_context const * structure_context, s_cluster_reference cluster_reference, s_collision_test_point_result * result, s_object_marking_data * marking_data);
extern void collision_hierarchy_test_sphere_against_cluster(s_collision_test_flags flags, c_object_collision_cull_flags object_cull_flags, c_instance_collision_cull_flags instance_cull_flags, real_point3d const * center, float radius, float height, float width, long first_ignore_object_index, long second_ignore_object_index, s_cluster_reference cluster_reference, collision_feature_list * features, s_object_marking_data * marking_data);
extern long collision_hierarhcy_static_test_aabb_against_cluster(real_rectangle3d const * bounds, real_point3d const * center, float radius, c_instance_collision_cull_flags cull_flags, structure_context const * context, s_cluster_reference cluster_reference, s_structure_instance_reference * instances, long maximum_instance_count);
extern void structure_instance_reference_set(s_structure_instance_reference * reference, long structure_bsp_index, long instance_index);
extern s_hierarchy_stack_element const * static_stack_element_get(s_hierarchy_stack_element * element, real_rectangle3d const * bounds, long super_node_index, long internal_node_index, long node_index, bool attached_seams_read);
extern bool rectangle_split_by_plane(real_rectangle3d const * rectangle, long dimension_index, float distance, bool above, real_rectangle3d * result);
extern long collision_hierarhcy_dynamic_test_aabb_against_cluster(s_collision_test_flags flags, c_object_collision_cull_flags cull_flags, unsigned char packed_object_mask, unsigned long element_type_mask, real_rectangle3d const * bounds, real_point3d const * center, float radius, structure_context const * context, s_cluster_reference cluster_reference, s_collision_hierarchy_element_reference * elements, long maximum_element_count, s_object_marking_data * marking_data, s_static_array<s_cluster_reference, k_collision_hierarchy_cluster_reference_count> * cluster_references, long * cluster_reference_count);
extern long collision_hierarhcy_dynamic_test_aabb_against_cluster(s_dynamic_test_aabb_against_cluster_input * input, s_bsp3d_kd_super_node const * super_nodes);
extern void collision_hierarhcy_dynamic_test_aabb(s_hierarchy_stack_element const * root_element, s_dynamic_test_aabb_against_cluster_input * input, s_bsp3d_kd_super_node const * super_nodes);
extern void collision_hierarhcy_dynamic_test_aabb_test_element_headers(long element_index, s_dynamic_test_aabb_against_cluster_input * input);
extern void collision_hierarhcy_dynamic_test_aabb_read_leaf(s_structure_super_node_mapping const * super_node_mapping, long node_index, long super_node_index, long internal_node_index, bool attached_seams_read, s_dynamic_test_aabb_against_cluster_input * input);
extern long collision_hierarchy_test_sphere_against_cluster_instances(c_instance_collision_cull_flags cull_flags, real_point3d const * center, float radius, s_cluster_reference cluster_reference, s_structure_instance_reference * instances, long maximum_instance_count);
extern long collision_hierarchy_objects_in_sphere(s_collision_test_flags flags, c_object_collision_cull_flags cull_flags, real_point3d const * center, float radius, s_cluster_reference cluster_reference, long * object_indices, long maximum_object_count, s_object_marking_data * marking_data);
extern long collision_hierarchy_objects_in_sphere_attached(long attached_element_index, s_collision_test_flags flags, c_object_collision_cull_flags cull_flags, real_point3d const * center, float radius, s_cluster_reference cluster_reference, long * object_indices, long maximum_object_count, s_object_marking_data * marking_data);
extern long collision_hierarhcy_dynamic_test_aabb_against_node(long node_index, s_collision_test_flags flags, c_object_collision_cull_flags cull_flags, unsigned char packed_object_mask, unsigned long element_type_mask, real_rectangle3d const * bounds, real_point3d const * center, float radius, structure_context const * context, s_collision_hierarchy_element_reference * elements, long maximum_element_count, s_object_marking_data * marking_data);
extern long collision_hierarhcy_dynamic_test_aabb_against_node(s_dynamic_test_aabb_against_cluster_input * input, long node_index);
extern void collision_hierarhcy_dynamic_test_cone_against_cluster(s_dynamic_test_cone_against_cluster_input * input, s_cluster_reference cluster_reference);
extern void collision_hierarhcy_dynamic_test_frustum_test_element_headers(long element_index, s_dynamic_test_cone_against_cluster_input * input);
extern void collision_hierarhcy_dynamic_test_frustum_read_leaf(s_structure_super_node_mapping const * super_node_mapping, s_cluster_reference cluster_reference, long node_index, long super_node_index, long internal_node_index, bool attached_seams_read, s_dynamic_test_cone_against_cluster_input * input);
extern long collision_hierarchy_objects_in_cone(s_collision_test_flags flags, c_object_collision_cull_flags cull_flags, real_point3d const * origin, vector3d const * direction, float length, float angle, s_cluster_reference cluster_reference, long * object_indices, long maximum_object_count, bool debug_render);
extern void set_real_plane3d(plane3d * plane, float i, float j, float k, float d);
extern long collision_hierarchy_cluster_get_first_object_and_payload(s_collisoin_hierarchy_cluster_iterator * iterator, s_cluster_reference cluster_reference, s_object_marking_data * marking_data, s_object_cluster_payload const ** payload);
extern void collision_hierarchy_cluster_iterator_initialize(s_collisoin_hierarchy_cluster_iterator * iterator, unsigned long element_type_mask, s_cluster_reference cluster_reference);
extern long collision_hierarchy_cluster_get_next_object_and_payload(s_collisoin_hierarchy_cluster_iterator * iterator, s_object_marking_data * marking_data, s_object_cluster_payload const ** payload);
extern long collision_hierarchy_cluster_get_next_element(s_collisoin_hierarchy_cluster_iterator * iterator);
extern void collision_hierarchy_cluster_test_frustum_stack(real_rectangle3d const * bounds, s_frustum_test_input * input);
extern void collision_hierarchy_cluster_visibility_consume_header(bool force_visible, s_collision_hierarchy_element_header const * element, s_frustum_test_input * input);
extern long collision_hierarchy_cluster_test_frustum_stack_test_child(long super_node_index, long internal_node_index, long node_index, real_rectangle3d const * bounds, bool above, s_static_array<s_hierarchy_stack_element, k_collision_hiearchy_traversal_visibility_stack_size> & stack, long stack_count, s_bsp3d_kd_super_node const * super_node, s_frustum_test_input * input);
extern void collision_hierarchy_cluster_visibility_consume_fully_contained_node_recursive(long node_index, s_frustum_test_input * input);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISION_KD_HIERARCHY_COLLISION_INTERNAL_H__

