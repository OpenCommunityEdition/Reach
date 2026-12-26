#pragma once
#ifndef __RASTERIZER_STATES_H__
#define __RASTERIZER_STATES_H__

/* ---------- headers */

/* ---------- constants */

enum e_alpha_blend_mode
{
    _alpha_blend_alpha_blend = 3,
};

enum e_stencil_mode
{
    _stencil_mode_invalid = 0,
    _stencil_mode_fur_mask = 29,
    _stencil_mode_fur_apply = 30,
    k_stencil_mode_count = 34,
};

enum e_z_buffer_mode
{
    _z_buffer_mode_normal = 0,
    _z_buffer_mode_fur = 10,
};

/* ---------- definitions */

class c_rasterizer_states
{
public:
    static void begin_high_quality_blend(void);
    static bool g_use_white_texture_as_shadow_mask_for_this_frame;

    static void set_stencil_mode(e_stencil_mode mode);
    static void set_stencil_mode_with_value(e_stencil_mode mode, unsigned char value);
    static void set_z_buffer_mode(e_z_buffer_mode mode);

    static e_stencil_mode g_current_stencil_mode;
    static unsigned char g_current_stencil_value;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_STATES_H__

