#pragma once
#ifndef __RENDER_BLURS_H__
#define __RENDER_BLURS_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer_globals;
struct render_projection;

struct render_camera;

union real64_vector3d
{
    double n[3];
    struct
    {
        double i;
        double j;
        double k;
    };
};

struct s_blur_this_frame
{
    bool antialias_save_frame;
    bool antialias_unused;
    bool antialias_offset;
    bool antialias_blur;
};

struct s_screen_blur_state
{
    unsigned char m_reserved_00[0x98];
    s_blur_this_frame m_this_frame;
};

struct object_marker;

class c_screenspace_antialias_scale_hack
{
public:
    void update_speed_first_person_weapon(e_output_user_index user_index, long object_index, vector3d * out_speed);
    void update_speed_special_object(e_output_user_index output_user_index, long object_index, vector3d * out_velocity);
    static float apply_first_person_weapon_speed_adjust(float speed);
    static float apply_special_object_speed_adjust(float speed);

    static float first_person_speed_mapping_offset;
    static float first_person_speed_mapping_scale;
    static float special_object_speed_mapping_offset;
    static float special_object_speed_mapping_scale;

private:
    enum
    {
        k_maximum_output_users_for_antialias_hack = 4,
        k_maximum_special_object_cache_entries = 8,
    };

    struct s_cache_entry
    {
        long last_frame_index;
        real_point3d last_position;
        vector3d last_speed;
        long object_index;
    };

    void update_speed_internal(s_cache_entry * entry, long object_index, object_marker & marker, vector3d * out_speed);

    s_cache_entry m_first_person_entries[k_maximum_output_users_for_antialias_hack];
    s_cache_entry m_special_object_entries[k_maximum_output_users_for_antialias_hack][k_maximum_special_object_cache_entries];
};

class c_blur
{
public:
    static void shift_projection_matrix_for_antialiasing(render_projection * projection);
    struct s_frame_state
    {
        real_point3d position;          // 0x00
        real64_vector3d forward;        // 0x10
        real64_vector3d up;             // 0x28
        float vertical_field_of_view;   // 0x40
        long frame_reserved_44;         // 0x44
        bool antialias_active;          // 0x48
        bool motion_blur_active;        // 0x49
        bool antialias_blend_frame;     // 0x4A
        bool antialias_enabled;         // 0x4B
        long frame_reserved_4c;         // 0x4C
    };

    c_blur(void);
    void clear_last_frame_state(void);
    void end_view(render_projection * projection, render_camera const * camera);
    void setup_for_camera(render_camera const * camera, long viewport_count, bool disable_antialias, bool disable_motion_blur);
    void setup_general_view_constants(void);
    static void setup_object_constants(vector3d const * velocity, long object_index, bool is_special_object, bool is_first_person_weapon);
    static void setup_decorator_constants(void);
    static void setup_imposter_constants(void);
    unsigned char get_default_alpha_clear_value(void);
    void draw_full_window_displacement_and_motion_blur(e_output_user_index output_user_index, short_rectangle2d const * bounds, vector3d const * camera_forward);

    static bool g_antialias_enabled;
    static bool g_motion_blur_enabled;
    static float g_motion_blur_fps_threshold;
    static float g_antialias_fps_threshold;
    static bool g_antialias_compare;
    static c_blur * g_current_blur;

    s_frame_state m_last_frame_state;       // 0x00
    s_frame_state m_current_frame_state;    // 0x50
    vector3d m_camera_delta;                // 0xA0
    float m_antialias_blend_factor;         // 0xAC
    vector3d m_camera_forward_scaled;       // 0xB0
    long m_reserved_bc;                     // 0xBC
    float m_jitter_x;                       // 0xC0
    float m_jitter_y;                       // 0xC4
};

/* ---------- prototypes */

extern void update_motion_blur_globals(c_rasterizer_globals * globals);
extern void set_motion_blur_parameters(e_output_user_index output_user_index, vector4d * viewport_bounds);
extern void chud_get_crosshair_virtual_position(e_output_user_index output_user_index, real_point2d * position);
extern void draw_tesselated_quad(void);

inline double square_root(double value)
{
    return __fsqrt(value);
}

inline double magnitude_squared3d(real64_vector3d const * vector)
{
    return vector->i * vector->i + vector->j * vector->j + vector->k * vector->k;
}

inline double magnitude3d(real64_vector3d const * vector)
{
    return square_root(magnitude_squared3d(vector));
}

inline double dot_product3d(real64_vector3d const * a, real64_vector3d const * b)
{
    return a->i * b->i + a->j * b->j + a->k * b->k;
}

inline real64_vector3d * scale_vector3d(real64_vector3d const * vector, double scale, real64_vector3d * result)
{
    result->i = scale * vector->i;
    result->j = scale * vector->j;
    result->k = scale * vector->k;
    return result;
}

inline double normalize3d(real64_vector3d * vector)
{
    double length = magnitude3d(vector);
    if (fabs(length - 0.0) >= k_double_epsilon)
    {
        scale_vector3d(vector, 1.0 / length, vector);
    }
    else
    {
        length = 0.0;
    }
    return length;
}

inline real64_vector3d * double_vector3d_from_real_vector3d(real64_vector3d * result, vector3d const * source)
{
    result->i = source->i;
    result->j = source->j;
    result->k = source->k;
    return result;
}

/* ---------- globals */

extern long g_object_to_use_special_alpha_on;
extern long g_physics_object_to_use_special_alpha_on;
extern float g_motion_blur_max;
extern float g_motion_blur_scale;
extern float g_motion_blur_center_falloff_x;
extern float g_motion_blur_center_falloff_y;
extern float g_motion_blur_expected_dt;
extern long g_motion_blur_max_viewport_count;
extern c_screenspace_antialias_scale_hack g_screenspace_antialias_scale_hack;

/* ---------- public code */

#endif // __RENDER_BLURS_H__

