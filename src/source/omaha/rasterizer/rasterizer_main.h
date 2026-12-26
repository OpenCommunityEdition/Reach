#pragma once
#ifndef __RASTERIZER_MAIN_H__
#define __RASTERIZER_MAIN_H__

/* ---------- headers */

#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer
{
public:
    static D3DDevice * get_device(void);
    static bool begin_frame(void);
    static bool end_frame(void);
    static bool get_is_widescreen(void);
};

/* ---------- prototypes */

extern D3DCAPS9 * get_global_device_caps(void);
extern D3DDISPLAYMODE * get_global_display_mode(void);
extern void rasterizer_lag_timing_mark_render_start(void);
extern void rasterizer_lag_timing_mark_render_end(void);
extern long rasterizer_lag_timing_get_gamestate_delay(void);

/* ---------- globals */

extern bool render_debug_pix_events;

/* ---------- public code */

#endif // __RASTERIZER_MAIN_H__
