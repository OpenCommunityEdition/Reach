#pragma once
#ifndef __RENDER_PATCHY_FOG_H__
#define __RENDER_PATCHY_FOG_H__

/* ---------- headers */
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"


/* ---------- constants */

/* ---------- definitions */
class c_patchy_fog
{
public:
    static void frame_advance_all(float elapsed_time);
    void render_patchy_fog(
        real_point3d const * camera_position,
        vector3d const * camera_forward,
        vector3d const * camera_up,
        short_rectangle2d const * viewport_bounds,
        short_rectangle2d const * screen_bounds,
        real_matrix4x3 const * world_to_view,
        float elapsed_time,
        float const (*const projection_matrix)[4],
        e_surface surface);
private:
    unsigned char m_data[0x354];
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_PATCHY_FOG_H__

