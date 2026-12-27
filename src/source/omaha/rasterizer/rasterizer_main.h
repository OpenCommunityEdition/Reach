#pragma once
#ifndef __RASTERIZER_MAIN_H__
#define __RASTERIZER_MAIN_H__

/* ---------- headers */

#include <xtl.h>
#include "omaha\math\integer_math.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

/* ---------- constants */

/* ---------- definitions */

struct s_rasterizer_game_states
{
    bool unknown_00;
    bool unknown_01;
    bool atmosphere_fog_enabled;
    bool patchy_fog_enabled;
    bool unknown_04;
    bool unknown_05;
    bool unknown_06;
    bool planar_fog_enabled;
};

/* ---------- prototypes */

extern D3DCAPS9 * get_global_device_caps(void);
extern D3DDISPLAYMODE * get_global_display_mode(void);
extern void rasterizer_vblank_callback(void const * data);
extern void rasterizer_lag_timing_mark_render_start(void);
extern void rasterizer_lag_timing_mark_render_end(void);
extern long rasterizer_lag_timing_get_gamestate_delay(void);

/* ---------- globals */

extern bool render_debug_pix_events;
extern __declspec(thread) s_rasterizer_game_states * g_rasterizer_game_states;

/* ---------- public code */

#endif // __RASTERIZER_MAIN_H__
