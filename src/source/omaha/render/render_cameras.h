#pragma once
#ifndef __RENDER_CAMERAS_H__
#define __RENDER_CAMERAS_H__

/* ---------- headers */

#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"

#include "omaha\render\camera_fx_settings.h"

/* ---------- definitions */

struct s_observer_result;
class c_view_stack;

struct render_camera
{
    real_point3d position; // 0x00
    vector3d forward; // 0x0C
    vector3d up; // 0x18
    bool mirrored; // 0x24
    unsigned char pad25[3]; // 0x25
    float vertical_field_of_view; // 0x28
    float field_of_view_scale; // 0x2C
    short_rectangle2d window_pixel_bounds; // 0x30
    short_rectangle2d window_title_safe_pixel_bounds; // 0x38
    int16_point2d window_final_location; // 0x40
    short_rectangle2d render_pixel_bounds; // 0x44
    short_rectangle2d render_title_safe_pixel_bounds; // 0x4C
    short_rectangle2d display_pixel_bounds; // 0x54
    float z_near; // 0x5C
    float z_far; // 0x60
    plane3d mirror_plane; // 0x64
    bool enlarge_view; // 0x74
    unsigned char pad75[3]; // 0x75
    real_point2d enlarge_center; // 0x78
    float enlarge_size_x; // 0x80
    float enlarge_size_y; // 0x84
};

struct render_projection
{
    real_matrix4x3 world_to_view; // 0x00
    real_matrix4x3 view_to_world; // 0x34
    real_rectangle2d projection_bounds; // 0x68
    float projection_matrix[4][4]; // 0x78
    vector2d world_to_screen_size; // 0xB8
    float inverse_scale; // 0xC0
};

struct s_window_game_state
{
    unsigned char m_reserved_00[0xDC];
    c_camera_fx_values m_camera_fx_values;
};

struct s_rain_parameters
{
    unsigned char pad_00[0x10];
    long screen_effect_index;
    long screen_effect_index2;
    float screen_effect_weight;
    float screen_effect_weight2;
    unsigned char unknown_20[0x128 - 0x20];
};

class c_player_view
{
public:
    static unsigned long last_static_instance_bsp_mask;
    static s_rain_parameters g_current_view_rain_parameters;
    static c_player_view * get_global_player_view(long player_window_index);
    static c_view_stack * get_view_stack_element(void);
    void restore_to_display_surface(void);

    union
    {
    unsigned char pad0[0xA24];
        struct
        {
            unsigned char m_reserved_00[4];
            s_window_game_state * m_window_game_state;
            float m_render_exposure;
        };
    };
    float m_camera_move_distance;
    unsigned char m_reserved_A28[0x8];

    static c_player_view x_global_player_views[4];
};

/* ---------- prototypes */

extern void render_view_compute_fullscreen_bounds(render_camera * camera);
extern void render_camera_build(render_camera * camera, s_observer_result const * observer);
extern void render_camera_build_with_z_bound(render_camera * camera, s_observer_result const * observer, float z_near, float z_far);

extern bool render_camera_build_viewport_frustum_bounds(render_camera const * camera, real_rectangle2d * frustum_bounds);
extern void render_camera_build_projection(render_camera const * camera, real_rectangle2d const * frustum_bounds, render_projection * projection, float desired_aspect_ratio);
extern void render_set_camera_into_vertex_constants(render_camera const * camera, render_projection const * projection);

#endif // __RENDER_CAMERAS_H__
