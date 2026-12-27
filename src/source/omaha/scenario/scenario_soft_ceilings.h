#pragma once
#ifndef __SCENARIO_SOFT_CEILINGS_H__
#define __SCENARIO_SOFT_CEILINGS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool scenario_soft_ceilings_object_is_on_kill_surface(long object_index);
extern bool scenario_soft_ceilings_update_object(long object_index, union real_point3d * last_position);
extern bool scenario_soft_ceilings_update_object(long object_index, union real_point3d * last_position, union vector3d * normal);
extern void soft_ceiling_globals_initialize_to_default(struct s_game_globals_soft_ceiling * soft_ceiling_globals);
extern void soft_ceiling_globals_validate(struct s_game_globals_soft_ceiling * soft_ceiling_globals);
extern bool scenario_soft_ceilings_pin_camera_position(union real_point3d * position, float radius, float tolerance);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_SOFT_CEILINGS_H__

