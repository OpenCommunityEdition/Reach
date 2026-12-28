#pragma once
#ifndef __RASTERIZER_LUT_CONTROL_H__
#define __RASTERIZER_LUT_CONTROL_H__

/* ---------- headers */

#include "omaha\math\color_math.h"

struct _D3DGAMMARAMP;
struct _D3DPWLGAMMA;

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer_LUT_control
{
public:
    enum e_buffer_format
    {
        _buffer_format_true_sRGB,
        _buffer_format_piecewise_linear_sRGB,
        _buffer_format_7e3,
    };

    bool same_curve_as(c_rasterizer_LUT_control const & other) const;
    void compute_LUT(_D3DGAMMARAMP & ramp);
    void compute_LUT(_D3DPWLGAMMA & ramp);

    e_buffer_format buffer_format;
    float buffer_gamma;
    float display_gamma;
    long brightness;
    real_rgb_color white_level;
    real_rgb_color black_level;
};

/* ---------- prototypes */

/* ---------- globals */

extern c_rasterizer_LUT_control g_last_LUT_control;
extern c_rasterizer_LUT_control g_LUT_control;

/* ---------- public code */

#endif // __RASTERIZER_LUT_CONTROL_H__

