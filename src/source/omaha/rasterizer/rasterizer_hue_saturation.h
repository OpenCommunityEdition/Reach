#pragma once
#ifndef __RASTERIZER_HUE_SATURATION_H__
#define __RASTERIZER_HUE_SATURATION_H__

/* ---------- headers */

#include <xnamath.h>

/* ---------- constants */

/* ---------- definitions */

struct real_linear_rgb_color;

class c_hue_saturation_control
{
public:
    float m_hue;
    float m_saturation;
    float m_red;
    float m_green;
    float m_blue;

    static c_hue_saturation_control x_default;
    static c_hue_saturation_control x_exposed_to_hs;

    void reset();
    void set_hue_saturaton_and_color_filters(
        float hue_rotation,
        float saturation,
        float contrast,
        real_linear_rgb_color * color_filter,
        real_linear_rgb_color * color_floor);

    static __declspec(thread) c_hue_saturation_control * x_in_gamestate;
};

/* ---------- prototypes */

extern XMMATRIX safe_xmmatrix_multiply(XMMATRIX const & matrix_a, XMMATRIX const & matrix_b);

extern XMMATRIX safe_xmmatrix_transpose(XMMATRIX const & matrix);
extern void render_postprocess_reset_color_tweaking();

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_HUE_SATURATION_H__
