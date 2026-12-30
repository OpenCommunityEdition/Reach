/* ---------- headers */

#include "omaha\render\render_debug.h"
#include "omaha\cseries\cseries.h"

#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\threadlib\multithreading\datatypes\lockfree_event_queue.h"
#include "foundation\threadlib\multithreading\profiler\mt_profiler_context.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game_time.h"
#include "omaha\interface\interface.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\math\color_math.h"
#include "omaha\math\ear_triangulation.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\math\triangulation.h"
#include "omaha\multithreading\threads.h"
#include "omaha\physics\collisions.h"
#include "omaha\rasterizer\rasterizer_dynamic_geometry.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_debug_auto_graph.h"
#include "omaha\render\render_visibility.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\scenario\scenario.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"

inline real_point2d * set_real_point2d(real_point2d * p, float x, float y)
{
    p->x = x;
    p->y = y;
    return p;
}

inline real_point2d * point_from_line2d(real_point2d const * p, vector2d const * v, float t, real_point2d * result)
{
    result->x = p->x + v->i * t;
    result->y = p->y + v->j * t;
    return result;
}

inline real_point2d * midpoint2d(real_point2d const * p0, real_point2d const * p1, real_point2d * result)
{
    result->x = 0.5f * (p0->x + p1->x);
    result->y = 0.5f * (p0->y + p1->y);
    return result;
}

inline real_point3d * project_point2d(real_point2d const * p2d, plane3d const * plane, short projection, bool sign, real_point3d * p3d)
{
    short x_axis = global_projection3d_mappings[projection][sign][0];
    short y_axis = global_projection3d_mappings[projection][sign][1];
    if (!(projection>=0 && projection<=2) && !assert_handle("projection>=_x && projection<=_z", "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\math\\real_math.inl", 551)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
    p3d->n[x_axis] = p2d->x;
    p3d->n[y_axis] = p2d->y;
    float d;
    if (realcmp(plane->n.n[projection], 0.0f))
    {
        d = 0.0f;
    }
    else
    {
        d = (plane->d - plane->n.n[x_axis] * p2d->x - plane->n.n[y_axis] * p2d->y) / plane->n.n[projection];
    }
    p3d->n[projection] = d;
    return p3d;
}

inline real_point3d * midpoint3d(real_point3d const * p0, real_point3d const * p1, real_point3d * result)
{
    result->x = 0.5f * (p0->x + p1->x);
    result->y = 0.5f * (p0->y + p1->y);
    result->z = 0.5f * (p0->z + p1->z);
    return result;
}

inline float plane3d_distance_to_point(plane3d const * plane, real_point3d const * point)
{
    return point->x * plane->n.i + point->y * plane->n.j + point->z * plane->n.k - plane->d;
}

inline real_point3d * rectangle3d_center(real_rectangle3d const * bounds, real_point3d * center)
{
    center->x = 0.5f * (bounds->x0 + bounds->x1);
    center->y = 0.5f * (bounds->y0 + bounds->y1);
    center->z = 0.5f * (bounds->z0 + bounds->z1);
    return center;
}

#define assert_valid_real_argb_color(LINE, COLOR) \
    vassert_tag_debug_untracked_jul_11_2011(LINE, valid_real_argb_color(COLOR), c_string_builder("%s: assert_valid_real_argb_color(%f, %f, %f, %f)", #COLOR, (COLOR)->alpha, (COLOR)->red, (COLOR)->green, (COLOR)->blue))

#define assert_valid_real_matrix4x3(LINE, M) \
    do { \
        if (!valid_real_matrix4x3(M)) \
        { \
            char const * _name = #M; \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_real((M)->scale), c_string_builder("%s had a bad scale %f", _name, (M)->scale)); \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_real_normal3d(&(M)->forward), c_string_builder("%s had a bad forward (%f,%f,%f)", _name, (M)->forward.i, (M)->forward.j, (M)->forward.k)); \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_real_normal3d(&(M)->left), c_string_builder("%s had a bad left (%f,%f,%f)", _name, (M)->left.i, (M)->left.j, (M)->left.k)); \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_real_normal3d(&(M)->up), c_string_builder("%s had a bad up (%f,%f,%f)", _name, (M)->up.i, (M)->up.j, (M)->up.k)); \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_real_point3d(&(M)->position), c_string_builder("%s had a bad position (%f,%f,%f)", _name, (M)->position.x, (M)->position.y, (M)->position.z)); \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_realcmp(dot_product3d(&(M)->forward, &(M)->left), 0.0f), c_string_builder("%s had a forward (%f,%f,%f) not perpendicular to left (%f,%f,%f)", _name, (M)->forward.i, (M)->forward.j, (M)->forward.k, (M)->left.i, (M)->left.j, (M)->left.k)); \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_realcmp(dot_product3d(&(M)->up, &(M)->left), 0.0f), c_string_builder("%s had a up (%f,%f,%f) not perpendicular to left (%f,%f,%f)", _name, (M)->up.i, (M)->up.j, (M)->up.k, (M)->left.i, (M)->left.j, (M)->left.k)); \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_realcmp(dot_product3d(&(M)->forward, &(M)->up), 0.0f), c_string_builder("%s had a forward (%f,%f,%f) not perpendicular to up (%f,%f,%f)", _name, (M)->forward.i, (M)->forward.j, (M)->forward.k, (M)->up.i, (M)->up.j, (M)->up.k)); \
            vassert_tag_debug_untracked_jul_11_2011(LINE, valid_real_matrix4x3(M), c_string_builder("%s: assert_valid_real_matrix4x3", _name)); \
        } \
    } while (0)

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_debug.cpp"

/* ---------- constants */

enum
{
    _rasterizer_debug_line = 0,
    _rasterizer_debug_triangle = 1,
    _rasterizer_debug_string = 2,
    _rasterizer_debug_line2d = 3,
};

enum
{
    global_render_debug_color_count = 18,
    k_render_debug_palette_color_count = 16,
    k_maximum_points_per_concave_polygon = 32,
};

static argb_color const global_render_debug_colors[global_render_debug_color_count] =
{
    { 1.0f, 1.0f, 0.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 0.5f, 0.0f },
    { 1.0f, 0.0f, 1.0f, 0.5f },
    { 1.0f, 0.5f, 0.0f, 1.0f },
    { 1.0f, 1.0f, 0.0f, 0.5f },
    { 1.0f, 0.5f, 1.0f, 0.0f },
    { 1.0f, 0.0f, 0.5f, 1.0f },
    { 1.0f, 0.5f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.5f, 0.0f },
    { 1.0f, 0.0f, 0.0f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 0.5f },
    { 1.0f, 1.0f, 0.5f, 1.0f },
    { 1.0f, 0.5f, 1.0f, 1.0f },
    { 1.0f, 0.5f, 0.5f, 0.0f },
    { 1.0f, 0.0f, 0.5f, 0.5f },
    { 1.0f, 0.5f, 0.0f, 0.5f },
    { 1.0f, 1.0f, 1.0f, 1.0f },
};

static rgb_color const k_render_debug_palette_colors[k_render_debug_palette_color_count] =
{
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
    { 1.0f, 1.0f, 0.0f },
    { 1.0f, 0.0f, 1.0f },
    { 0.0f, 1.0f, 1.0f },
    { 1.0f, 0.5f, 0.0f },
    { 0.0f, 1.0f, 0.5f },
    { 0.5f, 0.0f, 1.0f },
    { 1.0f, 1.0f, 0.5f },
    { 1.0f, 0.5f, 1.0f },
    { 0.5f, 1.0f, 1.0f },
    { 1.0f, 0.25f, 0.5f },
    { 0.5f, 1.0f, 0.25f },
    { 0.25f, 0.5f, 1.0f },
    { 1.0f, 0.25f, 0.75f },
};

/* ---------- prototypes */

extern unsigned long system_milliseconds(void);
extern void random_seed_debug(unsigned long * seed, char const * type, char const * purpose, char const * file, unsigned long line);
extern long rectangle3d_build_faces(real_rectangle3d const * bounds, long max_faces, real_point3d faces[][4]);
extern long rectangle3d_build_edges(real_rectangle3d const * bounds, long max_edges, real_point3d edges[][2]);
extern bool line_from_planes3d(plane3d const * p0, plane3d const * p1, real_point3d * point, vector3d * direction);
extern vector2d interface_get_aspect_ratio_scaling(void);
extern void interface_scale_rectangle2d_for_xenon_scaler(short_rectangle2d * bounds, vector2d const * scale);
extern void game_tag_defense_push(bool enabled);
extern void game_tag_defense_pop(void);
extern void __tls_set_g_render_debug_globals_allocator(void * new_address);
extern void rasterizer_debug_line(real_point3d const * p0, real_point3d const * p1, argb_color const * color0, argb_color const * color1);
extern void rasterizer_debug_line2d(real_point2d const * p0, real_point2d const * p1, argb_color const * color0, argb_color const * color1);
extern void rasterizer_debug_triangle(real_point3d const * point0, real_point3d const * point1, real_point3d const * point2, argb_color const * color);
extern void rasterizer_debug_quad_screenspace(real_point2d const * points, unsigned long const * colors);
extern void render_debug_spray(void (* collision_proc)(collision_result *, void *), s_collision_test_flags collision_flags, long x_count, long y_count, void * context);

static s_render_debug_globals * get_render_debug_globals(void);
static void render_debug_refresh_all_string_references(void);
static void render_debug_refresh_string_references(s_cache_entry * entry);
static void render_debug_age_and_clear_expired_cache_entries(c_enum<e_render_debug_context, unsigned char, _render_debug_context_game_tick, k_render_debug_context_count> context, float dt);
static void render_debug_age_cache_entry(s_cache_entry * entry, float dt);
static void render_debug_cache_sort(void);
static bool render_debug_cache_sort_function(void const * p0, void const * p1, void const * user_data);
static void render_debug_cache_draw(bool render_game_tick_cache);
static void render_debug_string_immediate(bool force_simple_font, short const * tab_stops, short tab_stop_count, char const * string);
static void render_debug_string_at_point_immediate(real_point3d const * point, char const * string, argb_color const * color, float perspective_scale, bool force_simple_font);
static bool render_debug_draw_immediately(argb_color const * color);
static bool render_debug_cache_currently_drawing(void);
static s_cache_entry * render_debug_allocate_cache_entry(void);
static void render_debug_add_cache_entry(short type, ...);
static void render_debug_free_last_cache_entry(s_cache_entry * entry_to_free);
static void render_debug_update_cache_entry_main_thread(s_cache_entry * entry);
static long render_debug_add_cache_string(char const * string);
static void render_debug_build_circle_points(float radius, real_point2d * points, long total_point_count);
static void render_debug_build_ellipse_points(float major_radius, float minor_radius, real_point2d * points, long total_point_count);
static void render_debug_build_pill_points(real_point3d const * base, vector3d const * height, float bottom_radius, float top_radius, real_point3d * xy_top_points, real_point3d * xy_bottom_points, real_point3d * yz_top_points, real_point3d * yz_bottom_points, real_point3d * zx_top_points, real_point3d * zx_bottom_points);
static float build_height_matrix(real_point3d const * base, vector3d const * height, real_matrix4x3 * matrix);

/* ---------- globals */

long type_list[NUMBER_OF_CACHE_ENTRY_TYPES] =
{
    _rasterizer_debug_line,     // circle
    _rasterizer_debug_line,     // point
    _rasterizer_debug_line,     // line
    _rasterizer_debug_line2d,   // line2d
    _rasterizer_debug_line,     // sphere
    _rasterizer_debug_line,     // sphere_filled
    _rasterizer_debug_line,     // cylinder
    _rasterizer_debug_line,     // pill
    _rasterizer_debug_line,     // pill_filled
    _rasterizer_debug_triangle, // box
    _rasterizer_debug_line,     // box_outline
    _rasterizer_debug_triangle, // triangle
    _rasterizer_debug_string,   // string
    _rasterizer_debug_string,   // string_at_point
    _rasterizer_debug_line,     // box2d_outline
    _rasterizer_debug_triangle, // screenspace_quad
};

bool g_render_debug_pause_aging;
t_restricted_allocation_manager<k_global_shared_data_region, 0, 0, &__tls_set_g_render_debug_globals_allocator> g_render_debug_globals_allocator;
__declspec(thread) s_render_debug_globals * g_render_debug_globals;
static t_event_queue<s_render_debug_deferred_entry_event, 128> g_render_debug_deferred_entries;

/* ---------- public code */

void __tls_set_g_render_debug_globals_allocator(void * new_address)
{
    g_render_debug_globals = static_cast<s_render_debug_globals *>(new_address);
}

void rasterizer_debug_line(real_point3d const * p0, real_point3d const * p1, argb_color const * color0, argb_color const * color1)
{
    assert_tag_debug_untracked_jul_11_2011(385, p0 && p1 && color0);

    argb_color use_color0 = *color0;
    argb_color use_color1 = *color1;

    for (long channel_index = 0; channel_index < NUMBEROF(use_color0.rgb.n); channel_index++)
    {
        use_color0.n[channel_index] = SQR(use_color0.n[channel_index]);
        use_color1.n[channel_index] = SQR(use_color1.n[channel_index]);
    }

    unsigned long color320 = real_argb_color_to_pixel32(&use_color0);
    unsigned long color321 = real_argb_color_to_pixel32(&use_color1);
    c_rasterizer_dynamic_geometry::draw_debug_line(*p0, *p1, color320, color321);
}

void rasterizer_debug_line2d(real_point2d const * p0, real_point2d const * p1, argb_color const * color0, argb_color const * color1)
{
    assert_tag_debug_untracked_jul_11_2011(416, p0 && p1 && color0);

    real_point3d one;
    real_point3d two;
    set_real_point3d(&one, p0->x, p0->y, 0.0f);
    set_real_point3d(&two, p1->x, p1->y, 0.0f);

    argb_color use_color0 = *color0;
    argb_color use_color1 = *color1;

    unsigned long color320 = real_argb_color_to_pixel32(&use_color0);
    unsigned long color321 = real_argb_color_to_pixel32(&use_color1);
    c_rasterizer_dynamic_geometry::draw_debug_line2d(one, two, color320, color321);
}

void rasterizer_debug_triangle(real_point3d const * point0, real_point3d const * point1, real_point3d const * point2, argb_color const * color)
{
    rasterizer_vertex_debug vertices[3];
    unsigned long color32 = real_argb_color_to_pixel32(color);

    vertices[0].position = *point0;
    vertices[1].position = *point1;
    vertices[2].position = *point2;
    vertices[0].color = color32;
    vertices[1].color = color32;
    vertices[2].color = color32;

    c_rasterizer_dynamic_geometry::draw_debug_polygon(vertices, 1, _primitive_type_triangle_fan);
}

void rasterizer_debug_quad_screenspace(real_point2d const * points, unsigned long const * colors)
{
    short_rectangle2d viewport = *c_rasterizer_states::get_last_viewport();
    float inv_height;
    float inv_width = 1.0f / static_cast<float>(viewport.x1 - viewport.x0);
    inv_height = 1.0f / static_cast<float>(viewport.y1 - viewport.y0);
    rasterizer_vertex_debug vertices[4];

    for (long i = 0; i < NUMBEROF(vertices); i++)
    {
        vertices[i].position.x = points[i].x;
        vertices[i].position.y = points[i].y;
        vertices[i].position.x = (vertices[i].position.x * inv_width) * 2.0f - 1.0f - (2.0f * static_cast<float>(viewport.x0)) * inv_width;
        vertices[i].position.y = -((vertices[i].position.y * inv_height) * 2.0f - 1.0f) + (2.0f * static_cast<float>(viewport.y0)) * inv_height;
        vertices[i].position.z = 0.0f;
        vertices[i].color = colors[i];
    }

    c_rasterizer_dynamic_geometry::draw_debug_polygon2d(vertices, 2, _primitive_type_triangle_fan);
}

void render_debug_initialize(void)
{
    g_render_debug_globals = static_cast<s_render_debug_globals *>(g_render_debug_globals_allocator.reserve_memory("render_debug", "global", sizeof(s_render_debug_globals), 0));
    memset(g_render_debug_globals, 0, sizeof(s_render_debug_globals));
    render_debug_auto_graph_initialize();
    g_render_debug_deferred_entries.initialize();
}

void render_debug_dispose(void)
{
    g_render_debug_deferred_entries.dispose();
    render_debug_auto_graph_dispose();
}

bool render_debug_initialized(void)
{
    return g_render_debug_globals != NULL;
}

void render_debug_begin(void)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    assert_tag_debug_untracked_jul_11_2011(525, !render_debug_globals->active);

    render_debug_globals->active = true;

    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_debug_geometry);
    c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_trilinear);
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    c_rasterizer_states::set_color_write_enable(0, 7);
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
}

