#pragma once
#ifndef __CAMERA_TRACK_DEFINITIONS_H__
#define __CAMERA_TRACK_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_camera_track_control_point
{
    vector3d position;
    real32_quaternion orientation;
};

struct s_camera_track_definition
{
    unsigned long flags;
    s_tag_block control_points;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CAMERA_TRACK_DEFINITIONS_H__

