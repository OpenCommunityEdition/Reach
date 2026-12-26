#pragma once
#ifndef __RENDER_SPRITE_H__
#define __RENDER_SPRITE_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    _build_sprite_normal = 0,
    _build_sprite_parallel = 1,
    _build_sprite_perpendicular = 2,
    k_number_of_build_sprite_orientations,
};

enum
{
    _build_sprite_viewer_space_bit = 0,
    _build_sprite_u_mirror_bit,
    _build_sprite_v_mirror_bit,
    k_number_of_build_sprite_flags,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void build_sprite(long bitmap_group_index, short mode, short sequence_index, short sprite_index, real_point3d const * untransformed_origin, vector3d const * untransformed_direction, float rotation, vector2d scale, unsigned long flags, argb_color const * color);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_SPRITE_H__
