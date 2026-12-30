#pragma once
#ifndef __COLLISION_BSP_H__
#define __COLLISION_BSP_H__

#include "omaha\physics\collision_bsp_definitions.h"
#include "omaha\physics\collision_bsp_references.h"

union argb_color;
struct s_breakable_surface_set;
struct s_collision_materials_extant_flags;

class c_collision_bsp_test_vector_result
{
public:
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
    typedef s_small_bsp3d_types t_bsp3d_types;

    static collision_surface const * collision_bsp_get_surface(collision_bsp const * bsp, long surface_index);
    static collision_edge const * collision_bsp_get_edge(collision_bsp const * bsp, long edge_index);
    static collision_vertex const * collision_bsp_get_vertex(collision_bsp const * bsp, long vertex_index);
    static plane3d const * collision_bsp_get_plane(collision_bsp const * bsp, long plane_index);
};

struct s_large_bsp_types
{
    typedef large_collision_bsp t_bsp;
    typedef large_collision_surface t_surface;
    typedef large_collision_edge t_edge;
    typedef large_collision_vertex t_vertex;
    typedef s_large_bsp3d_types t_bsp3d_types;

    static large_collision_surface const * collision_bsp_get_surface(large_collision_bsp const * bsp, long surface_index);
    static large_collision_edge const * collision_bsp_get_edge(large_collision_bsp const * bsp, long edge_index);
    static large_collision_vertex const * collision_bsp_get_vertex(large_collision_bsp const * bsp, long vertex_index);
    static plane3d const * collision_bsp_get_plane(large_collision_bsp const * bsp, long plane_index);
};

extern long collision_surface_polygon(collision_bsp const * bsp, long surface_index, real_point3d * points);
extern long collision_surface_polygon(large_collision_bsp const * bsp, long surface_index, real_point3d * points);
extern bool collision_bsp_test_sphere(c_collision_bsp_reference bsp, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_set, real_point3d const * center, float radius, collision_bsp_test_sphere_result * result);
extern bool collision_bsp_test_vector(unsigned long flags, c_collision_bsp_reference bsp, s_collision_materials_extant_flags const * materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_set, real_point3d const * point, vector3d const * vector, float maximum_t, c_collision_bsp_test_vector_result * result);
extern bool collision_bsp_test_pill(c_collision_bsp_reference bsp, real_point3d const * point, vector3d const * vector, float radius, float maximum_t, collision_bsp_test_pill_result * result);
extern void render_debug_collision_bsp(c_collision_bsp_reference bsp, real_matrix4x3 const * matrix, argb_color const * edge_color, argb_color const * surface_color, bool draw_normals, bool immediate);
extern long collision_surface_edge_count(class c_collision_bsp_reference bsp, long surface_index);

#endif // __COLLISION_BSP_H__
