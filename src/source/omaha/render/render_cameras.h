#pragma once
#ifndef __RENDER_CAMERAS_H__
#define __RENDER_CAMERAS_H__

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\game\players.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"

#include "omaha\render\camera_fx_settings.h"
#include "omaha\rasterizer\rasterizer_projection.h"

/* ---------- definitions */

struct render_camera;
struct render_projection;

extern bool render_camera_world_to_screen(
    render_camera const * camera,
    render_projection const * projection,
    real_point3d const * world_point,
    real_point2d * screen_point);

struct s_observer_result;
struct s_atmosphere_parameters;
class c_view_stack;

struct s_scenario_instance_bit_vector
{
    unsigned char bits[0x4000];
};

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

#ifndef __WEATHER_CONTROL_H__
struct s_rain_parameters
{
    unsigned char pad_00[0x10];
    long screen_effect_index;
    long screen_effect_index2;
    float screen_effect_weight;
    float screen_effect_weight2;
    union
    {
    unsigned char unknown_20[0x128 - 0x20];
        struct
        {
            unsigned char unknown_20_to_114[0x114 - 0x20];
            float light_scale;
        };
    };
};
#endif

class c_player_view
{
public:
    static unsigned long last_static_instance_bsp_mask;
    static s_rain_parameters g_current_view_rain_parameters;
    static s_atmosphere_parameters g_current_view_atmosphere_parameters;
    static c_player_view * get_global_player_view(long player_window_index);
    static c_player_view * get_current(void);
    static c_view_stack * get_view_stack_element(void);
    static void set_current(c_player_view * view);
    static void render_setup(void);
    static void frame_advance(void);
    void setup_camera(long player_window_index, long player_window_count, long player_window_arrangement, e_output_user_index output_user_index, s_observer_result const * observer_result, bool freeze_camera);
    e_output_user_index get_player_view_output_user_index(void) const;
    void create_frame_textures(long player_window_index);
    void compute_visibility(void);
    void render(void);
    e_output_user_index get_output_user_index_inline(void) const
    {
        return m_output_user_index;
    }
    void restore_to_display_surface(void);
    static s_scenario_instance_bit_vector scenario_instance_bit_vector;

    struct s_postprocess_view_access
    {
        unsigned char m_reserved_000[0x3A0];
        long m_override_surface;
        unsigned char m_reserved_3A4[0x4];
        unsigned char m_blur_state[0x9C];
    };

    union
    {
    unsigned char pad0[0xA24];
        struct
        {
            unsigned short m_cluster_flags;
            s_cluster_reference m_starting_cluster;
        };
        struct
        {
            unsigned char m_reserved_00[4];
            s_window_game_state * m_window_game_state;
            float m_render_exposure;
        };
        struct
        {
            unsigned char m_reserved_000[0x394];
            e_output_user_index m_output_user_index;
            unsigned char m_reserved_398[0xA20 - 0x398];
            bool m_stall_cpu_to_wait_for_gpu;
            unsigned char m_reserved_A21[3];
        };
        struct
        {
            unsigned char m_reserved_to_480[0x480];
            struct
            {
                unsigned char m_view_reserved[0x1C0];
                vector4d m_world_to_screen_rows[4];
            } m_view;
        };
        struct
        {
            unsigned char m_reserved_0000[0x480];
            s_rasterizer_projection m_rasterizer_projection;
            unsigned char m_reserved_0744[0x890 - 0x750];
            XMMATRIX m_previous_world_to_projective;
        };
        struct
        {
            unsigned char m_reserved_to_A24[0xA24];
            float m_camera_move_distance;
            unsigned char m_reserved_A28[0x8];
        };
    };

protected:
    static c_player_view * x_current_player_view;

public:
    static c_player_view x_global_player_views[4];
};

class c_command_buffer_cache
{
public:
    void setup_for_frame(void);
    void tick(void);
    void wait_for_pending_requests(void);
};

class c_cpu_gpu_synchronizer
{
public:
    static void insert_fence_at_beginning_of_frame(void);
};

#ifndef __RASTERIZER_PERFORMANCE_THROTTLES_H__
struct s_performance_throttles
{
    unsigned char m_pad_00[0x38];
    long max_dynamic_lights;
};

class c_performance_throttles
{
public:
    static s_performance_throttles * get_current_performance_throttles(void);
    static void update_current_performance_throttles(void);
    static long get_active_player_window_count(void);
};
#endif

/* ---------- prototypes */

extern void render_view_compute_fullscreen_bounds(render_camera * camera);
extern void render_camera_build(render_camera * camera, s_observer_result const * observer);
extern void render_camera_build_with_z_bound(render_camera * camera, s_observer_result const * observer, float z_near, float z_far);

extern bool render_camera_build_viewport_frustum_bounds(render_camera const * camera, real_rectangle2d * frustum_bounds);
extern void render_camera_build_projection(render_camera const * camera, real_rectangle2d const * frustum_bounds, render_projection * projection, float desired_aspect_ratio);
extern void render_set_camera_into_vertex_constants(render_camera const * camera, render_projection const * projection);
extern bool render_camera_world_to_window(
    render_camera const * camera,
    render_projection const * projection,
    short_rectangle2d const * window_bounds,
    real_point3d const * world_point,
    real_point2d * window_point);

/* ---------- globals */

extern c_command_buffer_cache g_command_buffer_cache;

#endif // __RENDER_CAMERAS_H__