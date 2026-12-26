#pragma once
#ifndef __RASTERIZER_STATES_H__
#define __RASTERIZER_STATES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer_states
{
public:
    static void begin_high_quality_blend(void);
    static bool g_use_white_texture_as_shadow_mask_for_this_frame;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_STATES_H__