static s_render_debug_globals * get_render_debug_globals(void)
{
    assert_tag_debug_untracked_jul_11_2011(332, g_render_debug_globals);
    return g_render_debug_globals;
}

void render_debug_end(bool render_game_tick_cache)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    assert_tag_debug_untracked_jul_11_2011(542, render_debug_globals->active);

    if (render_game_tick_cache)
    {
        render_debug_auto_graph_draw();
    }

    render_debug_cache_sort();

    if (scenario_try_and_get_game_globals() != NULL)
    {
        render_debug_cache_draw(render_game_tick_cache);
    }

    render_debug_globals->active = false;
}

void render_debug_update(void)
{
    c_game_tag_defense_push_scope tag_defense(true);
    static unsigned short profiler_index = profiler_get_index("render", "debug", static_cast<e_mt_color>(6));
    c_mtp_profiler_context profiler(profiler_index);

    float delta_time;
    s_render_debug_globals * render_debug_globals;
    render_debug_globals = get_render_debug_globals();
    delta_time = static_cast<float>(system_milliseconds() - render_debug_globals->last_update_time) / 1000.0f;
    delta_time = real_pin(delta_time, 0.0f, 1.0f);

    render_debug_age_and_clear_expired_cache_entries(_render_debug_context_render_frame, delta_time);
    render_debug_refresh_all_string_references();
    render_debug_auto_graph_update(delta_time);
    render_debug_globals->last_update_time = system_milliseconds();
}

c_game_tag_defense_push_scope::c_game_tag_defense_push_scope(bool enabled)
{
    game_tag_defense_push(enabled);
}

c_game_tag_defense_push_scope::~c_game_tag_defense_push_scope(void)
{
    game_tag_defense_pop();
}

void game_tag_defense_push(bool enabled)
{
    (void)enabled;
}

void game_tag_defense_pop(void)
{
}

void render_debug_process_deferred_events(void)
{
    for (s_render_debug_deferred_entry_event * event = g_render_debug_deferred_entries.acquire_event_chain(_event_queue_chain_order_lifo);
         event != NULL;
         event = g_render_debug_deferred_entries.release_chain_top_event(event))
    {
        s_cache_entry * entry = render_debug_allocate_cache_entry();
        if (entry != NULL)
        {
            *entry = event->entry;
            render_debug_update_cache_entry_main_thread(entry);
            switch (entry->type)
            {
            case _cache_entry_type_string:
                entry->string.string_index = render_debug_add_cache_string(event->string);
                break;
            case _cache_entry_type_string_at_point:
                entry->string_at_point.string_index = render_debug_add_cache_string(event->string);
                break;
            default:
                break;
            }
        }
    }
}

void render_debug_game_tick(void)
{
    static unsigned short profiler_index = profiler_get_index("debug", "dbg_tick", static_cast<e_mt_color>(0));
    c_mtp_profiler_context profiler(profiler_index);

    render_debug_age_and_clear_expired_cache_entries(_render_debug_context_game_tick, game_tick_length());
    render_debug_auto_graph_game_tick();
}

bool render_debug_active(void)
{
    s_render_debug_globals const * render_debug_globals = get_render_debug_globals();
    return render_debug_globals->active;
}

void render_debug_group_begin(real_point3d const * centroid)
{
    real_matrix4x3 camera;
    c_view_stack::top()->get_matrix(&camera);

    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    assert_tag_debug_untracked_jul_11_2011(646, render_debug_globals->group_level<MAXIMUM_RENDER_DEBUG_GROUP_LEVELS);

    vector3d v;
    vector_from_points3d(&camera.position, centroid, &v);

    if (render_debug_globals->group_level == 0)
    {
        render_debug_globals->group_key = MAX(0.0f, dot_product3d(&camera.forward, &v));
    }

    assert_tag_debug_untracked_jul_11_2011(657, VALID_INDEX(render_debug_globals->group_level, NUMBEROF(render_debug_globals->group_ids)));

    render_debug_globals->group_ids[render_debug_globals->group_level]++;
    render_debug_globals->group_level++;
}

void render_debug_group_end(void)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    assert_tag_debug_untracked_jul_11_2011(668, render_debug_globals->group_level>0);
    render_debug_globals->group_level--;
}

void render_debug_notify_game_tick_begin(void)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    assert_tag_debug_untracked_jul_11_2011(679, !render_debug_globals->inside_game_tick);
    render_debug_globals->inside_game_tick = true;
}

void render_debug_notify_game_tick_end(void)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    assert_tag_debug_untracked_jul_11_2011(689, render_debug_globals->inside_game_tick);
    render_debug_globals->inside_game_tick = false;
}

argb_color const * render_debug_random_color(argb_color * color)
{
    return render_debug_unique_color(_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 698), color);
}

unsigned short _random(unsigned long * seed, char const * purpose, char const * file, unsigned long line)
{
    random_seed_debug(seed, "random", purpose, file, line);
    *seed = 0x0019660D * (*seed) + 0x3C6EF35F;
    return static_cast<unsigned short>((*seed) >> 16);
}

argb_color const * render_debug_unique_color(long index, argb_color * color)
{
    assert_tag_debug_untracked_jul_11_2011(705, color);
    *color = global_render_debug_colors[abs(index) % global_render_debug_color_count];
    return color;
}

rgb_color const * render_debug_palette_color(long index, rgb_color * color)
{
    assert_tag_debug_untracked_jul_11_2011(733, color);
    index = (index == NONE) ? 0 : (index + 1);
    *color = k_render_debug_palette_colors[index & 15];
    if ((index >> 4) != 0)
    {
        float scale = ldexp(1.0f, (-index) >> 4);
        color->red *= scale;
        color->green *= scale;
        color->blue *= scale;
    }
    return color;
}

void render_debug_text_using_simple_font(bool use_simple_font)
{
    get_render_debug_globals()->use_simple_font_text_rendering = use_simple_font;
}

void render_debug_line2d(real_point2d const * p0, real_point2d const * p1, argb_color const * color)
{
    if (render_debug_draw_immediately(color))
    {
        rasterizer_debug_line2d(p0, p1, color, color);
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_line2d, p0, p1, color, color);
    }
}

void render_debug_circle(bool immediate, real_point3d const * center, vector3d const * normal, float radius, argb_color const * color)
{
    render_debug_polygon_regular(immediate, center, CIRCLE_DIVISIONS, normal, radius, color);
}

void render_debug_screenspace_quad(bool immediate, real_point2d const * points, unsigned long const * colors)
{
    if (immediate)
    {
        rasterizer_debug_quad_screenspace(points, colors);
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_screenspace_quad, points, colors);
    }
}

void render_debug_tick(bool immediate, real_point3d const * point, vector3d const * tick_vector, float tick_size, argb_color const * color)
{
    real_point3d q0;
    real_point3d q1;
    point_from_line3d(point, tick_vector, tick_size, &q0);
    point_from_line3d(point, tick_vector, -tick_size, &q1);
    render_debug_line(immediate, &q0, &q1, color);
}

void render_debug_line_offset(bool immediate, real_point3d const * p0, real_point3d const * p1, argb_color const * color, float offset)
{
    real_point3d q0;
    real_point3d q1;
    point_from_line3d(p0, global_up3d, offset, &q0);
    point_from_line3d(p1, global_up3d, offset, &q1);
    render_debug_line(immediate, &q0, &q1, color);
}

void render_debug_vectors(bool immediate, real_point3d const * position, vector3d const * forward, vector3d const * up, float size)
{
    real_matrix4x3 matrix;
    matrix4x3_from_point_and_vectors(&matrix, position, forward, up);
    render_debug_matrix(immediate, &matrix, size);
}

void render_debug_quaternion(bool immediate, real_point3d const * position, real32_quaternion const * rotation, float size)
{
    real_matrix4x3 matrix;
    matrix4x3_from_point_and_quaternion(&matrix, position, rotation);
    render_debug_matrix(immediate, &matrix, size);
}

void render_debug_matrix(bool immediate, real_matrix4x3 const * matrix, float size)
{
    render_debug_vector(immediate, &matrix->position, &matrix->forward, size * matrix->scale, global_real_argb_red);
    render_debug_vector(immediate, &matrix->position, &matrix->left, size * matrix->scale, global_real_argb_green);
    render_debug_vector(immediate, &matrix->position, &matrix->up, size * matrix->scale, global_real_argb_blue);
}

void render_debug_matrix3x3(bool immediate, matrix3x3 const * matrix, real_point3d const * position, float size)
{
    render_debug_vector(immediate, position, &matrix->forward, size, global_real_argb_red);
    render_debug_vector(immediate, position, &matrix->left, size, global_real_argb_green);
    render_debug_vector(immediate, position, &matrix->up, size, global_real_argb_blue);
}

void render_debug_cylinder(bool immediate, real_point3d const * base, vector3d const * height, float radius, argb_color const * color)
{
    render_debug_beveled_cylinder(immediate, base, height, radius, radius, color);
}

void render_debug_box_oriented(bool immediate, real_rectangle3d const * bounds, real_matrix4x3 const * matrix, argb_color const * color)
{
    real_point3d faces[6][4];
    rectangle3d_build_faces(bounds, NUMBEROF(faces), faces);
    matrix4x3_transform_points(matrix, NUMBEROF(faces) * NUMBEROF(faces[0]), faces[0], faces[0]);

    for (long face_index = 0; face_index < 6; face_index++)
    {
        render_debug_quadrilateral(immediate, &faces[face_index][0], &faces[face_index][1], &faces[face_index][2], &faces[face_index][3], color);
    }
}

void render_debug_point2d(bool immediate, plane3d const * plane, short projection_axis, bool projection_sign, real_point2d const * point, float size, argb_color const * color, float offset)
{
    assert_tag_debug_untracked_jul_11_2011(831, plane);
    assert_tag_debug_untracked_jul_11_2011(832, point);
    assert_tag_debug_untracked_jul_11_2011(833, color);

    real_point3d q;
    project_point2d(point, plane, projection_axis, projection_sign, &q);

    assert_tag_debug_untracked_jul_11_2011(836, VALID_INDEX(projection_axis, NUMBEROF(q.n)));
    q.n[projection_axis] += projection_sign ? offset : -offset;

    render_debug_point(immediate, &q, size, color);
}

void render_debug_line2d(bool immediate, plane3d const * plane, short projection_axis, bool projection_sign, real_point2d const * p0, real_point2d const * p1, argb_color const * color, float offset)
{
    assert_tag_debug_untracked_jul_11_2011(872, plane);
    assert_tag_debug_untracked_jul_11_2011(873, p0);
    assert_tag_debug_untracked_jul_11_2011(874, p1);
    assert_tag_debug_untracked_jul_11_2011(875, color);

    real_point3d q0;
    real_point3d q1;
    project_point2d(p0, plane, projection_axis, projection_sign, &q0);
    project_point2d(p1, plane, projection_axis, projection_sign, &q1);

    assert_tag_debug_untracked_jul_11_2011(879, VALID_INDEX(projection_axis, NUMBEROF(q0.n)));
    q0.n[projection_axis] += projection_sign ? offset : -offset;
    q1.n[projection_axis] += projection_sign ? offset : -offset;

    render_debug_line(immediate, &q0, &q1, color);
}

void render_debug_vector2d(bool immediate, plane3d const * plane, short projection_axis, bool projection_sign, real_point2d const * point, vector2d const * vector, float size, argb_color const * color, float offset)
{
    assert_tag_debug_untracked_jul_11_2011(900, plane);
    assert_tag_debug_untracked_jul_11_2011(901, point);
    assert_tag_debug_untracked_jul_11_2011(902, vector);
    assert_tag_debug_untracked_jul_11_2011(903, color);

    real_point2d point1;
    point_from_line2d(point, vector, size, &point1);

    render_debug_line2d(immediate, plane, projection_axis, projection_sign, point, &point1, color, offset);
}

void render_debug_circle(bool immediate, plane3d const * plane, short projection_axis, bool projection_sign, real_point2d const * center, float radius, argb_color const * color, float offset)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(921, plane);
    assert_tag_debug_untracked_jul_11_2011(922, center);
    assert_tag_debug_untracked_jul_11_2011(923, color);

    if (render_debug_draw_immediately(color))
    {
        real_point2d points[CIRCLE_DIVISIONS + 1];
        short segment_index;
        render_debug_build_circle_points(radius, points, NUMBEROF(points));

        for (segment_index = 0; segment_index < CIRCLE_DIVISIONS; segment_index++)
        {
            real_point2d const * p0 = &points[segment_index];
            real_point2d const * p1 = &points[segment_index + 1];
            real_point2d q0;
            real_point2d q1;

            set_real_point2d(&q0, center->x + p0->x, center->y + p0->y);
            set_real_point2d(&q1, center->x + p1->x, center->y + p1->y);

            render_debug_line2d(true, plane, projection_axis, projection_sign, &q0, &q1, color, offset);
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_circle, plane, projection_axis, projection_sign, center, radius, color);
    }
}

