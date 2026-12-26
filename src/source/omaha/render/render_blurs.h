#pragma once
#ifndef __RENDER_BLURS_H__
#define __RENDER_BLURS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer_globals;
struct render_projection;

class c_blur
{
public:
    static void shift_projection_matrix_for_antialiasing(render_projection * projection);
};

/* ---------- prototypes */

extern void update_motion_blur_globals(c_rasterizer_globals * globals);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_BLURS_H__

