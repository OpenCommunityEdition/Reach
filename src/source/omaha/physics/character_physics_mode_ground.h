#pragma once
#ifndef __CHARACTER_PHYSICS_MODE_GROUND_H__
#define __CHARACTER_PHYSICS_MODE_GROUND_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_character_physics_mode_ground_datum
{
public:
    vector3d const * get_ground_plane(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHARACTER_PHYSICS_MODE_GROUND_H__

