#pragma once
#ifndef __GAME_SOUND_DEFINITIONS_H__
#define __GAME_SOUND_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

static float const k_speed_of_sound = 111.548553f;

/* ---------- definitions */

struct s_sound_location
{
    real_point3d position;
    real_quaternion orientation;
    vector3d translational_velocity;
    long game_location;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SOUND_DEFINITIONS_H__
