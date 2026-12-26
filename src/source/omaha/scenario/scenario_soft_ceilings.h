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

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_SOFT_CEILINGS_H__

