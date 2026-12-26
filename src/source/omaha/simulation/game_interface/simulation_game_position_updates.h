#pragma once
#ifndef __SIMULATION_GAME_POSITION_UPDATES_H__
#define __SIMULATION_GAME_POSITION_UPDATES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void simulation_blend_object(long object_index, union real_point3d const * position, union vector3d const * forward, union vector3d const * up);
extern void simulation_clear_cached_authoritative_transform_data(long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_POSITION_UPDATES_H__

