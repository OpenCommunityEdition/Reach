#pragma once
#ifndef __CAMERA_FX_SETTINGS_H__
#define __CAMERA_FX_SETTINGS_H__

/* ---------- headers */

#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */
class c_camera_fx_settings
{
public:
    struct s_real_exposure_parameter
    {
        unsigned char pad_00[0x2C];
        float m_exposure_adjustment;
    };

    void set_defaults(bool use_default_parameters);
};

struct s_scripted_exposure
{
    float render_apply_scripted_exposure(float exposure);
};


class c_camera_fx_values
{
public:
    float get_render_exposure(void);
    static float g_HDR_target_stops;
    float get_illum_render_scale(void);
    c_camera_fx_settings::s_real_exposure_parameter const * update(
        c_camera_fx_settings const * a1,
        c_camera_fx_settings const * a2,
        struct scenario_camera_fx_palette_entry const * a3,
        c_camera_fx_settings const * a4,
        c_camera_fx_settings const * a5,
        float elapsed_time);
    void set(c_camera_fx_settings const * settings);
    void display_exposure(struct c_camera_fx_settings::s_real_exposure_parameter const * params);
    static float g_exposure_stops;

private:
    unsigned long m_storage[0x15C / sizeof(unsigned long)];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

struct s_camera_fx_values_layout
{
    long m_current_exposure_target;
    long m_previous_exposure_target;
    unsigned char m_reserved_08[0x10C - 0x08];
    float m_exposure_scale;
    float m_bloom_highlight;
    float m_bloom_fade;
    float m_bloom_intensity;
    unsigned char m_reserved_11c[0x12C - 0x11C];
    float m_bloom_self_illum_r;
    float m_bloom_self_illum_g;
    float m_bloom_self_illum_b;
    float m_bloom_inherit_r;
    float m_bloom_inherit_g;
    float m_bloom_inherit_b;
    float m_bloom_tint_r;
    float m_bloom_tint_g;
    float m_bloom_tint_b;
};

class c_exposure
{
public:
    void set_exposure(float initial_exposure);
    static long m_next_render_target;
};


struct s_exposure_instance_layout
{
    long m_prev_render_target;
    long m_next_render_target;
    float m_prev_exposure;
    float m_exposure;
    float m_exposure_velocity;
    float m_exposure_buffer[60];
    long m_buffer_index;
};

struct s_camera_fx_settings_layout
{
    struct s_parameter
    {
        unsigned short m_flags;
    };

    struct s_word_parameter : public s_parameter
    {
        unsigned short m_target;
    };

    struct s_real_instant_parameter : public s_parameter
    {
        float m_target;
    };

    struct s_real_parameter : public s_parameter
    {
        float m_target;
        float m_blend_limit;
        float m_blend_speed;
    };

    struct s_real_exposure_parameter : public s_real_parameter
    {
        float m_exposure_min;
        float m_exposure_max;
        float m_auto_exposure_screen_brightness;
        float m_auto_exposure_delay;
    };

    struct s_color_parameter : public s_parameter
    {
        real_rgb_color m_color;
    };

    s_real_exposure_parameter m_exposure;
    s_real_instant_parameter m_auto_exposure_sensitivity;
    s_real_parameter m_bloom_point;
    s_real_parameter m_bloom_inherent;
    s_real_parameter m_bloom_intensity;
    s_color_parameter m_bloom_large_color;
    s_color_parameter m_bloom_medium_color;
    s_color_parameter m_bloom_small_color;
    s_real_parameter m_bling_intensity;
    s_real_parameter m_bling_size;
    s_real_parameter m_bling_angle;
    s_word_parameter m_bling_count;
    s_real_parameter m_self_illum_preferred;
    s_real_parameter m_self_illum_scale;
};

struct s_camera_fx_values_storage_layout
{
    s_exposure_instance_layout m_exposure;
    float m_exposure_boost;
    float m_auto_exposure_sensitivity;
    float m_bloom_point;
    float m_bloom_inherent;
    float m_bloom_intensity;
    float m_bling_intensity;
    float m_bling_size;
    float m_bling_angle;
    unsigned short m_bling_count;
    real_rgb_color m_bloom_large_color;
    real_rgb_color m_bloom_medium_color;
    real_rgb_color m_bloom_small_color;
    float m_self_illum_preferred;
    float m_self_illum_scale;
    float m_self_illum_exposure;
};

#endif // __CAMERA_FX_SETTINGS_H__

