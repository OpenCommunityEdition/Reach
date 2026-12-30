#pragma once
#ifndef __RENDER_DEBUG_H__
#define __RENDER_DEBUG_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_render_debug_context
{
    _render_debug_context_game_tick = 0,
    _render_debug_context_render_frame = 1,
    k_render_debug_context_count = 2
};

enum e_render_debug_cache_entry_flag
{
    _render_debug_cache_entry_flag_fade_alpha = 0,
    k_render_debug_cache_entry_flag_count = 1
};


/* ---------- definitions */

class c_render_debug_duration_scoper
{
public:
    c_render_debug_duration_scoper(float duration);
    ~c_render_debug_duration_scoper(void);

private:
    float m_previous_duration;
};

class c_render_debug_cache_entry_flags_scoper
{
public:
    c_render_debug_cache_entry_flags_scoper(c_flags<e_render_debug_cache_entry_flag, unsigned char, k_render_debug_cache_entry_flag_count> flags);
    ~c_render_debug_cache_entry_flags_scoper(void);

private:
    c_flags<e_render_debug_cache_entry_flag, unsigned char, k_render_debug_cache_entry_flag_count> m_previous_flags;
};

class c_render_debug_line_drawer
{
public:
    struct s_internal_vertex
    {
        real_point3d position;
        unsigned long color;
    };
    enum e_line_type
    {
        _line_type_none = 0,
        _line_type_2d,
        _line_type_3d,
    };
    c_render_debug_line_drawer(void);
    ~c_render_debug_line_drawer(void);
    void set_color(union argb_color const * color);
    void set_color(unsigned long color);
    void add_line_2d(union int16_point2d const * p0, union int16_point2d const * p1, unsigned long color0, unsigned long color1);
    void add_line_2d(union int16_point2d const * p0, union int16_point2d const * p1);
    void add_line_2d(union real_point2d const * p0, union real_point2d const * p1);
    void add_line_2d(union real_point2d const * p0, union real_point2d const * p1, unsigned long color0, unsigned long color1);
    void add_line_3d(union real_point3d const * p0, union real_point3d const * p1);
    void add_line_3d_unclipped(union real_point3d const * p0, union real_point3d const * p1);

private:
    void flush(void);
    union
    {
    unsigned long m_storage[2058];
        struct
        {
            e_line_type m_line_type;
            argb_color m_color_argb;
            unsigned long m_color;
            s_internal_vertex m_internal_queue[512];
            long m_internal_queue_vertex_count;
            float m_oo_screen_width;
            float m_oo_screen_height;
            bool m_enable_zbuffer;
        };
    };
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
extern bool render_debug_initialized(void);
extern void render_debug_begin(void);
extern void render_debug_end(bool render_game_tick_cache);
extern void render_debug_update(void);
extern void render_debug_process_deferred_events(void);
extern void render_debug_game_tick(void);
extern bool render_debug_active(void);
extern void render_debug_group_begin(union real_point3d const * centroid);
extern void render_debug_group_end(void);
extern void render_debug_notify_game_tick_begin(void);
extern void render_debug_notify_game_tick_end(void);
extern union argb_color const * render_debug_random_color(union argb_color * color);
extern union rgb_color const * render_debug_palette_color(long index, union rgb_color * color);
extern void render_debug_text_using_simple_font(bool use_simple_font);
extern void render_debug_point2d(bool immediate, struct plane3d const * plane, short projection_axis, bool projection_sign, union real_point2d const * point, float size, union argb_color const * color, float offset);
extern void render_debug_line2d(bool immediate, struct plane3d const * plane, short projection_axis, bool projection_sign, union real_point2d const * p0, union real_point2d const * p1, union argb_color const * color, float offset);
extern void render_debug_vector2d(bool immediate, struct plane3d const * plane, short projection_axis, bool projection_sign, union real_point2d const * point, union vector2d const * vector, float size, union argb_color const * color, float offset);
extern void render_debug_circle(bool immediate, struct plane3d const * plane, short projection_axis, bool projection_sign, union real_point2d const * center, float radius, union argb_color const * color, float offset);
extern void render_debug_ellipse(bool immediate, union real_point3d const * center, union vector3d const * normal, union vector3d const * forward, float major_radius, float minor_radius, union argb_color const * color);
extern void render_debug_polygon_regular(bool immediate, union real_point3d const * center, long point_count, union vector3d const * normal, float radius, union argb_color const * color);
extern void render_debug_line_shaded(bool immediate, union real_point3d const * point0, union real_point3d const * point1, union argb_color const * color0, union argb_color const * color1);
extern void render_debug_line2d_shaded(union real_point2d const * point0, union real_point2d const * point1, union argb_color const * color0, union argb_color const * color1);
extern void render_debug_line_unclipped(bool immediate, union real_point3d const * point0, union real_point3d const * point1, union argb_color const * color);
extern void render_debug_line_non_occluded(bool immediate, union real_point3d const * point0, union real_point3d const * point1, union argb_color const * color);
extern void render_debug_tick(bool immediate, union real_point3d const * point, union vector3d const * tick_vector, float tick_size, union argb_color const * color);
extern void render_debug_line_offset(bool immediate, union real_point3d const * p0, union real_point3d const * p1, union argb_color const * color, float offset);
extern void render_debug_vectors(bool immediate, union real_point3d const * position, union vector3d const * forward, union vector3d const * up, float size);
extern void render_debug_quaternion(bool immediate, union real_point3d const * position, struct real32_quaternion const * rotation, float size);
extern void render_debug_matrix3x3(bool immediate, struct matrix3x3 const * matrix, union real_point3d const * position, float size);
extern void render_debug_triangle(bool immediate, union real_point3d const * point0, union real_point3d const * point1, union real_point3d const * point2, union argb_color const * color);
extern void render_debug_triangle_outline(bool immediate, union real_point3d const * point0, union real_point3d const * point1, union real_point3d const * point2, union argb_color const * color);
extern void render_debug_quadrilateral(bool immediate, union real_point3d const * point0, union real_point3d const * point1, union real_point3d const * point2, union real_point3d const * point3, union argb_color const * color);
extern void render_debug_sphere_filled(bool immediate, union real_point3d const * center, float radius, union argb_color const * color);
extern void render_debug_beveled_cylinder(bool immediate, union real_point3d const * base, union vector3d const * height, float radius, float bevel_size, union argb_color const * color);
extern void render_debug_pill_filled(bool immediate, union real_point3d const * base, union vector3d const * height, float radius, union argb_color const * color);
extern void render_debug_box2d_outline(bool immediate, union real_rectangle2d const * bounds, union argb_color const * color);
extern void render_debug_box(bool immediate, union real_rectangle3d const * bounds, union argb_color const * color);
extern void render_debug_box_oriented(bool immediate, union real_rectangle3d const * bounds, struct real_matrix4x3 const * matrix, union argb_color const * color);
extern void render_debug_box_outline(bool immediate, union real_rectangle3d const * bounds, union argb_color const * color);
extern void render_debug_box_outline_unclipped(bool immediate, union real_rectangle3d const * bounds, union argb_color const * color);
extern void render_debug_polygon(union real_point3d const * points, short point_count, union argb_color const * color);
extern void render_debug_line_strip(union real_point3d const * p0, union real_point3d const * p1, short point_count, union argb_color const * color0, union argb_color const * color1, bool closed);
extern void render_debug_concave_polygon(union real_point3d const * points, short point_count, union argb_color const * color, union vector3d const * normal);
extern void render_arrow_from_points(union real_point3d const * start, union real_point3d const * end, union argb_color const * color, bool immediate);
extern void render_arrow(union real_point3d const * start, union vector3d const * direction, float length, union argb_color const * color, bool immediate);
extern void render_2D_arrow(union real_point3d const * start, union real_point3d const * end, union vector3d const * up, float width, float head_scale, union argb_color const * color, bool immediate);
extern void render_debug_k_graph(union real_point3d const * points, short point_count, union argb_color const * color);
extern void render_debug_cone_filled(bool immediate, union real_point3d const * apex, union vector3d const * axis, float length, float angle, bool draw_cap, union argb_color const * color);
extern void render_debug_cone_build_points(union real_point3d const * apex, union vector3d const * axis, float length, float angle, union real_point3d * base_center, union real_point3d * circle_points, long segment_count);
extern void render_debug_build_circle_points3d(union real_point3d const * center, union vector3d const * normal, float radius, union real_point3d * points, long point_count);
extern void render_debug_cone_outline_from_points(bool immediate, union real_point3d const * apex, union real_point3d const * circle_points, long segment_count, union argb_color const * color);
extern void render_debug_snowcone_outline(bool immediate, union real_point3d const * apex, union vector3d const * axis, float length, float angle, union argb_color const * color);
extern void render_debug_string_with_tabs(char const * string, short tab_stop_count, short const * tab_stops);
extern void render_debug_string_at_point_force_simple_font(union real_point3d const * point, char const * string, union argb_color const * color);
extern void render_debug_string_at_point_with_perspective(union real_point3d const * point, char const * string, union argb_color const * color, float perspective_scale);
extern void render_debug_string_at_point_with_perspective_force_simple_font(union real_point3d const * point, char const * string, union argb_color const * color, float perspective_scale);
extern bool render_debug_allowed_in_current_thread(void);
extern void render_debug_dispose(void);

/* ---------- globals */

extern bool debug_render_freeze;

/* ---------- public code */


#include "foundation\baselib\multithreading\primitives\synchronized_list_windows.h"

enum e_render_debug_cache_entry_type
{
    _cache_entry_type_circle = 0,
    _cache_entry_type_point,
    _cache_entry_type_line,
    _cache_entry_type_line2d,
    _cache_entry_type_sphere,
    _cache_entry_type_sphere_filled,
    _cache_entry_type_cylinder,
    _cache_entry_type_pill,
    _cache_entry_type_pill_filled,
    _cache_entry_type_box,
    _cache_entry_type_box_outline,
    _cache_entry_type_triangle,
    _cache_entry_type_string,
    _cache_entry_type_string_at_point,
    _cache_entry_type_box2d_outline,
    _cache_entry_type_screenspace_quad,
    NUMBER_OF_CACHE_ENTRY_TYPES
};

enum e_render_debug_cache_layer
{
    _cache_layer_opaque = 0,
    _cache_layer_transparent,
    k_cache_layer_count
};

enum
{
    QUARTER_CIRCLE_DIVISIONS = 4,
    HALF_CIRCLE_DIVISIONS = 8,
    THREE_QUARTER_CIRCLE_DIVISIONS = 12,
    CIRCLE_DIVISIONS = 16,
    MAXIMUM_RENDER_DEBUG_GROUP_LEVELS = 2,
    MAXIMUM_CACHE_STRING_LENGTH = 12287,
    MAXIMUM_DEBUG_CACHE_COUNT = 7710,
    k_maximum_number_of_tab_stops = 16,
};

struct s_cache_entry
{
    s_cache_entry(void) : context(), flags() {}

