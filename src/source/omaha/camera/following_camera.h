#pragma once
#ifndef __FOLLOWING_CAMERA_H__
#define __FOLLOWING_CAMERA_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_following_camera_deterministic_blending
{
    _following_camera_deterministic_blending_none = 0,
    _following_camera_deterministic_blending_default = 1,
};

/* ---------- definitions */

struct s_observer_command;

/* ---------- prototypes */

extern void following_camera_deterministic(long unit_index, real_point3d * position, vector3d * forward, e_following_camera_deterministic_blending blending);
extern void following_camera_at_point(long unit_index, real_point3d const * position, vector3d const * forward, vector3d const * up, s_observer_command * out_result);

/* ---------- globals */

/* ---------- public code */

#endif // __FOLLOWING_CAMERA_H__

