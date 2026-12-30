#pragma once
#ifndef __CAMERA_FX_SETTINGS_H__
#define __CAMERA_FX_SETTINGS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_camera_fx_values
{
public:
    float get_render_exposure(void);
    static float g_HDR_target_stops;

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

