#pragma once
#ifndef __RENDER_BLURS_H__
#define __RENDER_BLURS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct render_projection;

class c_blur
{
public:
    static void shift_projection_matrix_for_antialiasing(render_projection * projection);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_BLURS_H__

