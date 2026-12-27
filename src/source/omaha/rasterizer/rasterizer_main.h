#pragma once
#ifndef __RASTERIZER_MAIN_H__
#define __RASTERIZER_MAIN_H__

/* ---------- headers */

#include <xtl.h>
#include "omaha\math\integer_math.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern D3DCAPS9 * get_global_device_caps(void);
extern D3DDISPLAYMODE * get_global_display_mode(void);
extern void rasterizer_vblank_callback(void const * data);
extern void rasterizer_lag_timing_mark_render_start(void);
extern void rasterizer_lag_timing_mark_render_end(void);
extern long rasterizer_lag_timing_get_gamestate_delay(void);

/* ---------- globals */

extern bool render_debug_pix_events;

/* ---------- public code */

#endif // __RASTERIZER_MAIN_H__