void render_debug_point(bool immediate, real_point3d const * point, float size, argb_color const * color)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(1090, point);
    assert_tag_debug_untracked_jul_11_2011(1091, color);

    if (render_debug_draw_immediately(color))
    {
        short line_index;
        real_point3d points[6];
        size *= 0.5f;

        set_real_point3d(&points[0], point->x - size, point->y, point->z);
        set_real_point3d(&points[1], point->x + size, point->y, point->z);
        set_real_point3d(&points[2], point->x, point->y - size, point->z);
        set_real_point3d(&points[3], point->x, point->y + size, point->z);
        set_real_point3d(&points[4], point->x, point->y, point->z - size);
        set_real_point3d(&points[5], point->x, point->y, point->z + size);

        for (line_index = 0; line_index < 6; line_index += 2)
        {
            render_debug_line(true, &points[line_index], &points[line_index + 1], color);
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_point, point, size, color);
    }
}

void render_debug_line(bool immediate, real_point3d const * point0, real_point3d const * point1, argb_color const * color)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(1126, point0);
    assert_tag_debug_untracked_jul_11_2011(1127, point1);
    assert_tag_debug_untracked_jul_11_2011(1128, color);

    if (render_debug_draw_immediately(color))
    {
        rasterizer_debug_line(point0, point1, color, color);
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_line, point0, point1, color, color);
    }
}

void render_debug_line_shaded(bool immediate, real_point3d const * point0, real_point3d const * point1, argb_color const * color0, argb_color const * color1)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(1149, point0);
    assert_tag_debug_untracked_jul_11_2011(1150, point1);
    assert_tag_debug_untracked_jul_11_2011(1151, color0);
    assert_tag_debug_untracked_jul_11_2011(1152, color1);

    if (render_debug_draw_immediately(color0) && render_debug_draw_immediately(color1))
    {
        rasterizer_debug_line(point0, point1, color0, color1);
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_line, point0, point1, color0, color1);
    }
}

void render_debug_line2d_shaded(real_point2d const * point0, real_point2d const * point1, argb_color const * color0, argb_color const * color1)
{
    assert_tag_debug_untracked_jul_11_2011(1173, point0);
    assert_tag_debug_untracked_jul_11_2011(1174, point1);
    assert_tag_debug_untracked_jul_11_2011(1175, color0);
    assert_tag_debug_untracked_jul_11_2011(1176, color1);

    if (render_debug_draw_immediately(color0) && render_debug_draw_immediately(color1))
    {
        rasterizer_debug_line2d(point0, point1, color0, color1);
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_line2d, point0, point1, color0, color1);
    }
}

void render_debug_line_unclipped(bool immediate, real_point3d const * point0, real_point3d const * point1, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1202, point0);
    assert_tag_debug_untracked_jul_11_2011(1203, point1);

    real_matrix4x3 camera;
    c_view_stack::top()->get_matrix(&camera);

    real_point3d points[2];
    points[0] = *point0;
    points[1] = *point1;

    vector3d camera_vectors[2];
    vector_from_points3d(&camera.position, &points[0], &camera_vectors[0]);
    vector_from_points3d(&camera.position, &points[1], &camera_vectors[1]);

    float distance = MAX(magnitude3d(&camera_vectors[0]), magnitude3d(&camera_vectors[1]));
    float z_far = c_view_stack::top()->get_rasterizer_camera()->z_far;

    if (distance > 0.5f * z_far)
    {
        float scale = 0.5f * z_far / distance;
        point_from_line3d(&camera.position, &camera_vectors[0], scale, &points[0]);
        point_from_line3d(&camera.position, &camera_vectors[1], scale, &points[1]);
    }

    render_debug_line(immediate, &points[0], &points[1], color);
}

void render_debug_line_non_occluded(bool immediate, real_point3d const * point0, real_point3d const * point1, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1241, point0);
    assert_tag_debug_untracked_jul_11_2011(1242, point1);

    real_point3d points[2];
    points[0] = *point0;
    points[1] = *point1;

    real_matrix4x3 camera;
    c_view_stack::top()->get_matrix(&camera);

    vector3d camera_vectors[2];
    vector_from_points3d(&camera.position, &points[0], &camera_vectors[0]);
    vector_from_points3d(&camera.position, &points[1], &camera_vectors[1]);

    float distance = MAX(magnitude3d(&camera_vectors[0]), magnitude3d(&camera_vectors[1]));
    float z_near = c_view_stack::top()->get_rasterizer_camera()->z_near;

    if (distance > 0.5f * z_near)
    {
        float scale = 0.5f * z_near / distance;
        point_from_line3d(&camera.position, &camera_vectors[0], scale, &points[0]);
        point_from_line3d(&camera.position, &camera_vectors[1], scale, &points[1]);
    }

    render_debug_line(immediate, &points[0], &points[1], color);
}

void render_debug_vector(bool immediate, real_point3d const * point, vector3d const * vector, float size, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1278, point);
    assert_tag_debug_untracked_jul_11_2011(1279, vector);
    assert_tag_debug_untracked_jul_11_2011(1280, color);

    real_point3d point1;
    point_from_line3d(point, vector, size, &point1);
    render_debug_line(immediate, point, &point1, color);
}

void render_debug_triangle(bool immediate, real_point3d const * point0, real_point3d const * point1, real_point3d const * point2, argb_color const * color)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(1383, point0);
    assert_tag_debug_untracked_jul_11_2011(1384, point1);
    assert_tag_debug_untracked_jul_11_2011(1385, point2);
    assert_tag_debug_untracked_jul_11_2011(1386, color);

    if (render_debug_draw_immediately(color))
    {
        rasterizer_debug_triangle(point0, point1, point2, color);
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_triangle, point0, point1, point2, color);
    }
}

void render_debug_triangle_outline(bool immediate, real_point3d const * point0, real_point3d const * point1, real_point3d const * point2, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1407, point0);
    assert_tag_debug_untracked_jul_11_2011(1408, point1);
    assert_tag_debug_untracked_jul_11_2011(1409, point2);

    render_debug_line(immediate, point0, point1, color);
    render_debug_line(immediate, point1, point2, color);
    render_debug_line(immediate, point2, point0, color);
}

void render_debug_quadrilateral(bool immediate, real_point3d const * point0, real_point3d const * point1, real_point3d const * point2, real_point3d const * point3, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1426, point0);
    assert_tag_debug_untracked_jul_11_2011(1427, point1);
    assert_tag_debug_untracked_jul_11_2011(1428, point2);
    assert_tag_debug_untracked_jul_11_2011(1429, point3);
    assert_tag_debug_untracked_jul_11_2011(1430, color);

    render_debug_triangle(immediate, point0, point1, point2, color);
    render_debug_triangle(immediate, point0, point2, point3, color);
}

void render_debug_sphere(bool immediate, real_point3d const * center, float radius, argb_color const * color)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(1444, center);
    assert_tag_debug_untracked_jul_11_2011(1445, color);

    if (render_debug_draw_immediately(color))
    {
        if (render_sphere_visible(center, radius) != 0)
        {
            real_point2d points[CIRCLE_DIVISIONS + 1];
            short segment_index;
            render_debug_build_circle_points(radius, points, NUMBEROF(points));

            for (segment_index = 0; segment_index < CIRCLE_DIVISIONS; segment_index++)
            {
                real_point2d const * p0 = &points[segment_index];
                real_point2d const * p1 = &points[segment_index + 1];
                real_point3d q0;
                real_point3d q1;

                set_real_point3d(&q0, center->x + p0->x, center->y + p0->y, center->z);
                set_real_point3d(&q1, center->x + p1->x, center->y + p1->y, center->z);
                render_debug_line(immediate, &q0, &q1, color);

                set_real_point3d(&q0, center->x + p0->y, center->y, center->z + p0->x);
                set_real_point3d(&q1, center->x + p1->y, center->y, center->z + p1->x);
                render_debug_line(immediate, &q0, &q1, color);

                set_real_point3d(&q0, center->x, center->y + p0->x, center->z + p0->y);
                set_real_point3d(&q1, center->x, center->y + p1->x, center->z + p1->y);
                render_debug_line(immediate, &q0, &q1, color);
            }
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_sphere, center, radius, color);
    }
}

void render_debug_box2d_outline(bool immediate, real_rectangle2d const * bounds, argb_color const * color)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(1812, bounds);
    assert_tag_debug_untracked_jul_11_2011(1813, color);

    if (render_debug_draw_immediately(color))
    {
        real_point3d box_points[4];

        set_real_point3d(&box_points[0], bounds->x0, bounds->y0, -1.0f);
        set_real_point3d(&box_points[1], bounds->x1, bounds->y0, -1.0f);
        set_real_point3d(&box_points[2], bounds->x1, bounds->y1, -1.0f);
        set_real_point3d(&box_points[3], bounds->x0, bounds->y1, -1.0f);

        render_projection const * projection = c_view_stack::top()->get_rasterizer_projection();

        matrix4x3_transform_point(&projection->view_to_world, &box_points[0], &box_points[0]);
        matrix4x3_transform_point(&projection->view_to_world, &box_points[1], &box_points[1]);
        matrix4x3_transform_point(&projection->view_to_world, &box_points[2], &box_points[2]);
        matrix4x3_transform_point(&projection->view_to_world, &box_points[3], &box_points[3]);

        render_debug_polygon_edges(box_points, NUMBEROF(box_points), color);
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_box2d_outline, bounds, color);
    }
}

void render_debug_box(bool immediate, real_rectangle3d const * bounds, argb_color const * color)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(1847, bounds);
    assert_tag_debug_untracked_jul_11_2011(1848, color);

    if (render_debug_draw_immediately(color))
    {
        real_point3d faces[6][4];
        rectangle3d_build_faces(bounds, NUMBEROF(faces), faces);

        for (long face_index = 0; face_index < 6; face_index++)
        {
            render_debug_quadrilateral(true, &faces[face_index][0], &faces[face_index][1], &faces[face_index][2], &faces[face_index][3], color);
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_box, bounds, color);
    }
}

void render_debug_box_outline_oriented(bool immediate, real_rectangle3d const * bounds, real_matrix4x3 const * matrix, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1930, bounds);
    assert_tag_debug_untracked_jul_11_2011(1931, matrix);
    assert_tag_debug_untracked_jul_11_2011(1932, color);

    real_point3d edges[12][2];
    rectangle3d_build_edges(bounds, NUMBEROF(edges), edges);

    for (long edge_index = 0; edge_index < 12; edge_index++)
    {
        matrix4x3_transform_point(matrix, &edges[edge_index][0], &edges[edge_index][0]);
        matrix4x3_transform_point(matrix, &edges[edge_index][1], &edges[edge_index][1]);
        render_debug_line(immediate, &edges[edge_index][0], &edges[edge_index][1], color);
    }
}

void render_debug_polygon(real_point3d const * points, short point_count, argb_color const * color)
{
    if (point_count > 1)
    {
        assert_tag_debug_untracked_jul_11_2011(2085, points);
        assert_tag_debug_untracked_jul_11_2011(2086, color);

        for (short point_index = 1; point_index < point_count - 1; point_index++)
        {
            render_debug_triangle(true, points, &points[point_index], &points[point_index + 1], color);
        }
    }
}

void render_debug_polygon_edges(real_point3d const * points, short point_count, argb_color const * color)
{
    if (point_count > 1)
    {
        assert_tag_debug_untracked_jul_11_2011(2106, points);
        assert_tag_debug_untracked_jul_11_2011(2107, color);

        if (point_count > 2)
        {
            render_debug_line(true, &points[point_count - 1], points, color);
            for (short point_index = 1; point_index < point_count; point_index++)
            {
                render_debug_line(true, &points[point_index - 1], &points[point_index], color);
            }
        }
    }
}

void render_debug_k_graph(real_point3d const * points, short point_count, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(2327, points);
    assert_tag_debug_untracked_jul_11_2011(2328, color);

    if (point_count > 2)
    {
        short other_point_index;
        short point_index;
        for (point_index = 0; point_index < point_count; point_index++)
        {
            for (other_point_index = point_index + 1; other_point_index < point_count; other_point_index++)
            {
                render_debug_line(true, &points[point_index], &points[other_point_index], color);
            }
        }
    }
}

void render_debug_cone_outline(bool immediate, real_point3d const * apex, vector3d const * axis, float length, float angle, argb_color const * color)
{
    long const segment_count = 10;
    real_point3d circle_points[segment_count];
    real_point3d base_center;
    render_debug_cone_build_points(apex, axis, length, angle, &base_center, circle_points, segment_count);
    render_debug_cone_outline_from_points(immediate, apex, circle_points, segment_count, color);
}

void render_debug_cone_build_points(real_point3d const * apex, vector3d const * axis, float length, float angle, real_point3d * base_center, real_point3d * circle_points, long segment_count)
{
    vector3d direction;
    float radius;
    direction = *axis;
    normalize3d(&direction);
    radius = tan(angle) * length;
    point_from_line3d(apex, &direction, length, base_center);
    render_debug_build_circle_points3d(base_center, &direction, radius, circle_points, segment_count);
}

void render_debug_cone_outline_from_points(bool immediate, real_point3d const * apex, real_point3d const * circle_points, long segment_count, argb_color const * color)
{
    for (long i = 0; i < segment_count; i++)
    {
        long next = (i + 1) % segment_count;
        render_debug_line(immediate, &circle_points[i], &circle_points[next], color);
        render_debug_line(immediate, &circle_points[i], apex, color);
    }
}

void render_debug_cone_filled(bool immediate, real_point3d const * apex, vector3d const * axis, float length, float angle, bool draw_cap, argb_color const * color)
{
    long const segment_count = 10;
    real_point3d circle_points[segment_count];
    real_point3d base_center;
    render_debug_cone_build_points(apex, axis, length, angle, &base_center, circle_points, segment_count);
    for (long i = 0; i < segment_count; i++)
    {
        long next = (i + 1) % segment_count;
        render_debug_triangle(immediate, apex, &circle_points[i], &circle_points[next], color);
        if (draw_cap)
        {
            render_debug_triangle(immediate, &base_center, &circle_points[i], &circle_points[next], color);
        }
    }
}

