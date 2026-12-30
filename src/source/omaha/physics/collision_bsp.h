#pragma once
#ifndef __COLLISION_BSP_H__
#define __COLLISION_BSP_H__

#include "omaha\memory\static_arrays.h"
#include "omaha\physics\collision_bsp_definitions.h"
#include "omaha\physics\collision_bsp_references.h"

enum
{
    _collision_bsp_test_front_facing_surfaces_bit = 0,
    _collision_bsp_test_back_facing_surfaces_bit,
    _collision_bsp_test_ignore_two_sided_surfaces_bit,
    _collision_bsp_test_ignore_invisible_surfaces_bit,
    _collision_bsp_test_ignore_breakable_surfaces_bit,
    _collision_bsp_test_allow_early_out_bit,
    NUMBER_OF_COLLISION_BSP_TEST_FLAGS,
};

enum e_collision_bsp_test_sphere_flag
{
    _collision_bsp_test_sphere_early_out_bit = 0,
    _collision_bsp_test_sphere_test_leaves_bit,
    _collision_bsp_test_sphere_test_geometry_bit,
    k_collision_bsp_test_sphere_flag_count,
};
typedef c_flags<e_collision_bsp_test_sphere_flag, unsigned long, k_collision_bsp_test_sphere_flag_count> c_collision_bsp_test_sphere_flags;

enum
{
    k_maximum_super_nodes_per_test = 256,
};

union argb_color;
struct __vector4;
class c_collision_bsp_test_vector_full_result;
class c_collision_bsp_test_vector_full_attached_result;

struct collision_surface_test_line2d_result
{
    float enter_t;
    long enter_edge_index;
    long enter_surface_index;
    float exit_t;
    long exit_edge_index;
    long exit_surface_index;
};

struct s_breakable_surface_set;
struct s_collision_materials_extant_flags;

class c_collision_bsp_test_vector_result
{
public:
    void init(float maximum_t);
    void set_plane(plane3d const * new_plane) { plane = new_plane; }
    void set_leaf_index(long new_leaf_index) { leaf_index = new_leaf_index; }
    void set_surface_index(long new_surface_index) { surface_index = new_surface_index; }
    void set_plane_index(long new_plane_index) { plane_designator = new_plane_index; }
    void set_plane_negated(bool new_plane_negated) { flags = static_cast<unsigned char>(new_plane_negated); }
    void set_flags(long new_flags) { breakable_surface_index = static_cast<unsigned char>(new_flags); }
    void set_breakable_surface_index(long new_index) { breakable_surface_set_index = static_cast<unsigned char>(new_index); }
    void set_breakable_surface_set_index(long new_index) { unknown_17 = static_cast<unsigned char>(new_index); }
    void set_material_index(long new_material_index) { material_index = static_cast<short>(new_material_index); }
    void write_leaf(long new_leaf_index) { }
    long write_super_node(long super_node_index, long super_node_internal_index, long parent_reference_index, bool terminal) { return NONE; }
    bool test_point(real_point3d const * point, vector3d const * vector, __vector4 t_vector) const;

    float t;
    plane3d const * plane;
    long leaf_index;
    long surface_index;
    long plane_designator;
    unsigned char flags;
    unsigned char breakable_surface_index;
    unsigned char breakable_surface_set_index;
    unsigned char unknown_17;
    short material_index;
};

struct collision_bsp_test_pill_result
{
    float t;
    plane3d plane;
    long surface_index;
    short unknown_18;
    short material_index;
    long leaf_count;
    long leaf_indices[512];
    long unknown_820[2];
};

struct s_small_bsp_types
{
    typedef collision_bsp t_bsp;
    typedef collision_surface t_surface;
    typedef collision_edge t_edge;
    typedef collision_vertex t_vertex;
    typedef collision_leaf t_leaf;
    typedef bsp2d_reference t_bsp2d_reference;
    typedef s_small_bsp3d_types t_bsp3d_types;
    typedef s_small_bsp2d_types t_bsp2d_types;

    static collision_surface const * collision_bsp_get_surface(collision_bsp const * bsp, long surface_index);
    static collision_edge const * collision_bsp_get_edge(collision_bsp const * bsp, long edge_index);
    static collision_vertex const * collision_bsp_get_vertex(collision_bsp const * bsp, long vertex_index);
    static bsp3d_node const * collision_bsp_get_bsp3d_node(collision_bsp const * bsp, long node_index);
    static collision_leaf const * collision_bsp_get_leaf(collision_bsp const * bsp, long leaf_index);
    static plane3d const * collision_bsp_get_plane(collision_bsp const * bsp, long plane_index);
    static bsp2d_reference const * collision_bsp_get_bsp2d_reference(collision_bsp const * bsp, long reference_index);
    static bsp2d_node const * collision_bsp_get_bsp2d_node(collision_bsp const * bsp, long node_index);
};

