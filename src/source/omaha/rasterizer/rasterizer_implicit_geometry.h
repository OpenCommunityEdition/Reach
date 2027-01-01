#pragma once
#ifndef __RASTERIZER_IMPLICIT_GEOMETRY_H__
#define __RASTERIZER_IMPLICIT_GEOMETRY_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer_dynamic_geometry
{
public:
    static void implicit_geometry_initialize(void);
    static void implicit_geometry_dispose(void);
    static void implicit_geometry_notify_game_tick_begin(void);
    static void submit_implicit_cylinder_transparent(
        long render_method_index,
        argb_color const * color,
        real_matrix4x3 const * transform,
        float radius,
        float height_above,
        float height_below,
        long player_mask);
    static void submit_implicit_sphere_transparent(
        long render_method_index,
        argb_color const * color,
        real_matrix4x3 const * transform,
        float radius,
        long player_mask);
    static void submit_implicit_box_transparent(
        long render_method_index,
        argb_color const * color,
        real_matrix4x3 const * transform,
        float width,
        float length,
        float height_above,
        float height_below,
        long player_mask);
    static void implicit_geometry_submit(long player_index);
};

struct s_rasterizer_implicit_object
{
    enum
    {
        _implicit_type_cylinder = 0,
        _implicit_type_sphere,
        _implicit_type_box,
        k_implicit_type_count,
    };

    long type;
    long render_method_index;
    argb_color color;
    real_matrix4x3 transform;
    long player_mask;
    union
    {
        struct
        {
            float radius;
            float height_above;
            float height_below;
        } cylinder;
        struct
        {
            float radius;
        } sphere;
        struct
        {
            float width;
            float length;
            float height_above;
            float height_below;
        } box;
    };
};

struct s_rasterizer_implicit_vertex
{
    unsigned short position[3];
    unsigned short position_pad;
    unsigned short texcoord[2];
    unsigned long normal;
    unsigned long tangent;
};

struct s_rasterizer_implicit_geometry_globals
{
    long implicit_object_count;
    s_rasterizer_implicit_object implicit_objects[64];
    s_rasterizer_implicit_vertex circle_strip[256];
    s_rasterizer_implicit_vertex chamfer_strip[144];
    s_rasterizer_implicit_vertex box_quad[32];
};

/* ---------- prototypes */

extern void __tls_set_g_rasterizer_implicit_geometry_data_allocator(void * new_address);
extern real sine(real angle);

inline real_point3d * set_real_point3d(real_point3d * p, real x, real y, real z)
{
    p->x = x;
    p->y = y;
    p->z = z;
    return p;
}

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_IMPLICIT_GEOMETRY_H__

