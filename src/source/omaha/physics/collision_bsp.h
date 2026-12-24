#pragma once
#ifndef __COLLISION_BSP_H__
#define __COLLISION_BSP_H__

#include "omaha\physics\collision_bsp_definitions.h"

struct s_small_bsp_types
{
    typedef collision_bsp t_bsp;
    typedef collision_surface t_surface;
    typedef collision_edge t_edge;
    typedef collision_vertex t_vertex;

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

    static large_collision_surface const * collision_bsp_get_surface(large_collision_bsp const * bsp, long surface_index);
    static large_collision_edge const * collision_bsp_get_edge(large_collision_bsp const * bsp, long edge_index);
    static large_collision_vertex const * collision_bsp_get_vertex(large_collision_bsp const * bsp, long vertex_index);
    static plane3d const * collision_bsp_get_plane(large_collision_bsp const * bsp, long plane_index);
};

extern long collision_surface_polygon(collision_bsp const * bsp, long surface_index, real_point3d * points);
extern long collision_surface_polygon(large_collision_bsp const * bsp, long surface_index, real_point3d * points);

#endif // __COLLISION_BSP_H__