void render_debug_build_circle_points3d(real_point3d const * center, vector3d const * normal, float radius, real_point3d * points, long point_count)
{
    vector3d basis_u;
    vector3d basis_v;
    perpendicular3d(normal, &basis_u);
    normalize3d(&basis_u);
    cross_product3d(&basis_u, normal, &basis_v);
    normalize3d(&basis_v);

    for (long i = 0; i < point_count; i++)
    {
        float a = (k_2pi * static_cast<float>(i)) / static_cast<float>(point_count);
        point_from_line3d(center, &basis_u, radius * sine(a), &points[i]);
        point_from_line3d(&points[i], &basis_v, radius * cosine(a), &points[i]);
    }
}

void render_debug_concave_polygon(real_point3d const * points, short point_count, argb_color const * color, vector3d const * normal)
{
    c_ear_triangulation<k_maximum_points_per_concave_polygon> triangulation;
    assert_tag_debug_untracked_jul_11_2011(2166, point_count>2);
    assert_tag_debug_untracked_jul_11_2011(2167, point_count<=k_maximum_points_per_concave_polygon);
    assert_tag_debug_untracked_jul_11_2011(2168, points);
    assert_tag_debug_untracked_jul_11_2011(2169, normal);

    if (triangulation.calculate(points, point_count, normal))
    {
        s_ear_triangle triangles[k_maximum_points_per_concave_polygon - 2];
        long triangle_count = triangulation.get_data(triangles, NUMBEROF(triangles));
        for (long i = 0; i < triangle_count; i++)
        {
            s_ear_triangle const * triangle = &triangles[i];
            render_debug_triangle(true, &points[triangle->i0], &points[triangle->i1], &points[triangle->i2], color);
        }
    }
}

void render_arrow_from_points(real_point3d const * start, real_point3d const * end, argb_color const * color, bool immediate)
{
    vector3d direction;
    vector_from_points3d(start, end, &direction);
    float length = normalize3d(&direction);
    render_arrow(start, &direction, length, color, immediate);
}

void render_debug_polygon_regular(bool immediate, real_point3d const * center, long point_count, vector3d const * normal, float radius, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1024, center != NULL);
    assert_tag_debug_untracked_jul_11_2011(1025, normal != NULL);
    assert_tag_debug_untracked_jul_11_2011(1026, point_count<=CIRCLE_DIVISIONS);

    real_matrix4x3 transform;
    transform.forward = *normal;
    generate_up_vector3d(&transform.forward, &transform.up);
    cross_product3d(&transform.up, &transform.forward, &transform.left);
    transform.position = *global_origin3d;
    transform.scale = 1.0f;
    assert_valid_real_matrix4x3(1034, &transform);

    {
        real_point2d points[CIRCLE_DIVISIONS + 1];
        render_debug_build_circle_points(radius, points, point_count + 1);

        for (long segment_index = 0; segment_index < point_count; segment_index++)
        {
            real_point3d p0;
            real_point3d p1;
            set_real_point3d(&p0, 0.0f, points[segment_index].x, points[segment_index].y);
            set_real_point3d(&p1, 0.0f, points[segment_index + 1].x, points[segment_index + 1].y);
            matrix4x3_transform_point(&transform, &p0, &p0);
            matrix4x3_transform_point(&transform, &p1, &p1);
            p0.x += center->x;
            p0.y += center->y;
            p0.z += center->z;
            p1.x += center->x;
            p1.y += center->y;
            p1.z += center->z;
            render_debug_line(immediate, &p0, &p1, color);
        }
    }
}

void render_debug_beveled_cylinder(bool immediate, real_point3d const * base, vector3d const * height, float radius, float bevel_size, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1575, base);
    assert_tag_debug_untracked_jul_11_2011(1576, height);
    assert_tag_debug_untracked_jul_11_2011(1577, color);

    if (render_debug_draw_immediately(color))
    {
        short idx;
        real_point3d bottom_pts[CIRCLE_DIVISIONS + 1];
        real_point3d upper_points[CIRCLE_DIVISIONS + 1];
        render_debug_build_pill_points(base, height, radius, bevel_size, upper_points, bottom_pts, NULL, NULL, NULL, NULL);

        for (idx = 0; idx < CIRCLE_DIVISIONS; idx++)
        {
            render_debug_line(immediate, &bottom_pts[idx], &bottom_pts[idx + 1], color);
            render_debug_line(immediate, &upper_points[idx], &upper_points[idx + 1], color);
        }
        for (idx = 0; idx < CIRCLE_DIVISIONS; idx += QUARTER_CIRCLE_DIVISIONS)
        {
            render_debug_line(immediate, &bottom_pts[idx], &upper_points[idx], color);
        }
        for (idx = 0; idx < HALF_CIRCLE_DIVISIONS; idx += QUARTER_CIRCLE_DIVISIONS)
        {
            render_debug_line(immediate, &bottom_pts[idx], &bottom_pts[idx + HALF_CIRCLE_DIVISIONS], color);
            render_debug_line(immediate, &upper_points[idx], &upper_points[idx + HALF_CIRCLE_DIVISIONS], color);
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_cylinder, base, height, radius, bevel_size, color);
    }
}

void render_debug_pill(bool immediate, real_point3d const * base, vector3d const * height, float radius, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1623, base);
    assert_tag_debug_untracked_jul_11_2011(1624, height);
    assert_tag_debug_untracked_jul_11_2011(1625, color);

    if (render_debug_draw_immediately(color))
    {
        real_point3d top_ring[CIRCLE_DIVISIONS + 1];
        real_point3d xy_ring_bottom[CIRCLE_DIVISIONS + 1];
        real_point3d yz_top_cap[HALF_CIRCLE_DIVISIONS + 1];
        real_point3d yz_low[HALF_CIRCLE_DIVISIONS + 1];
        real_point3d arc_zx_top[HALF_CIRCLE_DIVISIONS + 1];
        real_point3d zx_bot_arc[HALF_CIRCLE_DIVISIONS + 1];
        short idx;
        render_debug_build_pill_points(base, height, radius, radius, top_ring, xy_ring_bottom, yz_top_cap, yz_low, arc_zx_top, zx_bot_arc);

        for (idx = 0; idx < CIRCLE_DIVISIONS; idx++)
        {
            render_debug_line(immediate, &top_ring[idx], &top_ring[idx + 1], color);
            render_debug_line(immediate, &xy_ring_bottom[idx], &xy_ring_bottom[idx + 1], color);
        }
        for (idx = 0; idx < CIRCLE_DIVISIONS; idx += QUARTER_CIRCLE_DIVISIONS)
        {
            render_debug_line(immediate, &top_ring[idx], &xy_ring_bottom[idx], color);
        }
        for (idx = 0; idx < HALF_CIRCLE_DIVISIONS; idx++)
        {
            render_debug_line(immediate, &yz_top_cap[idx], &yz_top_cap[idx + 1], color);
            render_debug_line(immediate, &yz_low[idx], &yz_low[idx + 1], color);
            render_debug_line(immediate, &arc_zx_top[idx], &arc_zx_top[idx + 1], color);
            render_debug_line(immediate, &zx_bot_arc[idx], &zx_bot_arc[idx + 1], color);
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_pill, base, height, radius, color);
    }
}

void render_debug_box_outline(bool immediate, real_rectangle3d const * bounds, argb_color const * color)
{
    (void)immediate;
    assert_tag_debug_untracked_jul_11_2011(1896, bounds);
    assert_tag_debug_untracked_jul_11_2011(1897, color);
    assert_valid_real_argb_color(1898, color);

    if (render_debug_draw_immediately(color))
    {
        real_point3d edges[12][2];
        rectangle3d_build_edges(bounds, NUMBEROF(edges), edges);
        for (long i = 0; i < 12; i++)
        {
            render_debug_line(true, &edges[i][0], &edges[i][1], color);
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_box_outline, bounds, color);
    }
}

void render_debug_string_immediate(bool force_simple_font, short const * tab_stops, short tab_stop_count, char const * string)
{
    assert_tag_debug_untracked_jul_11_2011(2561, string!=NULL);

    if (force_simple_font || get_render_debug_globals()->use_simple_font_text_rendering)
    {
        c_simple_font_draw_string draw_string;
        draw_string.set_tab_stops(tab_stops, tab_stop_count);
        interface_set_bitmap_text_draw_mode(&draw_string, _font_terminal, _text_style_none, _text_justification_left, 0, 5, 0);
        draw_string.draw(NULL, string);
    }
    else
    {
        c_rasterizer_draw_string draw_string;
        c_font_cache_mt_safe font_cache;
        draw_string.set_tab_stops(tab_stops, tab_stop_count);
        interface_set_bitmap_text_draw_mode(&draw_string, _font_terminal, _text_style_none, _text_justification_left, 0, 5, 0);
        draw_string.draw(&font_cache, string);
    }
}

void render_debug_string_at_point_immediate(real_point3d const * point, char const * string, argb_color const * color, float perspective_scale, bool force_simple_font)
{
    assert_tag_debug_untracked_jul_11_2011(2835, point);
    assert_tag_debug_untracked_jul_11_2011(2836, string);
    assert_tag_debug_untracked_jul_11_2011(2837, color);

    short_rectangle2d window_pixel_bounds = c_view_stack::top()->get_rasterizer_camera()->window_pixel_bounds;
    vector2d inverse_aspect_ratio_scale = interface_get_aspect_ratio_scaling();
    inverse_aspect_ratio_scale.i = 1.0f / inverse_aspect_ratio_scale.i;
    inverse_aspect_ratio_scale.j = 1.0f / inverse_aspect_ratio_scale.j;
    interface_scale_rectangle2d_for_xenon_scaler(&window_pixel_bounds, &inverse_aspect_ratio_scale);

    real_point2d screen_point;
    if (render_camera_world_to_window(c_view_stack::top()->get_rasterizer_camera(), c_view_stack::top()->get_rasterizer_projection(), &window_pixel_bounds, point, &screen_point))
    {
        short_rectangle2d bounds;
        vector3d to_point;
        render_camera const * active_camera = c_view_stack::top()->get_rasterizer_camera();
        float scale;
        float distance;
        vector_from_points3d(&active_camera->position, point, &to_point);
        if (perspective_scale > 0.01f)
        {
            distance = magnitude3d(&to_point);
            scale = perspective_scale / (distance + perspective_scale);
        }

        bounds.x0 = static_cast<short>(screen_point.x - window_pixel_bounds.x0);
        bounds.y0 = static_cast<short>(screen_point.y - window_pixel_bounds.y0);
        bounds.x1 = 0x7FFF;
        bounds.y1 = 0x7FFF;

        if (force_simple_font || get_render_debug_globals()->use_simple_font_text_rendering)
        {
            c_simple_font_draw_string draw_string;
            interface_set_bitmap_text_draw_mode(&draw_string, _font_terminal, _text_style_none, _text_justification_left, 0, 5, 0);
            draw_string.set_color(color);
            draw_string.set_bounds(&bounds);
            if (perspective_scale > 0.01f)
            {
                draw_string.set_scale(scale);
            }
            draw_string.draw(NULL, string);
        }
        else
        {
            c_rasterizer_draw_string draw_string;
            c_font_cache_mt_safe font_cache;
            interface_set_bitmap_text_draw_mode(&draw_string, _font_terminal, _text_style_none, _text_justification_left, 0, 5, 0);
            draw_string.set_color(color);
            draw_string.set_bounds(&bounds);
            if (perspective_scale > 0.01f)
            {
                draw_string.set_scale(scale);
            }
            draw_string.draw(&font_cache, string);
        }
    }
}

