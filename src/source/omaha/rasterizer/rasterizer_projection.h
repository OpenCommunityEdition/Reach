#pragma once
#ifndef __RASTERIZER_PROJECTION_H__
#define __RASTERIZER_PROJECTION_H__

/* ---------- headers */

#include <xtl.h>
#include <xnamath.h>

#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_rasterizer_projection
{
    XMMATRIX m_world_to_camera;        // 0x000
    XMMATRIX m_camera_to_projective;   // 0x040
    XMMATRIX m_projective_to_shifted;  // 0x080
    XMMATRIX m_camera_to_world;        // 0x0C0
    XMMATRIX m_projective_to_camera;   // 0x100
    XMMATRIX m_world_to_projective;    // 0x140
    XMMATRIX m_projective_to_world;    // 0x180
    XMMATRIX m_world_to_shifted;       // 0x1C0
    XMMATRIX m_shifted_to_pixel;       // 0x200
    XMMATRIX m_pixel_to_shifted;       // 0x240
    XMMATRIX m_pixel_to_world;         // 0x280
    bool m_valid;                      // 0x2C0

    static XMMATRIX const projective_to_texture;
    static XMMATRIX const texture_to_projective;

    XMMATRIX get_texture_to_camera(void) const;
    XMMATRIX get_camera_to_texture(void) const;
    XMMATRIX get_camera_to_pixel(void) const;
    XMMATRIX get_world_to_texture(void) const;
    XMMATRIX get_texture_to_world(void) const;
    XMMATRIX get_shifted_to_world(void) const;
    XMMATRIX get_world_to_pixel(void) const;
    XMMATRIX get_projective_to_pixel(void) const;
    XMMATRIX get_pixel_to_camera(void) const;
    XMMATRIX get_pixel_to_world_relative_to(real_point3d const * reference_point) const;
    XMMATRIX get_projective_to_world_relative_to(real_point3d const * reference_point) const;
    void build(real_matrix4x3 const * world_to_camera, float const (*const projection_matrix)[4], short_rectangle2d const * render_pixel_bounds, vector2d const * projection_offset);
    real_point3d const * get_camera_position(void) const
    {
        return reinterpret_cast<real_point3d const *>(&m_camera_to_world.r[3]);
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_PROJECTION_H__
