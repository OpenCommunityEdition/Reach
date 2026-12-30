#pragma once
#ifndef __USER_INTERFACE_INTERNAL_H__
#define __USER_INTERFACE_INTERNAL_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "omaha\game\players.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_main_menu_music.h"
#include "omaha\math\integer_math.h"
#include "omaha\saved_games\content\content.h"

/* ---------- constants */

enum e_user_interface_show_busy_state
{
    _user_interface_show_busy_state_none = 0,
    _user_interface_show_busy_state_simulation_paused = 1,
    _user_interface_show_busy_state_start_game = 2,
    _user_interface_show_busy_state_end_game_writing_stats = 3,
    _user_interface_show_busy_state_selecting_new_host = 4,
    _user_interface_show_busy_state_connecting_to_new_host = 5,
    _user_interface_show_busy_state_other = 6,
    _user_interface_show_busy_state_loading = 7
};

enum e_online_guide_toast_position
{
    _toast_position_top_right = 2,
    _toast_position_bottom_center = 7
};

enum e_cross_title_launch_type
{
    _cross_title_launch_none = -1,
    _cross_title_launch_dashboard = 0,
    _cross_title_launch_image = 1
};

/* ---------- definitions */

#ifndef __CONTENT_OVERLAPPED_TASKS_H__
struct s_content_cross_title_enumeration_result
{
    s_content_cross_title_enumeration_result(void);

    s_content_item_platform_handle platform_handle;
    unsigned long title_id;
};
#endif

struct s_user_interface_globals
{
    enum e_ui_global_flags
    {
        _render_title_safe_bounds_bit = 0,
        _display_element_bounds_bit = 1,
        _bad_download_bit = 2,
        _defer_storage_device_selector_ui_bit = 3
    };

    s_user_interface_globals(void);
    ~s_user_interface_globals(void);

    c_synchronized_int32 m_flags; // 0x00
    c_synchronized_int32 m_reload_from_persistent_storage_controller_at_next_map_load; // 0x04
    c_synchronized_int32 m_current_milliseconds; // 0x08
    c_synchronized_int32 m_last_event_handled_milliseconds; // 0x0C
    c_synchronized_int32 m_last_scenario_load_time_milliseconds; // 0x10
    long m_show_game_end_scoreboard_at_game_time; // 0x14
    c_synchronized_int32 m_selected_campaign_id; // 0x18
    c_synchronized_int32 m_selected_campaign_map_id; // 0x1C
    c_synchronized_int32 m_selected_campaign_difficulty; // 0x20
    c_user_interface_main_menu_music m_music_manager; // 0x24
    c_synchronized_int32 m_last_fancy_render_time; // 0x4C
    long m_user_interface_shutdown_start_time; // 0x50
    e_cross_title_launch_type m_cross_title_launch_type; // 0x54
    s_content_cross_title_enumeration_result shutdown_content_cross_title_enumeration_result; // 0x58
    long m_active_user_count; // 0x190
    bool m_disable_claw_button_combo_actions; // 0x194
    bool m_campaign_custom_music_warning_shown; // 0x195
};

struct s_safe_bounds
{
    float fraction;
    unsigned long color;
};

struct s_owned_content_item
{
    s_owned_content_item(void);
    s_owned_content_item(e_controller_index controller_index, s_content_item_platform_handle const & platform_handle);
    bool is_valid(void) const;
    s_player_identifier owner;
    s_content_item_platform_handle platform_handle;
};

union argb_color;
union real_point3d;
struct real_matrix4x3;
struct rasterizer_vertex_world;
struct rasterizer_vertex_screen;
struct rasterizer_vertex_transparent;
struct rasterizer_vertex_debug;
enum e_alpha_blend_mode;
enum e_primitive_type;
struct s_content_enumeration_result;
extern void user_interface_content_broadcast_addition_change(e_controller_index controller_index, s_content_enumeration_result const & result);

class c_rasterizer_dynamic_geometry
{
public:
    struct s_rasterizer_dynamic_geometry_user_data;