struct s_large_bsp_types
{
    typedef large_collision_bsp t_bsp;
    typedef large_collision_surface t_surface;
    typedef large_collision_edge t_edge;
    typedef large_collision_vertex t_vertex;
    typedef large_collision_leaf t_leaf;
    typedef large_bsp2d_reference t_bsp2d_reference;
    typedef s_large_bsp3d_types t_bsp3d_types;
    typedef s_large_bsp2d_types t_bsp2d_types;

    static large_collision_surface const * collision_bsp_get_surface(large_collision_bsp const * bsp, long surface_index);
    static large_collision_edge const * collision_bsp_get_edge(large_collision_bsp const * bsp, long edge_index);
    static large_collision_vertex const * collision_bsp_get_vertex(large_collision_bsp const * bsp, long vertex_index);
    static large_bsp3d_node const * collision_bsp_get_bsp3d_node(large_collision_bsp const * bsp, long node_index);
    static large_collision_leaf const * collision_bsp_get_leaf(large_collision_bsp const * bsp, long leaf_index);
    static plane3d const * collision_bsp_get_plane(large_collision_bsp const * bsp, long plane_index);
    static large_bsp2d_reference const * collision_bsp_get_bsp2d_reference(large_collision_bsp const * bsp, long reference_index);
    static large_bsp2d_node const * collision_bsp_get_bsp2d_node(large_collision_bsp const * bsp, long node_index);
};

extern long collision_surface_polygon(collision_bsp const * bsp, long surface_index, real_point3d * points);
extern long collision_surface_polygon(large_collision_bsp const * bsp, long surface_index, real_point3d * points);
extern bool collision_bsp_test_sphere(c_collision_bsp_reference bsp, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_set, real_point3d const * center, float radius, collision_bsp_test_sphere_result * result);
extern bool collision_bsp_test_vector(unsigned long flags, c_collision_bsp_reference bsp, s_collision_materials_extant_flags const * materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_set, real_point3d const * point, vector3d const * vector, float maximum_t, c_collision_bsp_test_vector_result * result);
extern bool collision_bsp_test_pill(c_collision_bsp_reference bsp, real_point3d const * point, vector3d const * vector, float radius, float maximum_t, collision_bsp_test_pill_result * result);
extern void render_debug_collision_bsp(c_collision_bsp_reference bsp, real_matrix4x3 const * matrix, argb_color const * edge_color, argb_color const * surface_color, bool draw_normals, bool immediate);
extern long collision_surface_edge_count(class c_collision_bsp_reference bsp, long surface_index);

extern float collision_edge_length(c_collision_bsp_reference bsp, long edge_index);
extern float collision_surface_perimeter(c_collision_bsp_reference bsp, long surface_index);
extern float collision_surface_area(c_collision_bsp_reference bsp, long surface_index);
extern long collision_surface_polygon(c_collision_bsp_reference bsp, long surface_index, real_point3d * points);
extern real_point3d * collision_surface_project_point2d(c_collision_bsp_reference bsp, long surface_index, short projection_axis, bool projection_sign, real_point2d const * p2d, real_point3d * p3d);
extern bool collision_surface_test_point2d(c_collision_bsp_reference bsp, long surface_index, short projection_axis, bool projection_sign, real_point2d const * point);
extern bool collision_surface_find_closest_point2d(c_collision_bsp_reference bsp, long surface_index, long projection_axis, bool projection_sign, real_point2d const * point, real_point2d * result);
extern bool collision_surface_test_line2d(c_collision_bsp_reference bsp, long surface_index, long projection_axis, bool projection_sign, real_point2d const * point, vector2d const * vector, collision_surface_test_line2d_result * result);
extern bool collision_bsp_test_sphere(c_collision_bsp_reference bsp, c_collision_bsp_test_sphere_flags flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * center, float radius, collision_bsp_test_sphere_result * result);
extern bool collision_bsp_find_leaf_for_sphere(c_collision_bsp_reference bsp, real_point3d const * center, float radius, long * out_first_leaf_index);
extern bool collision_bsp_test_vector(unsigned long flags, c_collision_bsp_reference bsp, s_collision_materials_extant_flags const * collision_materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, c_collision_bsp_test_vector_full_result * result);
extern bool collision_bsp_test_super_node(unsigned long flags, c_collision_bsp_reference bsp, long super_node_index, long super_node_internal_index, s_collision_materials_extant_flags const * collision_materials_extant_flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_sets, real_point3d const * point, vector3d const * vector, float maximum_t, c_collision_bsp_test_vector_full_attached_result * result);
extern void render_debug_collision_vertex(c_collision_bsp_reference bsp, long vertex_index, real_matrix4x3 const * matrix, float size, argb_color const * color);
extern void render_debug_collision_edge(c_collision_bsp_reference bsp, long edge_index, real_matrix4x3 const * matrix, argb_color const * color);
extern void render_debug_collision_surface(c_collision_bsp_reference bsp, long surface_index, real_matrix4x3 const * matrix, argb_color const * line_color, argb_color const * fill_color, bool fill, bool draw_edges);

#endif // __COLLISION_BSP_H__
