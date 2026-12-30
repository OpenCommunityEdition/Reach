#pragma once
#ifndef __CAMERA_FX_SETTINGS_H__
#define __CAMERA_FX_SETTINGS_H__

/* ---------- headers */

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
    static long m_next_render_target;
};

#endif // __CAMERA_FX_SETTINGS_H__

