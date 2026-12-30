#pragma once
#ifndef __COLLISION_BSP_INTERNAL_H__
#define __COLLISION_BSP_INTERNAL_H__

/* ---------- headers */

#include <xtl.h>
#include <xboxmath.h>

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\physics\collision_bsp.h"

/* ---------- constants */

enum e_collision_leaf_contents : unsigned char
{
    _collision_leaf_contents_unknown = 0,
    _collision_leaf_contents_empty,
    _collision_leaf_contents_two_sided,
    _collision_leaf_contents_solid,
};

/* ---------- definitions */

struct s_collision_materials_extant_flags
{
    unsigned long flags[16];
};

extern bool collision_materials_extant_flags_test(s_collision_materials_extant_flags const * flags, long material_index);

class c_collision_bsp_test_vector_full_result :
    public c_collision_bsp_test_vector_result
{
public:
    struct s_super_node_reference
    {
        short next_reference_index;
        short super_node_index;
        short node_index;
        short starting_leaf_index_index;
        short leaf_count;
        bool terminal;
    };

    void init(float maximum_t);
    long get_last_leaf_index(void) const;
    long get_first_leaf_index(void) const;
    void write_leaf(long new_leaf_index);
    long write_leaf(long new_leaf_index, long input_leaf_count);
    long write_super_node(long super_node_index, long super_node_internal_index, long parent_reference_index, bool terminal);

    s_static_array<short, k_maximum_super_nodes_per_test> leaf_cluster_indices;
    long super_node_count;
    long leaf_count;
    long last_leaf_index;
    s_static_array<long, k_maximum_leaves_per_test> leaf_indices;
    s_static_array<s_super_node_reference, k_maximum_super_nodes_per_test> super_nodes;
};

class c_collision_bsp_test_vector_full_attached_result :
    public c_collision_bsp_test_vector_full_result
{
public:
    c_collision_bsp_test_vector_full_attached_result(long bsp_index)
    {
        structure_bsp_index = bsp_index;
    }

    bool test_point(real_point3d const * point, vector3d const * vector, __vector4 t_vector) const;

    long structure_bsp_index;
};

struct s_small_collision_surface_view
{
    unsigned short plane_index;
    unsigned short first_edge_index;
    short material_index;
    short breakable_surface_index;
    short breakable_surface_set_index;
    unsigned char flags;
    unsigned char best_plane_calculation_vertex_index;
};

struct s_large_collision_surface_view
{
    long plane_index;
    long first_edge_index;
    short material_index;
    short breakable_surface_index;
    short breakable_surface_set_index;
    unsigned char flags;
    unsigned char best_plane_calculation_vertex_index;
};

struct s_small_lite_results_collision_bsp_types :
    public s_small_bsp_types
{
    typedef s_small_collision_surface_view t_surface_view;
    typedef c_collision_bsp_test_vector_result t_test_vector_result;
};

struct s_large_lite_results_collision_bsp_types :
    public s_large_bsp_types
{
    typedef s_large_collision_surface_view t_surface_view;
    typedef c_collision_bsp_test_vector_result t_test_vector_result;
};

struct s_small_full_results_collision_bsp_types :
    public s_small_bsp_types
{
    typedef s_small_collision_surface_view t_surface_view;
    typedef c_collision_bsp_test_vector_full_result t_test_vector_result;
};

struct s_large_full_results_collision_bsp_types :
    public s_large_bsp_types
{
    typedef s_large_collision_surface_view t_surface_view;
    typedef c_collision_bsp_test_vector_full_result t_test_vector_result;
};

struct s_small_full_attached_results_collision_bsp_types :
    public s_small_bsp_types
{
    typedef s_small_collision_surface_view t_surface_view;
    typedef c_collision_bsp_test_vector_full_attached_result t_test_vector_result;
};

struct s_large_full_attached_results_collision_bsp_types :
    public s_large_bsp_types
{
    typedef s_large_collision_surface_view t_surface_view;
    typedef c_collision_bsp_test_vector_full_attached_result t_test_vector_result;
};

template<typename t_bsp>
struct test_sphere_data
{
    c_collision_bsp_test_sphere_flags flags;
    t_bsp const * bsp;
    short breakable_surface_set_count;
    s_breakable_surface_set const * breakable_surface_sets;
    real_point3d const * center;
    float radius;
    collision_bsp_test_sphere_result * result;
    long stack_depth;
    long plane_stack[MAXIMUM_BSP3D_DEPTH];
    short projection_axis;
    bool projection_sign;
    real_point2d center2d;
};

template<typename t_bsp, typename t_result>
struct test_vector_data
{
    XMVECTOR point_vector;
    XMVECTOR point_components[3];
    XMVECTOR vector_vector;
    XMVECTOR vector_components[3];
    XMVECTOR inverse_vector_components[3];
    XMVECTOR result_t;
    XMVECTOR zero;
    real_point3d const * point;
    vector3d const * vector;
    unsigned long flags;
    t_bsp const * bsp;
    short breakable_surface_set_count;
    s_breakable_surface_set const * breakable_surface_sets;
    s_collision_materials_extant_flags const * collision_materials_extant_flags;
    t_result * result;
    long last_leaf_index;
    e_collision_leaf_contents last_contents;
    long last_plane_index;
};

template<typename t_bsp>
struct test_pill_data
{
    t_bsp const * bsp;
    real_point3d const * point;
    vector3d const * vector;
    float radius;
    collision_bsp_test_pill_result * result;
    long stack_depth;
    long plane_stack[MAXIMUM_BSP3D_DEPTH];
    short projection_axis;
    bool projection_sign;
    real_point2d p2d;
    vector2d v2d;
};

#define COLLISION_BSP_GET_BSP2D(bsp) (reinterpret_cast<typename t_bsp_types::t_bsp2d_types::t_bsp const *>(&(bsp)->bsp2d_nodes))
#define COLLISION_SURFACE_VIEW(surface) (reinterpret_cast<typename t_bsp_types::t_surface_view const *>(surface))

/* ---------- prototypes */

extern float plane3d_distance_to_point_safe(XMVECTOR plane, XMVECTOR point);
extern void sse_prefetch_L1(void const * address);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISION_BSP_INTERNAL_H__