    unsigned char type;
    unsigned char layer;
    c_enum<e_render_debug_context, unsigned char, _render_debug_context_game_tick, k_render_debug_context_count> context;
    c_flags<e_render_debug_cache_entry_flag, unsigned char, k_render_debug_cache_entry_flag_count> flags;
    float sort_key;
    float remaining_time;
    union
    {
        struct
        {
            plane3d plane;
            short projection_axis;
            bool projection_sign;
            real_point2d center;
            float radius;
            argb_color color;
            float offset;
        } circle;
        struct
        {
            real_point3d point;
            float size;
            argb_color color;
        } point;
        struct
        {
            real_point3d point0;
            real_point3d point1;
            argb_color color0;
            argb_color color1;
        } line;
        struct
        {
            real_point2d point0;
            real_point2d point1;
            argb_color color0;
            argb_color color1;
        } line2d;
        struct
        {
            real_point3d center;
            float radius;
            argb_color color;
        } sphere;
        struct
        {
            real_point3d base;
            vector3d height;
            float radius;
            float bevel_size;
            argb_color color;
        } cylinder;
        struct
        {
            real_point3d base;
            vector3d height;
            float radius;
            argb_color color;
        } pill;
        struct
        {
            real_rectangle3d bounds;
            argb_color color;
        } box;
        struct
        {
            real_point3d point0;
            real_point3d point1;
            real_point3d point2;
            argb_color color;
        } triangle;
        struct
        {
            long string_index;
            short tab_stops[k_maximum_number_of_tab_stops];
            short tab_stop_count;
            bool force_simple_font;
        } string;
        struct
        {
            long string_index;
            real_point3d point;
            argb_color color;
            float perspective_scale;
            bool force_simple_font;
        } string_at_point;
        struct
        {
            real_rectangle2d bounds;
            argb_color color;
        } box2d_outline;
        struct
        {
            real_point2d points[4];
            unsigned long colors[4];
        } screenspace_quad;
    };
};

struct s_render_debug_deferred_entry_event : public s_synchronized_list_entry
{
    s_render_debug_deferred_entry_event(void) : entry() {}

    s_cache_entry entry;
    char string[128];
    unsigned long pad_C8[2];
};

struct s_render_debug_globals
{
    bool active;
    bool drawing_cached_geometry;
    bool use_simple_font_text_rendering;
    unsigned char pad_03;
    float group_key;
    long group_ids[MAXIMUM_RENDER_DEBUG_GROUP_LEVELS];
    long group_level;
    short cache_count;
    bool inside_game_tick;
    unsigned char pad_17;
    s_cache_entry cache_entries[MAXIMUM_DEBUG_CACHE_COUNT];
    char cache_string[MAXIMUM_CACHE_STRING_LENGTH + 1];
    short cache_string_length;
    unsigned char pad_83012[2];
    unsigned long last_update_time;
    float current_duration;
    c_flags<e_render_debug_cache_entry_flag, unsigned char, k_render_debug_cache_entry_flag_count> current_flags;
    unsigned char pad_8301D[3];
};

#endif // __RENDER_DEBUG_H__