    static void draw_dynamic_geometry(void (**callback)(s_rasterizer_dynamic_geometry_user_data *), s_rasterizer_dynamic_geometry_user_data * user_data);
    static void * allocate_dynamic_buffer(long size_in_bytes);
    static void kickoff_indexed_dynamic_geometry(e_primitive_type type, unsigned short * indices, unsigned short index_count, void const * vertices);
    static void kickoff_dynamic_geometry(e_primitive_type type, unsigned short vertex_count, void const * vertices);

    static void draw_tesselated_fullscreen_quad_GPU_rect(int rects_x, int rects_y, int target_width, int target_height);
    static void draw_textured_screen_quad(rasterizer_vertex_screen const * vertices, bool strip);
    static void draw_textured_screen_triangle_list(rasterizer_vertex_screen const * vertices, long triangle_count);
    static void draw_textured_screen_quad_list(rasterizer_vertex_screen const * vertices, long quad_count);
    static void draw_worldspace_polygon(rasterizer_vertex_world const * vertices, long vertex_count);
    static void draw_rigid_world_geometry(rasterizer_vertex_transparent const * vertices, long vertex_count, e_alpha_blend_mode alpha_blend_mode, e_primitive_type primitive_type, bool skip_shader_setup, bool use_pixel_shader);
    static void draw_textured_transparent_polygons(rasterizer_vertex_transparent const * vertices, long vertex_count, e_alpha_blend_mode alpha_blend_mode, e_primitive_type primitive_type);
    static void normalize_screenspace_vertices(float one_over_screen_bounds_width, float one_over_screen_bounds_height, float x0, float y0, rasterizer_vertex_screen * vertices, long count);
    static void draw_debug_linestrip2d(int16_point2d const * points, long point_count, unsigned long color);
    static void draw_textured_transparent_quad(rasterizer_vertex_transparent const * vertices, e_alpha_blend_mode alpha_blend_mode);
    static void submit_implicit_sphere_transparent(long shader_index, argb_color const * color, real_matrix4x3 const * transform, float radius, long flags);
    static void submit_implicit_cylinder_transparent(long shader_index, argb_color const * color, real_matrix4x3 const * transform, float radius, float positive_height, float negative_height, long flags);
    static void submit_implicit_box_transparent(long shader_index, argb_color const * color, real_matrix4x3 const * transform, float width, float length, float positive_height, float negative_height, long flags);
    static void draw_fullscreen_quad(int width, int height);
    static void draw_fullscreen_quad(void);
    static void draw_fullscreen_quad_msaa(int width, int height);
    static void draw_screen_quad_with_texture_transform(int width, int height, union real_rectangle2d const * dest_rect, union real_rectangle2d const * src_rect);
    static void draw_fullscreen_quad_with_texture_xform(int width, int height, union real_rectangle2d const * src_rect);
    static void draw_worldspace_polygon(real_point3d const * vertices, long vertex_count);
    static void draw_textured_screen_quad(float x0, float y0, float x1, float y1);
    static void draw_tesselated_fullscreen_quad_GPU(int x_divisions, int y_divisions, int width, int height);
    static void draw_debug_line(real_point3d const & p0, real_point3d const & p1, unsigned long color0, unsigned long color1);
    static void draw_debug_line2d(real_point3d const & p0, real_point3d const & p1, unsigned long color0, unsigned long color1);
    static void draw_debug_line_list_explicit(rasterizer_vertex_debug const * vertices, long line_count, bool enable_zbuffer);
    static void draw_debug_line_list2d_explicit(rasterizer_vertex_debug const * vertices, long line_count);
    static void draw_debug_polygon(rasterizer_vertex_debug const * vertices, long polygon_count, e_primitive_type primitive_type);
    static void draw_debug_polygon2d(rasterizer_vertex_debug const * vertices, long polygon_count, e_primitive_type primitive_type);
    static void implicit_geometry_submit(long player_window_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_INTERNAL_H__
