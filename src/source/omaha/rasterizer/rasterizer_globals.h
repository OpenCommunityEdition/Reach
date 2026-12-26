#pragma once
#ifndef __RASTERIZER_GLOBALS_H__
#define __RASTERIZER_GLOBALS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void rasterizer_set_presentation_interval(long interval);
extern long rasterizer_get_d3d_presentation_interval(void);

/* ---------- globals */

extern long const k_default_render_resolution_x;
extern long const k_default_render_resolution_y;

/* ---------- public code */

#endif // __RASTERIZER_GLOBALS_H__