void c_draw_string::set_scale(float scale)
{
    if (!(scale>=0.f) && !assert_handle("scale>=0.f", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\text\\draw_string.h", 190)) { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } }
    *reinterpret_cast<float *>(&m_draw_string_data[56]) = scale;
}

static void render_debug_build_circle_points(float radius, real_point2d * points, long total_point_count)
{
    assert_tag_debug_untracked_jul_11_2011(3584, total_point_count>0);

    float const angle = k_full_circle / static_cast<float>(total_point_count - 1);
    float const sine_angle = sine(angle);
    short point_index;
    float const cosine_angle = cosine(angle);

    set_real_point2d(points, radius, 0.0f);

    for (point_index = 0; point_index + 1 < total_point_count; point_index++)
    {
        rotate_vector2d(reinterpret_cast<vector2d const *>(&points[point_index]), sine_angle, cosine_angle, reinterpret_cast<vector2d *>(&points[point_index + 1]));
    }

    points[total_point_count - 1] = points[0];
}

static void render_debug_build_ellipse_points(float major_radius, float minor_radius, real_point2d * points, long total_point_count)
{
    assert_tag_debug_untracked_jul_11_2011(3610, total_point_count>0);

    float const angle_step = k_full_circle / static_cast<float>(total_point_count - 1);
    float angle = 0.0f;

    for (short point_index = 0; point_index + 1 < total_point_count; point_index++)
    {
        set_real_point2d(&points[point_index], major_radius * cosine(angle), minor_radius * sine(angle));
        angle += angle_step;
    }

    points[total_point_count - 1] = points[0];
}

static void render_debug_build_pill_points(real_point3d const * base, vector3d const * height, float bottom_radius, float top_radius, real_point3d * xy_top_points, real_point3d * xy_bottom_points, real_point3d * yz_top_points, real_point3d * yz_bottom_points, real_point3d * zx_top_points, real_point3d * zx_bottom_points)
{
    real_point2d circle_bot[CIRCLE_DIVISIONS + 1];
    real_point2d circle_top[CIRCLE_DIVISIONS + 1];
    real_matrix4x3 orient;
    float height_len = build_height_matrix(base, height, &orient);
    render_debug_build_circle_points(bottom_radius, circle_bot, NUMBEROF(circle_bot));
    if (fabs(bottom_radius - top_radius) >= k_real_epsilon)
    {
        render_debug_build_circle_points(top_radius, circle_top, NUMBEROF(circle_top));
    }
    else
    {
        memcpy(circle_top, circle_bot, sizeof(circle_top));
    }

    if (xy_top_points != NULL && xy_bottom_points != NULL)
    {
        for (short ring_index = 0; ring_index < CIRCLE_DIVISIONS + 1; ring_index++)
        {
            real_point2d const * bottom_p = &circle_bot[ring_index];
            real_point2d const * top_p = &circle_top[ring_index];
            set_real_point3d(&xy_top_points[ring_index], top_p->x, top_p->y, height_len);
            set_real_point3d(&xy_bottom_points[ring_index], bottom_p->x, bottom_p->y, 0.0f);
            matrix4x3_transform_point(&orient, &xy_top_points[ring_index], &xy_top_points[ring_index]);
            matrix4x3_transform_point(&orient, &xy_bottom_points[ring_index], &xy_bottom_points[ring_index]);
        }
    }

    if (yz_top_points != NULL && yz_bottom_points != NULL && zx_top_points != NULL && zx_bottom_points != NULL)
    {
        for (short ring_index = 0; ring_index < HALF_CIRCLE_DIVISIONS + 1; ring_index++)
        {
            real_point2d const * top_p = &circle_top[ring_index];
            real_point2d const * bottom_p = &circle_bot[ring_index + HALF_CIRCLE_DIVISIONS];
            set_real_point3d(&yz_top_points[ring_index], 0.0f, top_p->x, top_p->y + height_len);
            set_real_point3d(&yz_bottom_points[ring_index], 0.0f, bottom_p->x, bottom_p->y);
            set_real_point3d(&zx_top_points[ring_index], top_p->x, 0.0f, top_p->y + height_len);
            set_real_point3d(&zx_bottom_points[ring_index], bottom_p->x, 0.0f, bottom_p->y);
            matrix4x3_transform_point(&orient, &yz_top_points[ring_index], &yz_top_points[ring_index]);
            matrix4x3_transform_point(&orient, &yz_bottom_points[ring_index], &yz_bottom_points[ring_index]);
            matrix4x3_transform_point(&orient, &zx_top_points[ring_index], &zx_top_points[ring_index]);
            matrix4x3_transform_point(&orient, &zx_bottom_points[ring_index], &zx_bottom_points[ring_index]);
        }
    }
}

static void render_debug_add_cache_entry(short type, ...)
{
    s_cache_entry * entry = NULL;
    s_render_debug_deferred_entry_event * deferred_event = NULL;
    bool deferred = (get_current_thread_index() != 1 && get_current_thread_index() != 2);

    if (deferred)
    {
        deferred_event = g_render_debug_deferred_entries.try_to_allocate_event();
        if (deferred_event == NULL)
        {
            generate_event(_event_error, "render:debug: Render debug deferred cache overflow - some things will not draw.");
        }
        else
        {
            entry = &deferred_event->entry;
        }
    }
    else
    {
        entry = render_debug_allocate_cache_entry();
        if (entry != NULL)
        {
            render_debug_update_cache_entry_main_thread(entry);
        }
    }

    if (entry != NULL)
    {
        float entry_alpha = 1.0f;
        real_point3d centroid = *global_origin3d;
        va_list arglist;
        va_start(arglist, type);

        switch (type)
        {
        case _cache_entry_type_circle:
            entry->circle.plane = *va_arg(arglist, plane3d const *);
            entry->circle.projection_axis = static_cast<short>(va_arg(arglist, long));
            entry->circle.projection_sign = va_arg(arglist, long) != 0;
            entry->circle.center = *va_arg(arglist, real_point2d const *);
            entry->circle.radius = static_cast<float>(va_arg(arglist, double));
            entry->circle.color = *va_arg(arglist, argb_color const *);
            entry->circle.offset = static_cast<float>(va_arg(arglist, double));
            entry_alpha = entry->circle.color.alpha;
            project_point2d(&entry->circle.center, &entry->circle.plane, entry->circle.projection_axis, entry->circle.projection_sign, &centroid);
            assert_tag_debug_untracked_jul_11_2011(3305, VALID_INDEX(entry->circle.projection_axis, NUMBEROF(centroid.n)));
            centroid.n[entry->circle.projection_axis] += entry->circle.projection_sign ? entry->circle.offset : -entry->circle.offset;
            assert_valid_real_argb_color(3307, &entry->circle.color);
            break;
        case _cache_entry_type_point:
            entry->point.point = *va_arg(arglist, real_point3d const *);
            entry->point.size = static_cast<float>(va_arg(arglist, double));
            entry->point.color = *va_arg(arglist, argb_color const *);
            entry_alpha = entry->point.color.alpha;
            centroid = entry->point.point;
            assert_valid_real_argb_color(3318, &entry->point.color);
            break;
        case _cache_entry_type_line:
            entry->line.point0 = *va_arg(arglist, real_point3d const *);
            entry->line.point1 = *va_arg(arglist, real_point3d const *);
            entry->line.color0 = *va_arg(arglist, argb_color const *);
            entry->line.color1 = *va_arg(arglist, argb_color const *);
            entry_alpha = CEILING(entry->line.color0.alpha, entry->line.color1.alpha);
            midpoint3d(&entry->line.point0, &entry->line.point1, &centroid);
            assert_valid_real_argb_color(3330, &entry->line.color0);
            assert_valid_real_argb_color(3331, &entry->line.color1);
            break;
        case _cache_entry_type_line2d:
        {
            entry->line2d.point0 = *va_arg(arglist, real_point2d const *);
            entry->line2d.point1 = *va_arg(arglist, real_point2d const *);
            entry->line2d.color0 = *va_arg(arglist, argb_color const *);
            entry->line2d.color1 = *va_arg(arglist, argb_color const *);
            entry_alpha = CEILING(entry->line2d.color0.alpha, entry->line2d.color1.alpha);
            real_point2d midpoint;
            midpoint2d(&entry->line2d.point0, &entry->line2d.point1, &midpoint);
            set_real_point3d(&centroid, midpoint.x, midpoint.y, 0.0f);
            assert_valid_real_argb_color(3345, &entry->line2d.color0);
            assert_valid_real_argb_color(3346, &entry->line2d.color1);
        }
        break;
        case _cache_entry_type_sphere:
        case _cache_entry_type_sphere_filled:
            entry->sphere.center = *va_arg(arglist, real_point3d const *);
            entry->sphere.radius = static_cast<float>(va_arg(arglist, double));
            entry->sphere.color = *va_arg(arglist, argb_color const *);
            entry_alpha = entry->sphere.color.alpha;
            centroid = entry->sphere.center;
            assert_valid_real_argb_color(3358, &entry->sphere.color);
            break;
        case _cache_entry_type_cylinder:
            entry->cylinder.base = *va_arg(arglist, real_point3d const *);
            entry->cylinder.height = *va_arg(arglist, vector3d const *);
            entry->cylinder.radius = static_cast<float>(va_arg(arglist, double));
            entry->cylinder.bevel_size = static_cast<float>(va_arg(arglist, double));
            entry->cylinder.color = *va_arg(arglist, argb_color const *);
            entry_alpha = entry->cylinder.color.alpha;
            point_from_line3d(&entry->cylinder.base, &entry->cylinder.height, 0.5f, &centroid);
            assert_valid_real_argb_color(3371, &entry->cylinder.color);
            break;
        case _cache_entry_type_pill:
        case _cache_entry_type_pill_filled:
            entry->pill.base = *va_arg(arglist, real_point3d const *);
            entry->pill.height = *va_arg(arglist, vector3d const *);
            entry->pill.radius = static_cast<float>(va_arg(arglist, double));
            entry->pill.color = *va_arg(arglist, argb_color const *);
            entry_alpha = entry->pill.color.alpha;
            point_from_line3d(&entry->pill.base, &entry->pill.height, 0.5f, &centroid);
            assert_valid_real_argb_color(3384, &entry->pill.color);
            break;
        case _cache_entry_type_box:
        case _cache_entry_type_box_outline:
            entry->box.bounds = *va_arg(arglist, real_rectangle3d const *);
            entry->box.color = *va_arg(arglist, argb_color const *);
            entry_alpha = entry->box.color.alpha;
            rectangle3d_center(&entry->box.bounds, &centroid);
            assert_valid_real_argb_color(3395, &entry->box.color);
            break;
        case _cache_entry_type_triangle:
            entry->triangle.point0 = *va_arg(arglist, real_point3d const *);
            entry->triangle.point1 = *va_arg(arglist, real_point3d const *);
            entry->triangle.point2 = *va_arg(arglist, real_point3d const *);
            entry->triangle.color = *va_arg(arglist, argb_color const *);
            entry_alpha = entry->triangle.color.alpha;
            point_from_line3d(global_origin3d, reinterpret_cast<vector3d const *>(&entry->triangle.point0), 1.0f / 3.0f, &centroid);
            point_from_line3d(&centroid, reinterpret_cast<vector3d const *>(&entry->triangle.point1), 1.0f / 3.0f, &centroid);
            point_from_line3d(&centroid, reinterpret_cast<vector3d const *>(&entry->triangle.point2), 1.0f / 3.0f, &centroid);
            assert_valid_real_argb_color(3409, &entry->triangle.color);
            break;
        case _cache_entry_type_string:
        {
            long string_index = NONE;
            char const * str = va_arg(arglist, char const *);
            if (deferred)
            {
                csstrnzcpy(deferred_event->string, str, sizeof(deferred_event->string));
            }
            else
            {
                string_index = render_debug_add_cache_string(str);
            }
            entry->string.string_index = string_index;
            entry->string.force_simple_font = static_cast<bool>(va_arg(arglist, long));
            entry->string.tab_stop_count = static_cast<short>(va_arg(arglist, long));
            short const * tab_stops = va_arg(arglist, short const *);
            memcpy(entry->string.tab_stops, tab_stops, entry->string.tab_stop_count * sizeof(short));
        }
        break;
        case _cache_entry_type_string_at_point:
        {
            long string_index = NONE;
            char const * str = va_arg(arglist, char const *);
            if (deferred)
            {
                csstrnzcpy(deferred_event->string, str, sizeof(deferred_event->string));
            }
            else
            {
                string_index = render_debug_add_cache_string(str);
            }
            entry->string_at_point.string_index = string_index;
            entry->string_at_point.point = *va_arg(arglist, real_point3d const *);
            entry->string_at_point.color = *va_arg(arglist, argb_color const *);
            entry->string_at_point.perspective_scale = static_cast<float>(va_arg(arglist, double));
            entry->string_at_point.force_simple_font = static_cast<bool>(va_arg(arglist, long));
            entry_alpha = entry->string_at_point.color.alpha;
            centroid = entry->string_at_point.point;
            assert_valid_real_argb_color(3456, &entry->string_at_point.color);
        }
        break;
        case _cache_entry_type_box2d_outline:
            entry->box2d_outline.bounds = *va_arg(arglist, real_rectangle2d const *);
            entry->box2d_outline.color = *va_arg(arglist, argb_color const *);
            assert_valid_real_argb_color(3465, &entry->box2d_outline.color);
            break;
        case _cache_entry_type_screenspace_quad:
        {
            real_point2d const * points = va_arg(arglist, real_point2d const *);
            unsigned long const * colors = va_arg(arglist, unsigned long const *);
            memcpy(entry->screenspace_quad.points, points, sizeof(entry->screenspace_quad.points));
            memcpy(entry->screenspace_quad.colors, colors, sizeof(entry->screenspace_quad.colors));
        }
        break;
        default:
            break;
        }

        va_end(arglist);

        entry->type = static_cast<unsigned char>(type);
        if (entry_alpha < 1.0f)
        {
            entry->layer = _cache_layer_transparent;
        }
        else
        {
            entry->layer = _cache_layer_opaque;
        }
        if (entry_alpha <= 0.0f)
        {
            if (deferred)
            {
                g_render_debug_deferred_entries.release_chain_top_event(deferred_event);
            }
            else
            {
                render_debug_free_last_cache_entry(entry);
            }
        }
        else if (deferred)
        {
            g_render_debug_deferred_entries.queue_event(deferred_event);
        }
    }
}

void render_debug_string(char const * string)
{
    assert_tag_debug_untracked_jul_11_2011(2526, string);
    render_debug_add_cache_entry(_cache_entry_type_string, string, false, 0, NULL);
}

void render_debug_string_with_tabs(char const * string, short tab_stop_count, short const * tab_stops)
{
    assert_tag_debug_untracked_jul_11_2011(2538, string);
    render_debug_add_cache_entry(_cache_entry_type_string, string, false, tab_stop_count, tab_stops);
}

void render_debug_string_force_simple_font(char const * string)
{
    assert_tag_debug_untracked_jul_11_2011(2548, string);
    render_debug_add_cache_entry(_cache_entry_type_string, string, true, 0, NULL);
}

void render_debug_string_at_point(real_point3d const * point, char const * string, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(2773, point);
    assert_tag_debug_untracked_jul_11_2011(2774, string);
    assert_tag_debug_untracked_jul_11_2011(2775, color);
    render_debug_add_cache_entry(_cache_entry_type_string_at_point, string, point, color, 0.0f, false);
}

void render_debug_string_at_point_force_simple_font(real_point3d const * point, char const * string, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(2787, point);
    assert_tag_debug_untracked_jul_11_2011(2788, string);
    assert_tag_debug_untracked_jul_11_2011(2789, color);
    render_debug_add_cache_entry(_cache_entry_type_string_at_point, string, point, color, 0.0f, true);
}

void render_debug_string_at_point_with_perspective(real_point3d const * point, char const * string, argb_color const * color, float perspective_scale)
{
    assert_tag_debug_untracked_jul_11_2011(2802, point);
    assert_tag_debug_untracked_jul_11_2011(2803, string);
    assert_tag_debug_untracked_jul_11_2011(2804, color);
    render_debug_add_cache_entry(_cache_entry_type_string_at_point, string, point, color, perspective_scale, false);
}

void render_debug_string_at_point_with_perspective_force_simple_font(real_point3d const * point, char const * string, argb_color const * color, float perspective_scale)
{
    assert_tag_debug_untracked_jul_11_2011(2817, point);
    assert_tag_debug_untracked_jul_11_2011(2818, string);
    assert_tag_debug_untracked_jul_11_2011(2819, color);
    render_debug_add_cache_entry(_cache_entry_type_string_at_point, string, point, color, perspective_scale, true);
}

bool render_debug_allowed_in_current_thread(void)
{
    return restricted_region_locked_for_current_thread(k_game_state_render_region) && c_rasterizer::rasterizer_thread_owns_device();
}

/* ---------- c_render_debug_line_drawer */

c_render_debug_line_drawer::c_render_debug_line_drawer(void)
{
    short_rectangle2d screen_bounds;
    c_rasterizer::get_fullscreen_render_pixel_bounds(&screen_bounds);

    m_oo_screen_width = 1.0f / static_cast<float>(screen_bounds.x1 - screen_bounds.x0);
    m_oo_screen_height = 1.0f / static_cast<float>(screen_bounds.y1 - screen_bounds.y0);
    m_internal_queue_vertex_count = 0;
    m_line_type = _line_type_none;

    set_color(global_real_argb_white);
    m_enable_zbuffer = true;
}

c_render_debug_line_drawer::~c_render_debug_line_drawer(void)
{
    flush();
}

void c_render_debug_line_drawer::flush(void)
{
    bool can_draw_immediately = render_debug_draw_immediately(&m_color_argb);

    if (!can_draw_immediately)
    {
        vassert_tag_debug_untracked_jul_11_2011(3759, false, "can't use debug_line_drawer w/o immediate debug drawing");
    }
    else if (m_internal_queue_vertex_count > 0)
    {
        if (!m_enable_zbuffer)
        {
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        }

        if (m_line_type == _line_type_2d)
        {
            c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
            c_rasterizer_dynamic_geometry::draw_debug_line_list2d_explicit(reinterpret_cast<rasterizer_vertex_debug const *>(m_internal_queue), m_internal_queue_vertex_count / 2);
        }
        else if (m_line_type == _line_type_3d)
        {
            c_rasterizer_dynamic_geometry::draw_debug_line_list_explicit(reinterpret_cast<rasterizer_vertex_debug const *>(m_internal_queue), m_internal_queue_vertex_count / 2, m_enable_zbuffer);
        }
    }

    m_internal_queue_vertex_count = 0;
}

void c_render_debug_line_drawer::set_color(argb_color const * color)
{
    color_degamma(&color->rgb, reinterpret_cast<real_linear_rgb_color *>(&m_color_argb.rgb));
    m_color_argb.alpha = color->alpha;
    m_color = real_argb_color_to_pixel32(&m_color_argb);
}

void c_render_debug_line_drawer::set_color(unsigned long color)
{
    m_color = color;
}

void c_render_debug_line_drawer::add_line_2d(int16_point2d const * p0, int16_point2d const * p1, unsigned long color0, unsigned long color1)
{
    real_point2d rp0 = { static_cast<float>(p0->x), static_cast<float>(p0->y) };
    real_point2d rp1 = { static_cast<float>(p1->x), static_cast<float>(p1->y) };
    add_line_2d(&rp0, &rp1, color0, color1);
}

void c_render_debug_line_drawer::add_line_2d(int16_point2d const * p0, int16_point2d const * p1)
{
    add_line_2d(p0, p1, m_color, m_color);
}

void c_render_debug_line_drawer::add_line_2d(real_point2d const * p0, real_point2d const * p1, unsigned long color0, unsigned long color1)
{
    if (m_line_type != _line_type_2d || m_internal_queue_vertex_count + 2 >= 512)
    {
        flush();
        m_line_type = _line_type_2d;
    }

    s_internal_vertex * dest = &m_internal_queue[m_internal_queue_vertex_count];
    m_internal_queue_vertex_count += 2;

    dest[0].position.x = p0->x * m_oo_screen_width * 2.0f - 1.0f;
    dest[0].position.y = -(p0->y * m_oo_screen_height * 2.0f - 1.0f);
    dest[0].position.z = 0.0f;
    dest[0].color = color0;

    dest[1].position.x = p1->x * m_oo_screen_width * 2.0f - 1.0f;
    dest[1].position.y = -(p1->y * m_oo_screen_height * 2.0f - 1.0f);
    dest[1].position.z = 0.0f;
    dest[1].color = color1;
}

void c_render_debug_line_drawer::add_line_2d(real_point2d const * p0, real_point2d const * p1)
{
    add_line_2d(p0, p1, m_color, m_color);
}

void c_render_debug_line_drawer::add_line_3d(real_point3d const * p0, real_point3d const * p1)
{
    if (m_line_type != _line_type_3d || m_internal_queue_vertex_count + 2 >= 512)
    {
        flush();
        m_line_type = _line_type_3d;
    }

    s_internal_vertex * dest = &m_internal_queue[m_internal_queue_vertex_count];
    m_internal_queue_vertex_count += 2;

    dest[0].position = *p0;
    dest[0].color = m_color;

    dest[1].position = *p1;
    dest[1].color = m_color;
}

void c_render_debug_line_drawer::add_line_3d_unclipped(real_point3d const * p0, real_point3d const * p1)
{
    assert_tag_debug_untracked_jul_11_2011(3898, p0);
    assert_tag_debug_untracked_jul_11_2011(3899, p1);

    real_matrix4x3 camera;
    c_view_stack::top()->get_matrix(&camera);

    real_point3d points[2];
    points[0] = *p0;
    points[1] = *p1;

    vector3d camera_vectors[2];
    vector_from_points3d(&camera.position, &points[0], &camera_vectors[0]);
    vector_from_points3d(&camera.position, &points[1], &camera_vectors[1]);

    float distance = MAX(magnitude_squared3d(&camera_vectors[0]), magnitude_squared3d(&camera_vectors[1]));
    float z_far = c_view_stack::top()->get_rasterizer_camera()->z_far;

    if (distance > (0.5f * z_far) * (0.5f * z_far))
    {
        float scale = (0.5f * z_far) * (1.0f / sqrt(distance));

        point_from_line3d(&camera.position, &camera_vectors[0], scale, &points[0]);
        point_from_line3d(&camera.position, &camera_vectors[1], scale, &points[1]);
    }

    add_line_3d(&points[0], &points[1]);
}

/* ---------- scopers */

c_render_debug_duration_scoper::c_render_debug_duration_scoper(float duration)
{
    m_previous_duration = get_render_debug_globals()->current_duration;
    get_render_debug_globals()->current_duration = duration;
}

c_render_debug_duration_scoper::~c_render_debug_duration_scoper(void)
{
    get_render_debug_globals()->current_duration = m_previous_duration;
}

c_render_debug_cache_entry_flags_scoper::c_render_debug_cache_entry_flags_scoper(c_flags<e_render_debug_cache_entry_flag, unsigned char, k_render_debug_cache_entry_flag_count> flags)
{
    m_previous_flags = get_render_debug_globals()->current_flags;
    get_render_debug_globals()->current_flags = flags;
}

c_render_debug_cache_entry_flags_scoper::~c_render_debug_cache_entry_flags_scoper(void)
{
    get_render_debug_globals()->current_flags = m_previous_flags;
}

/* ---------- private code */

static void render_debug_refresh_all_string_references(void)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    for (long entry_index = 0; entry_index < render_debug_globals->cache_count; entry_index++)
    {
        s_cache_entry * entry = &render_debug_globals->cache_entries[entry_index];
        render_debug_refresh_string_references(entry);
    }
}

static void render_debug_refresh_string_references(s_cache_entry * entry)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    long * string_index = NULL;

    switch (entry->type)
    {
    case _cache_entry_type_string:
        string_index = &entry->string.string_index;
        break;
    case _cache_entry_type_string_at_point:
        string_index = &entry->string_at_point.string_index;
        break;
    default:
        break;
    }

    if (string_index != NULL)
    {
        *string_index = render_debug_add_cache_string(&render_debug_globals->cache_string[*string_index]);
    }
}

