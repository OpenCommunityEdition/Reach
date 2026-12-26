#pragma once
#ifndef __SIMULATION_GAME_POSITION_UPDATES_H__
#define __SIMULATION_GAME_POSITION_UPDATES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_simulation_game_position_update_context
{
    _simulation_game_position_update_context_predicted = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void simulation_blend_object(long object_index, union real_point3d const * position, union vector3d const * forward, union vector3d const * up);
extern void simulation_clear_cached_authoritative_transform_data(long object_index);
extern void simulation_evaluate_and_apply_position_update(long player_index, long object_index, e_simulation_game_position_update_context update_context, real_point3d const * position, vector3d const * forward, vector3d const * up, vector3d const * linear_velocity, vector3d const * angular_velocity);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_POSITION_UPDATES_H__

