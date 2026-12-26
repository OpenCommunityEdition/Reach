#pragma once
#ifndef __OBJECT_EARLY_MOVERS_H__
#define __OBJECT_EARLY_MOVERS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool object_get_early_mover_local_space_velocity(long object_index, vector3d * linear_velocity, vector3d * angular_velocity, bool localized_physics_early_movers_only, bool current);
extern void object_in_early_mover_physics_update(long object_index);
extern void object_in_early_mover_physics_move(long object_index, bool unknown0, bool unknown1, void (*localize_callback)(long));
extern bool object_is_valid_early_mover(long object_index, bool localized_physics_early_movers_only);

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_EARLY_MOVERS_H__