static void render_debug_age_and_clear_expired_cache_entries(c_enum<e_render_debug_context, unsigned char, _render_debug_context_game_tick, k_render_debug_context_count> context, float dt)
{
    s_render_debug_globals * render_debug_globals;
    long dest_index;
    render_debug_globals = get_render_debug_globals();
    dest_index = 0;

    for (long read_index = 0; read_index < render_debug_globals->cache_count; read_index++)
    {
        s_cache_entry * entry = &render_debug_globals->cache_entries[read_index];
        bool keep = true;

        if (entry->context == context)
        {
            render_debug_age_cache_entry(entry, dt);
            keep = entry->remaining_time > 0.0f;
        }

        if (keep)
        {
            s_cache_entry * dest = &render_debug_globals->cache_entries[dest_index];
            *dest = *entry;
            dest_index++;
        }
    }

    render_debug_globals->cache_count = static_cast<short>(dest_index);
}

static void render_debug_age_cache_entry(s_cache_entry * entry, float dt)
{
    if (entry->flags.test(_render_debug_cache_entry_flag_fade_alpha))
    {
        bool valid_color = true;
        argb_color * colors[2] = { NULL };

        switch (entry->type)
        {
        case _cache_entry_type_circle:
            colors[0] = &entry->circle.color;
            break;
        case _cache_entry_type_point:
            colors[0] = &entry->point.color;
            break;
        case _cache_entry_type_line:
            colors[0] = &entry->line.color0;
            colors[1] = &entry->line.color1;
            break;
        case _cache_entry_type_line2d:
            colors[0] = &entry->line2d.color0;
            colors[1] = &entry->line2d.color1;
            break;
        case _cache_entry_type_sphere:
        case _cache_entry_type_sphere_filled:
            colors[0] = &entry->sphere.color;
            break;
        case _cache_entry_type_cylinder:
            colors[0] = &entry->cylinder.color;
            break;
        case _cache_entry_type_pill:
        case _cache_entry_type_pill_filled:
            colors[0] = &entry->pill.color;
            break;
        case _cache_entry_type_box:
        case _cache_entry_type_box_outline:
            colors[0] = &entry->box.color;
            break;
        case _cache_entry_type_triangle:
            colors[0] = &entry->triangle.color;
            break;
        case _cache_entry_type_string:
            valid_color = false;
            break;
        case _cache_entry_type_string_at_point:
            colors[0] = &entry->string_at_point.color;
            break;
        case _cache_entry_type_box2d_outline:
            colors[0] = &entry->box2d_outline.color;
            break;
        case _cache_entry_type_screenspace_quad:
            valid_color = false;
            break;
        default:
            valid_color = false;
            break;
        }

        if (valid_color)
        {
            float frames_remaining = entry->remaining_time / real_max(dt, 0.001f);
            float alpha_scale;
            alpha_scale = 1.0f / real_max(frames_remaining, 0.001f);
            alpha_scale = real_pin_0_1(alpha_scale);
            for (long i = 0; i < NUMBEROF(colors); i++)
            {
                if (colors[i] != NULL)
                {
                    colors[i]->alpha -= colors[i]->alpha * alpha_scale;
                    colors[i]->alpha = real_pin_0_1(colors[i]->alpha);
                    if (colors[i]->alpha < 1.0f)
                    {
                        entry->layer = _cache_layer_transparent;
                    }
                    else
                    {
                        entry->layer = _cache_layer_opaque;
                    }
                }
            }
        }
    }

    if (!g_render_debug_pause_aging)
    {
        entry->remaining_time -= dt;
    }
}

static bool render_debug_cache_sort_function(void const * p0, void const * p1, void const * user_data)
{
    (void)user_data;

    s_cache_entry const * entry0 = static_cast<s_cache_entry const *>(p0);
    s_cache_entry const * entry1 = static_cast<s_cache_entry const *>(p1);

    if (entry0->layer < entry1->layer)
    {
        return false;
    }
    else if (entry0->layer > entry1->layer)
    {
        return true;
    }

    assert_tag_debug_untracked_jul_11_2011(3023, VALID_INDEX(entry0->type, NUMBEROF(type_list)));

    if (type_list[entry0->type] < type_list[entry1->type])
    {
        return false;
    }
    else if (type_list[entry0->type] > type_list[entry1->type])
    {
        return true;
    }

    if (entry0->sort_key < entry1->sort_key)
    {
        return false;
    }
    else if (entry0->sort_key > entry1->sort_key)
    {
        return true;
    }

    return false;
}

static void render_debug_cache_sort(void)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    if (render_debug_globals->cache_count > 0)
    {
        qsort_elements(render_debug_globals->cache_entries, render_debug_globals->cache_count, sizeof(s_cache_entry), render_debug_cache_sort_function, NULL);
    }
}

static void render_debug_cache_draw(bool render_game_tick_cache)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();

    if (render_debug_globals->cache_count > 0)
    {
        long current_layer = 0;
        long current_type = 0;
        long draw_count = 0;

        assert_tag_debug_untracked_jul_11_2011(3072, !render_debug_globals->drawing_cached_geometry);
        render_debug_globals->drawing_cached_geometry = true;

        e_alpha_blend_mode layer_alpha_blend_modes[k_cache_layer_count];
        layer_alpha_blend_modes[_cache_layer_opaque] = _alpha_blend_opaque;
        layer_alpha_blend_modes[_cache_layer_transparent] = _alpha_blend_alpha_blend;

        assert_tag_debug_untracked_jul_11_2011(3083, VALID_COUNT(render_debug_globals->cache_count, NUMBEROF(render_debug_globals->cache_entries)));

        for (long entry_index = 0; entry_index < render_debug_globals->cache_count; entry_index++)
        {
            s_cache_entry const * entry = &render_debug_globals->cache_entries[entry_index];

            if (entry->layer != current_layer)
            {
                current_layer = entry->layer;
                if (VALID_INDEX(current_layer, NUMBEROF(layer_alpha_blend_modes)))
                {
                    c_rasterizer_states::set_alpha_blend_mode(layer_alpha_blend_modes[current_layer]);
                }
                else
                {
                    generate_event(_event_warning, "render:debug: unknown debug render cache layer %d!!!", current_layer);
                }
            }

            if (type_list[entry->type] != current_type)
            {
                assert_tag_debug_untracked_jul_11_2011(3106, VALID_INDEX(entry->type, NUMBEROF(type_list)));
                current_type = type_list[entry->type];
                draw_count = 0;
            }
            draw_count++;

            {
                bool is_visible = true;
                switch (entry->type)
                {
                case _cache_entry_type_circle:
                case _cache_entry_type_point:
                case _cache_entry_type_line:
                case _cache_entry_type_sphere:
                case _cache_entry_type_sphere_filled:
                case _cache_entry_type_cylinder:
                case _cache_entry_type_pill:
                case _cache_entry_type_pill_filled:
                case _cache_entry_type_box:
                case _cache_entry_type_box_outline:
                case _cache_entry_type_triangle:
                case _cache_entry_type_string_at_point:
                    is_visible = !render_game_tick_cache;
                    break;
                case _cache_entry_type_line2d:
                case _cache_entry_type_string:
                case _cache_entry_type_box2d_outline:
                case _cache_entry_type_screenspace_quad:
                    is_visible = render_game_tick_cache;
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(3141, "unreachable");
                    break;
                }

                if (is_visible)
                {
                    switch (entry->type)
                    {
                    case _cache_entry_type_circle:
                        render_debug_circle(true, &entry->circle.plane, entry->circle.projection_axis, entry->circle.projection_sign, &entry->circle.center, entry->circle.radius, &entry->circle.color, entry->circle.offset);
                        break;
                    case _cache_entry_type_point:
                        render_debug_point(true, &entry->point.point, entry->point.size, &entry->point.color);
                        break;
                    case _cache_entry_type_line:
                        render_debug_line_shaded(true, &entry->line.point0, &entry->line.point1, &entry->line.color0, &entry->line.color1);
                        break;
                    case _cache_entry_type_line2d:
                        render_debug_line2d_shaded(&entry->line2d.point0, &entry->line2d.point1, &entry->line2d.color0, &entry->line2d.color1);
                        break;
                    case _cache_entry_type_sphere:
                        render_debug_sphere(true, &entry->sphere.center, entry->sphere.radius, &entry->sphere.color);
                        break;
                    case _cache_entry_type_sphere_filled:
                        render_debug_sphere_filled(true, &entry->sphere.center, entry->sphere.radius, &entry->sphere.color);
                        break;
                    case _cache_entry_type_cylinder:
                        render_debug_beveled_cylinder(true, &entry->cylinder.base, &entry->cylinder.height, entry->cylinder.radius, entry->cylinder.bevel_size, &entry->cylinder.color);
                        break;
                    case _cache_entry_type_pill:
                        render_debug_pill(true, &entry->pill.base, &entry->pill.height, entry->pill.radius, &entry->pill.color);
                        break;
                    case _cache_entry_type_pill_filled:
                        render_debug_pill_filled(true, &entry->pill.base, &entry->pill.height, entry->pill.radius, &entry->pill.color);
                        break;
                    case _cache_entry_type_box:
                        render_debug_box(true, &entry->box.bounds, &entry->box.color);
                        break;
                    case _cache_entry_type_box_outline:
                        render_debug_box_outline(true, &entry->box.bounds, &entry->box.color);
                        break;
                    case _cache_entry_type_triangle:
                        render_debug_triangle(true, &entry->triangle.point0, &entry->triangle.point1, &entry->triangle.point2, &entry->triangle.color);
                        break;
                    case _cache_entry_type_string:
                        render_debug_string_immediate(entry->string.force_simple_font, entry->string.tab_stops, entry->string.tab_stop_count, &render_debug_globals->cache_string[entry->string.string_index]);
                        break;
                    case _cache_entry_type_string_at_point:
                        render_debug_string_at_point_immediate(&entry->string_at_point.point, &render_debug_globals->cache_string[entry->string_at_point.string_index], &entry->string_at_point.color, entry->string_at_point.perspective_scale, entry->string_at_point.force_simple_font);
                        break;
                    case _cache_entry_type_box2d_outline:
                        render_debug_box2d_outline(true, &entry->box2d_outline.bounds, &entry->box2d_outline.color);
                        break;
                    case _cache_entry_type_screenspace_quad:
                        render_debug_screenspace_quad(true, entry->screenspace_quad.points, entry->screenspace_quad.colors);
                        break;
                    default:
                        halt_tag_debug_untracked_jul_11_2011(3165, "halt()");
                        break;
                    }
                }
            }
        }

        render_debug_globals->drawing_cached_geometry = false;
    }
}

