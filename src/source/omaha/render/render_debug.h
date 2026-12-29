#pragma once
#ifndef __RENDER_DEBUG_H__
#define __RENDER_DEBUG_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_render_debug_duration_scoper
{
public:
    c_render_debug_duration_scoper(float duration);
    ~c_render_debug_duration_scoper(void);

private:
    float m_previous_duration;
};

class c_render_debug_line_drawer
{
public:
    c_render_debug_line_drawer(void);
    ~c_render_debug_line_drawer(void);
    void set_color(union argb_color const * color);
    void set_color(unsigned long color);
    void add_line_2d(union int16_point2d const * p0, union int16_point2d const * p1);
    void add_line_2d(union real_point2d const * p0, union real_point2d const * p1);
    void add_line_2d(union real_point2d const * p0, union real_point2d const * p1, unsigned long color0, unsigned long color1);
    void add_line_3d_unclipped(union real_point3d const * p0, union real_point3d const * p1);

private:
    unsigned long m_storage[2058];
};

/* ---------- prototypes */

extern void render_debug_string(char const * string);
extern void render_debug_string_force_simple_font(char const * string);
extern void render_debug_point(bool immediate, union real_point3d const * point, float scale, union argb_color const * color);
extern void render_debug_line2d(union real_point2d const * p0, union real_point2d const * p1, union argb_color const * color);
extern void render_debug_line(bool immediate, union real_point3d const * p0, union real_point3d const * p1, union argb_color const * color);
extern void render_debug_polygon_edges(union real_point3d const * points, short point_count, union argb_color const * color);
extern void render_debug_matrix(bool immediate, struct real_matrix4x3 const * matrix, float scale);
extern void render_debug_vector(bool immediate, union real_point3d const * point, union vector3d const * vector, float scale, union argb_color const * color);
extern void render_debug_circle(bool immediate, union real_point3d const * center, union vector3d const * normal, float radius, union argb_color const * color);
extern void render_debug_sphere(bool immediate, union real_point3d const * center, float radius, union argb_color const * color);
extern void render_debug_string_at_point(union real_point3d const * point, char const * string, union argb_color const * color);
extern void render_debug_convex_shape(bool immediate, struct plane3d const * planes, long plane_count, union real_point3d const * center, union argb_color const * color);
extern void render_debug_cylinder(bool immediate, union real_point3d const * base, union vector3d const * height, float radius, union argb_color const * color);
extern void render_debug_pill(bool immediate, union real_point3d const * base, union vector3d const * height, float radius, union argb_color const * color);
extern void render_debug_cone_outline(bool immediate, union real_point3d const * apex, union vector3d const * axis, float length, float angle, union argb_color const * color);
extern void render_debug_box_outline_oriented(bool immediate, union real_rectangle3d const * bounds, struct real_matrix4x3 const * matrix, union argb_color const * color);
extern void render_debug_screenspace_quad(bool immediate, union real_point2d const * points, unsigned long const * colors);

extern union argb_color const * render_debug_unique_color(long index, union argb_color * color);
extern void render_pretty_arrow(union real_point3d const * start, union real_point3d const * end, union vector3d const * up, float scale, float width, float head_scale, union argb_color const * color, bool immediate);

extern void render_debug_initialize(void);
extern void render_debug_dispose(void);

/* ---------- globals */

extern bool debug_render_freeze;

/* ---------- public code */

#endif // __RENDER_DEBUG_H__
