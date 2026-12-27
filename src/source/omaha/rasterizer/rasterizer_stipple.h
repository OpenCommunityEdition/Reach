#pragma once
#ifndef __RASTERIZER_STIPPLE_H__
#define __RASTERIZER_STIPPLE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void rasterizer_stipple_initialize(void);
extern void rasterizer_stipple_restore(void);
extern bool rasterizer_stipple_set_fade_byte(long alpha, long stencil_ref, bool invert);
extern void rasterizer_stipple_deactivate_fade(void);

/* ---------- globals */

extern bool g_disable_default_stipple_stencil;

/* ---------- public code */

#endif // __RASTERIZER_STIPPLE_H__