static bool render_debug_cache_currently_drawing(void)
{
    s_render_debug_globals const * render_debug_globals = get_render_debug_globals();
    return render_debug_globals->drawing_cached_geometry;
}

static bool render_debug_draw_immediately(argb_color const * color)
{
    bool draw_immediate = false;
    if (render_debug_allowed_in_current_thread() && render_debug_active() && g_render_debug_globals->current_duration == 0.0f)
    {
        if (color == NULL)
        {
            draw_immediate = true;
        }
        else if (render_debug_cache_currently_drawing())
        {
            draw_immediate = true;
        }
        else
        {
            draw_immediate = color->alpha >= 1.0f;
        }
    }
    return draw_immediate;
}

static s_cache_entry * render_debug_allocate_cache_entry(void)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    s_cache_entry * entry = NULL;

    if (static_cast<unsigned int>(render_debug_globals->cache_count) < MAXIMUM_DEBUG_CACHE_COUNT)
    {
        entry = &render_debug_globals->cache_entries[render_debug_globals->cache_count];
        render_debug_globals->cache_count++;
    }
    else
    {
        static bool warned = false;
        if (!warned)
        {
            generate_event(_event_error, "render:debug: Render debug cache overflow - some things will not draw.");
            warned = true;
        }
    }

    return entry;
}

static void render_debug_free_last_cache_entry(s_cache_entry * entry_to_free)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    long last_allocated_cache_entry = render_debug_globals->cache_count - 1;
    assert_tag_debug_untracked_jul_11_2011(3246, entry_to_free == &render_debug_globals->cache_entries[last_allocated_cache_entry]);
    render_debug_globals->cache_count -= 1;
}

static void render_debug_update_cache_entry_main_thread(s_cache_entry * entry)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    entry->remaining_time = render_debug_globals->current_duration;
    entry->flags = render_debug_globals->current_flags;
    if (render_debug_globals->inside_game_tick)
    {
        entry->context = _render_debug_context_game_tick;
    }
    else
    {
        entry->context = _render_debug_context_render_frame;
    }
    if (render_debug_globals->group_level > 0)
    {
        entry->sort_key = render_debug_globals->group_key;
    }
    else
    {
        entry->sort_key = 0.0f;
    }
}

static long render_debug_add_cache_string(char const * string)
{
    s_render_debug_globals * render_debug_globals = get_render_debug_globals();
    long str_index = NONE;
    long str_len = csstrnlen(string, (MAXIMUM_CACHE_STRING_LENGTH + 1) / 2 - 1);

    if (render_debug_globals->cache_string_length + str_len >= MAXIMUM_CACHE_STRING_LENGTH)
    {
        render_debug_globals->cache_string_length = 0;
    }

    str_index = render_debug_globals->cache_string_length;
    csstrnzcpy(&render_debug_globals->cache_string[str_index], string, str_len + 1);
    render_debug_globals->cache_string_length += str_len + 1;
    assert_tag_debug_untracked_jul_11_2011(3574, render_debug_globals->cache_string_length <=MAXIMUM_CACHE_STRING_LENGTH);

    return str_index;
}

static float build_height_matrix(real_point3d const * base, vector3d const * height, real_matrix4x3 * matrix)
{
    matrix->scale = 1.0f;
    matrix->up = *height;
    perpendicular3d(&matrix->up, &matrix->left);

    float height_magnitude = normalize3d(&matrix->up);
    normalize3d(&matrix->left);

    cross_product3d(&matrix->left, &matrix->up, &matrix->forward);
    matrix->position = *base;

    return height_magnitude;
}

collision_result::collision_result(void) :
    bsp(),
    global_material_type()
{
}

c_global_material_type::c_global_material_type(void) :
    m_index(NONE)
{
}

void render_debug_spray(void (* collision_proc)(collision_result *, void *), s_collision_test_flags collision_flags, long x_count, long y_count, void * context)
{
    float const k_collision_debug_length = 100.0f;
    assert_tag_debug_untracked_jul_11_2011(765, collision_proc);

    real_matrix4x3 camera;
    c_view_stack::top()->get_matrix(&camera);

    vector3d basis[3];

    {
        render_projection const * projection = c_view_stack::top()->get_rasterizer_projection();
        real_rectangle2d bounds = projection->projection_bounds;
        bounds.x0 /= 2.0f;
        bounds.x1 /= 2.0f;
        bounds.y0 /= 2.0f;
        bounds.y1 /= 2.0f;

        set_real_vector3d(&basis[0], k_collision_debug_length * (bounds.x1 - bounds.x0) / static_cast<float>(x_count), 0.0f, 0.0f);
        set_real_vector3d(&basis[1], 0.0f, k_collision_debug_length * (bounds.y1 - bounds.y0) / static_cast<float>(y_count), 0.0f);
        set_real_vector3d(&basis[2], k_collision_debug_length * bounds.x0, k_collision_debug_length * bounds.y0, -k_collision_debug_length);

        matrix4x3_transform_vector(&projection->view_to_world, &basis[0], &basis[0]);
        matrix4x3_transform_vector(&projection->view_to_world, &basis[1], &basis[1]);
        matrix4x3_transform_vector(&projection->view_to_world, &basis[2], &basis[2]);
    }

    short step_y;
    short horiz_idx;
    for (step_y = 0; step_y < y_count; step_y++)
    {
        for (horiz_idx = 0; horiz_idx < x_count; horiz_idx++)
        {
            collision_result collision;
            vector3d cast_direction;
            cast_direction.i = static_cast<float>(horiz_idx) * basis[0].i + static_cast<float>(step_y) * basis[1].i + basis[2].i;
            cast_direction.j = static_cast<float>(horiz_idx) * basis[0].j + static_cast<float>(step_y) * basis[1].j + basis[2].j;
            cast_direction.k = static_cast<float>(horiz_idx) * basis[0].k + static_cast<float>(step_y) * basis[1].k + basis[2].k;

            if (collision_test_vector(collision_flags, &camera.position, &cast_direction, NONE, NONE, &collision))
            {
                collision_proc(&collision, context);
            }
        }
    }
}

void render_debug_ellipse(bool immediate, real_point3d const * center, vector3d const * normal, vector3d const * forward, float major_radius, float minor_radius, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(974, center != NULL);
    assert_tag_debug_untracked_jul_11_2011(975, normal != NULL);
    assert_tag_debug_untracked_jul_11_2011(976, forward != NULL);

    real_matrix4x3 transform;
    transform.forward = *forward;
    transform.up = *normal;
    cross_product3d(&transform.up, &transform.forward, &transform.left);
    normalize3d(&transform.left);
    transform.position = *center;
    transform.scale = 1.0f;
    assert_valid_real_matrix4x3(985, &transform);

    {
        real_point2d points[CIRCLE_DIVISIONS + 1];
        render_debug_build_ellipse_points(major_radius, minor_radius, points, NUMBEROF(points));

        for (long segment_index = 1; segment_index < CIRCLE_DIVISIONS + 1; segment_index++)
        {
            real_point3d p0;
            real_point3d p1;
            set_real_point3d(&p0, points[segment_index - 1].x, points[segment_index - 1].y, 0.0f);
            set_real_point3d(&p1, points[segment_index].x, points[segment_index].y, 0.0f);
            matrix4x3_transform_point(&transform, &p0, &p0);
            matrix4x3_transform_point(&transform, &p1, &p1);
            render_debug_line(immediate, &p0, &p1, color);
        }
    }
}

void render_debug_sphere_filled(bool immediate, real_point3d const * center, float radius, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1491, center);
    assert_tag_debug_untracked_jul_11_2011(1492, color);

    if (render_debug_draw_immediately(color))
    {
        if (render_sphere_visible(center, radius) != 0)
        {
            long const ring_count = 8;
            long const num_segments = 16;
            float ring_delta = k_pi / 8.0f;
            float lon_step = static_cast<float>(k_pi * 2.0) / 16.0f;

            for (long band_index = 0; band_index < ring_count; band_index++)
            {
                float sin_ring0 = sin(static_cast<float>(band_index) * ring_delta);
                float cos_ring0 = cos(static_cast<float>(band_index) * ring_delta);
                float s_phi1 = sin(static_cast<float>(band_index + 1) * ring_delta);
                float cos_r1 = cos(static_cast<float>(band_index + 1) * ring_delta);

                for (long slice_index = 0; slice_index < num_segments; slice_index++)
                {
                    float sin_seg0 = sin(static_cast<float>(slice_index) * lon_step);
                    float cs0 = cos(static_cast<float>(slice_index) * lon_step);
                    float sin_theta1 = sin(static_cast<float>(slice_index + 1) * lon_step);
                    float cos_s1 = cos(static_cast<float>(slice_index + 1) * lon_step);

                    real_point3d p0;
                    real_point3d p1;
                    real_point3d p2;
                    real_point3d p3;

                    set_real_point3d(&p0, center->x + sin_ring0 * sin_seg0 * radius, center->y + cos_ring0 * radius, center->z + sin_ring0 * cs0 * radius);
                    set_real_point3d(&p1, center->x + sin_ring0 * sin_theta1 * radius, center->y + cos_ring0 * radius, center->z + sin_ring0 * cos_s1 * radius);
                    set_real_point3d(&p2, center->x + s_phi1 * sin_seg0 * radius, center->y + cos_r1 * radius, center->z + s_phi1 * cs0 * radius);
                    set_real_point3d(&p3, center->x + s_phi1 * sin_theta1 * radius, center->y + cos_r1 * radius, center->z + s_phi1 * cos_s1 * radius);

                    render_debug_triangle(immediate, &p0, &p1, &p2, color);
                    render_debug_triangle(immediate, &p2, &p1, &p3, color);
                }
            }
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_sphere_filled, center, radius, color);
    }
}

void render_debug_pill_filled(bool immediate, real_point3d const * base, vector3d const * height, float radius, argb_color const * color)
{
    assert_tag_debug_untracked_jul_11_2011(1677, base);
    assert_tag_debug_untracked_jul_11_2011(1678, height);
    assert_tag_debug_untracked_jul_11_2011(1679, color);

    if (render_debug_draw_immediately(color))
    {
        real_point3d center_pt;
        point_from_line3d(base, height, 0.5f, &center_pt);
        float bounding_radius = 0.5f * magnitude3d(height) + radius;

        if (render_sphere_visible(&center_pt, bounding_radius) != 0)
        {
            long const num_bands = 8;
            long const segments = 16;
            float phi_step = k_pi / 8.0f;
            float lon_step = static_cast<float>(k_pi * 2.0) / 16.0f;

            real_matrix4x3 matrix;
            matrix = *global_identity4x3;
            float length = 0.0f;
            matrix.up = *height;
            length = normalize3d(&matrix.up);

            cross_product3d(global_up3d, &matrix.up, &matrix.left);
            if (normalize3d(&matrix.left) < k_real_epsilon)
            {
                cross_product3d(&matrix.up, global_forward3d, &matrix.left);
            }
            cross_product3d(&matrix.left, &matrix.up, &matrix.forward);
            matrix.position = *base;

            for (long ring_index = 0; ring_index < num_bands; ring_index++)
            {
                float sin_phi0 = sin(static_cast<float>(ring_index) * phi_step);
                float c_ring0 = cos(static_cast<float>(ring_index) * phi_step);
                float sin_ring1 = sin(static_cast<float>(ring_index + 1) * phi_step);
                float cr1 = cos(static_cast<float>(ring_index + 1) * phi_step);
                float z_base = (ring_index < 4) ? length : 0.0f;

                for (long segment_index = 0; segment_index < segments; segment_index++)
                {
                    float sin_theta0 = sin(static_cast<float>(segment_index) * lon_step);
                    float cos_s0 = cos(static_cast<float>(segment_index) * lon_step);
                    float sin_theta1 = sin(static_cast<float>(segment_index + 1) * lon_step);
                    float c_seg1 = cos(static_cast<float>(segment_index + 1) * lon_step);

                    real_point3d face_pts[4];
                    set_real_point3d(&face_pts[0], sin_phi0 * cos_s0 * radius, sin_phi0 * sin_theta0 * radius, z_base + c_ring0 * radius);
                    set_real_point3d(&face_pts[1], sin_phi0 * c_seg1 * radius, sin_phi0 * sin_theta1 * radius, z_base + c_ring0 * radius);
                    set_real_point3d(&face_pts[2], sin_ring1 * cos_s0 * radius, sin_ring1 * sin_theta0 * radius, z_base + cr1 * radius);
                    set_real_point3d(&face_pts[3], sin_ring1 * c_seg1 * radius, sin_ring1 * sin_theta1 * radius, z_base + cr1 * radius);

                    matrix4x3_transform_points(&matrix, 4, face_pts, face_pts);
                    render_debug_triangle(immediate, &face_pts[0], &face_pts[1], &face_pts[2], color);
                    render_debug_triangle(immediate, &face_pts[2], &face_pts[1], &face_pts[3], color);
                }
            }

            for (long segment_index = 0; segment_index < segments; segment_index++)
            {
                float sin_theta0 = sin(static_cast<float>(segment_index) * lon_step);
                float cos_s0 = cos(static_cast<float>(segment_index) * lon_step);
                float sin_theta1 = sin(static_cast<float>(segment_index + 1) * lon_step);
                float c_seg1 = cos(static_cast<float>(segment_index + 1) * lon_step);

                real_point3d face_pts[4];
                set_real_point3d(&face_pts[0], cos_s0 * radius, sin_theta0 * radius, length);
                set_real_point3d(&face_pts[1], c_seg1 * radius, sin_theta1 * radius, length);
                set_real_point3d(&face_pts[2], cos_s0 * radius, sin_theta0 * radius, 0.0f);
                set_real_point3d(&face_pts[3], c_seg1 * radius, sin_theta1 * radius, 0.0f);

                matrix4x3_transform_points(&matrix, 4, face_pts, face_pts);
                render_debug_triangle(immediate, &face_pts[0], &face_pts[1], &face_pts[2], color);
                render_debug_triangle(immediate, &face_pts[2], &face_pts[1], &face_pts[3], color);
            }
        }
    }
    else
    {
        render_debug_add_cache_entry(_cache_entry_type_pill_filled, base, height, radius, color);
    }
}

void render_debug_box_outline_unclipped(bool immediate, real_rectangle3d const * bounds, argb_color const * color)
{
    long distance = 0;

    real_matrix4x3 camera_xform;
    real_point3d cube_corners[8];
    c_view_stack::top()->get_matrix(&camera_xform);

    assert_tag_debug_untracked_jul_11_2011(1959, bounds);

    cube_corners[0].x = bounds->x0;
    cube_corners[0].y = bounds->y0;
    cube_corners[0].z = bounds->z0;
    cube_corners[1].x = bounds->x1;
    cube_corners[1].y = bounds->y0;
    cube_corners[1].z = bounds->z0;
    cube_corners[2].x = bounds->x0;
    cube_corners[2].y = bounds->y1;
    cube_corners[2].z = bounds->z0;
    cube_corners[3].x = bounds->x1;
    cube_corners[3].y = bounds->y1;
    cube_corners[3].z = bounds->z0;
    cube_corners[4].x = bounds->x0;
    cube_corners[4].y = bounds->y0;
    cube_corners[4].z = bounds->z1;
    cube_corners[5].x = bounds->x1;
    cube_corners[5].y = bounds->y0;
    cube_corners[5].z = bounds->z1;
    cube_corners[6].x = bounds->x0;
    cube_corners[6].y = bounds->y1;
    cube_corners[6].z = bounds->z1;
    cube_corners[7].x = bounds->x1;
    cube_corners[7].y = bounds->y1;
    cube_corners[7].z = bounds->z1;

    vector3d to_corners[8];
    long corner_index;

    for (corner_index = 0; corner_index < 8; corner_index++)
    {
        vector_from_points3d(&camera_xform.position, &cube_corners[corner_index], &to_corners[corner_index]);
        distance = static_cast<long>(MAX(static_cast<float>(distance), magnitude3d(&to_corners[corner_index])));
    }

    float z_far = c_view_stack::top()->get_rasterizer_camera()->z_far;
    if (static_cast<float>(distance) > 0.5f * z_far)
    {
        float scale = 0.5f * z_far / static_cast<float>(distance);
        for (corner_index = 0; corner_index < 8; corner_index++)
        {
            point_from_line3d(&camera_xform.position, &to_corners[corner_index], scale, &cube_corners[corner_index]);
        }
    }

    render_debug_line(immediate, &cube_corners[0], &cube_corners[1], color);
    render_debug_line(immediate, &cube_corners[1], &cube_corners[3], color);
    render_debug_line(immediate, &cube_corners[3], &cube_corners[2], color);
    render_debug_line(immediate, &cube_corners[2], &cube_corners[0], color);

    render_debug_line(immediate, &cube_corners[4], &cube_corners[5], color);
    render_debug_line(immediate, &cube_corners[5], &cube_corners[7], color);
    render_debug_line(immediate, &cube_corners[7], &cube_corners[6], color);
    render_debug_line(immediate, &cube_corners[6], &cube_corners[4], color);

    render_debug_line(immediate, &cube_corners[0], &cube_corners[4], color);
    render_debug_line(immediate, &cube_corners[1], &cube_corners[5], color);
    render_debug_line(immediate, &cube_corners[2], &cube_corners[6], color);
    render_debug_line(immediate, &cube_corners[3], &cube_corners[7], color);
}

void render_debug_convex_shape(bool immediate, plane3d const * planes, long plane_count, real_point3d const * center, argb_color const * color)
{
    static float scale = 1.0f;
    for (long i = 0; i < plane_count; i++)
    {
        for (long j = i + 1; j < plane_count; j++)
        {
            real_point3d pt;
            vector3d direction;
            if (line_from_planes3d(&planes[i], &planes[j], &pt, &direction))
            {
                struct { float lower; float upper; } t_bounds;
                t_bounds.lower = k_real_min;
                t_bounds.upper = __FLT_MAX__;
                for (long k = 0; k < plane_count; k++)
                {
                    if (k != i && k != j)
                    {
                        float denom = dot_product3d(&planes[k].n, &direction);
                        if (fabs(denom) > k_real_epsilon)
                        {
                            float t = -plane3d_distance_to_point(&planes[k], &pt) / denom;
                            if (denom < 0.0f)
                            {
                                t_bounds.upper = CEILING(t_bounds.upper, t);
                            }
                            else
                            {
                                t_bounds.lower = MAX(t_bounds.lower, t);
                            }
                        }
                        else if (dot_product3d(&planes[k].n, reinterpret_cast<vector3d const *>(&pt)) - planes[k].d < 0.0f)
                        {
                            t_bounds.upper = t_bounds.lower;
                            break;
                        }
                    }
                }

                if (t_bounds.upper > t_bounds.lower)
                {
                    real_point3d v1;
                    real_point3d v0;
                    point_from_line3d(&pt, &direction, t_bounds.lower, &v0);
                    point_from_line3d(&pt, &direction, t_bounds.upper, &v1);
                    point_from_line3d(center, reinterpret_cast<vector3d const *>(&v0), scale, &v0);
                    point_from_line3d(center, reinterpret_cast<vector3d const *>(&v1), scale, &v1);
                    render_debug_line(immediate, &v0, &v1, color);
                }
            }
        }
    }
}

void render_debug_line_strip(real_point3d const * p0, real_point3d const * p1, short point_count, argb_color const * color0, argb_color const * color1, bool closed)
{
    assert_tag_debug_untracked_jul_11_2011(2131, point_count>=2);

    for (long i = 0; i < point_count - 1; i++)
    {
        render_debug_quadrilateral(true, &p0[i], &p0[i + 1], &p1[i + 1], &p1[i], color0);
    }

    if (closed)
    {
        render_debug_quadrilateral(true, &p0[point_count - 1], &p0[0], &p1[0], &p1[point_count - 1], color0);
    }

    if (color1 != NULL)
    {
        for (long i = 0; i < point_count - 1; i++)
        {
            render_debug_line(true, &p0[i], &p0[i + 1], color1);
            render_debug_line(true, &p1[i], &p1[i + 1], color1);
        }

        if (closed)
        {
            render_debug_line(true, &p0[point_count - 1], &p0[0], color1);
            render_debug_line(true, &p1[point_count - 1], &p1[0], color1);
        }
    }
}

void render_arrow(real_point3d const * start, vector3d const * direction, float length, argb_color const * color, bool immediate)
{
    real_point3d p;
    for (short i = 1; i < 3; i++)
    {
        point_from_line3d(start, direction, length - (static_cast<float>(i) * length) / 20.0f, &p);
        render_debug_sphere(true, &p, (static_cast<float>(i) * length) / 40.0f, color);
    }

    if (immediate)
    {
        for (short i = 1; i < 3; i++)
        {
            point_from_line3d(start, direction, (static_cast<float>(i) * length) / 20.0f, &p);
            render_debug_sphere(true, &p, (static_cast<float>(i) * length) / 40.0f, color);
        }
    }

    render_debug_vector(true, start, direction, length, color);
}

void render_pretty_arrow(real_point3d const * start, real_point3d const * end, vector3d const * up, float scale, float width, float head_scale, argb_color const * color, bool immediate)
{
    real_point3d shaft_start = *start;
    float head_size = (head_scale * 2.0f) * width;

    vector3d axis;
    vector_from_points3d(start, end, &axis);
    normalize3d(&axis);

    real_point3d arrow_head;
    point_from_line3d(end, &axis, -head_size, &arrow_head);

    real_point3d head_points[3];
    point_from_line3d(&arrow_head, up, ((head_scale * 3.0f) * width) / 2.0f, &head_points[0]);
    point_from_line3d(&arrow_head, up, ((-head_scale * 3.0f) * width) / 2.0f, &head_points[1]);
    point_from_line3d(&arrow_head, &axis, head_size, &head_points[2]);
    render_debug_triangle(true, &head_points[0], &head_points[1], &head_points[2], color);

    if (immediate)
    {
        float end_length = (head_scale * 2.0f) * scale;
        point_from_line3d(start, &axis, end_length, &shaft_start);

        point_from_line3d(&shaft_start, up, ((head_scale * 3.0f) * scale) / 2.0f, &head_points[0]);
        point_from_line3d(&shaft_start, up, ((-head_scale * 3.0f) * scale) / 2.0f, &head_points[1]);
        point_from_line3d(&shaft_start, &axis, -end_length, &head_points[2]);
        render_debug_triangle(true, &head_points[0], &head_points[1], &head_points[2], color);
    }

    real_point3d body_points[4];
    point_from_line3d(&arrow_head, up, width / 2.0f, &body_points[0]);
    point_from_line3d(&arrow_head, up, -width / 2.0f, &body_points[1]);
    point_from_line3d(&shaft_start, up, -scale / 2.0f, &body_points[2]);
    point_from_line3d(&shaft_start, up, scale / 2.0f, &body_points[3]);
    render_debug_quadrilateral(true, &body_points[0], &body_points[1], &body_points[2], &body_points[3], color);
}

void render_2D_arrow(real_point3d const * start, real_point3d const * end, vector3d const * up, float width, float head_scale, argb_color const * color, bool immediate)
{
    (void)immediate;
    vector3d line_dir;
    vector_from_points3d(start, end, &line_dir);

    width = static_cast<float>(PIN(width, 0.0f, 1.0));
    head_scale = static_cast<float>(PIN(head_scale, 0.0f, 1.0));

    vector3d tangent;
    cross_product3d(&line_dir, up, &tangent);
    normalize3d(&tangent);

    real_point3d left_start;
    real_point3d tail_r;
    point_from_line3d(start, &tangent, head_scale / 4.0f, &left_start);
    point_from_line3d(start, &tangent, -head_scale / 4.0f, &tail_r);

    real_point3d left_head;
    real_point3d neck1;
    point_from_line3d(&tail_r, &line_dir, 1.0f - width, &left_head);
    point_from_line3d(&left_start, &line_dir, 1.0f - width, &neck1);

    render_debug_line(true, &tail_r, &left_start, color);
    render_debug_line(true, &tail_r, &left_head, color);
    render_debug_line(true, &left_start, &neck1, color);

    real_point3d left_corner;
    real_point3d tip_right;
    point_from_line3d(&left_head, &tangent, -head_scale / 4.0f, &left_corner);
    point_from_line3d(&neck1, &tangent, head_scale / 4.0f, &tip_right);

    render_debug_line(true, &left_head, &left_corner, color);
    render_debug_line(true, &neck1, &tip_right, color);
    render_debug_line(true, &left_corner, end, color);
    render_debug_line(true, &tip_right, end, color);
}

void render_debug_snowcone_outline(bool immediate, real_point3d const * apex, vector3d const * axis, float length, float angle, argb_color const * color)
{
    float disc_dist = length * cos(angle);
    long const num_wedges = 10;
    real_point3d cap_pt;
    real_point3d base_circle[num_wedges];
    render_debug_cone_build_points(apex, axis, disc_dist, angle, &cap_pt, base_circle, num_wedges);
    render_debug_cone_outline_from_points(immediate, apex, base_circle, num_wedges, color);

    long tier_count = static_cast<long>((10.0f * angle) / k_half_circle);
    float curr_angle = angle;
    float rad_step = -angle / static_cast<float>(tier_count);
    real_point3d * last_ring = base_circle;
    real_point3d ring1[num_wedges];
    real_point3d * next_ring = ring1;

    for (long ring = 0; ring < tier_count - 1; ring++)
    {
        float n_angle = curr_angle + rad_step;
        float n_dist = length * cos(n_angle);
        render_debug_cone_build_points(apex, axis, n_dist, n_angle, &cap_pt, next_ring, num_wedges);

        for (long i = 0; i < num_wedges; i++)
        {
            long next = (i + 1) % num_wedges;
            render_debug_line(immediate, &last_ring[i], &next_ring[i], color);
            render_debug_line(immediate, &next_ring[i], &next_ring[next], color);
        }

        curr_angle = n_angle;
        real_point3d * tmp = last_ring;
        last_ring = next_ring;
        next_ring = tmp;
    }

    real_point3d tip_end;
    point_from_line3d(apex, axis, length, &tip_end);
    for (long i = 0; i < 10; i++)
    {
        render_debug_line(immediate, &last_ring[i], &tip_end, color);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
