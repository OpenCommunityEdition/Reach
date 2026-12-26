#pragma once
#ifndef __WEAPONS_H__
#define __WEAPONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long weapon_get_owner_unit_index(long weapon_index);
extern bool weapon_get_trigger_position(long weapon_index, short trigger_index, union real_point3d * position);
extern bool weapon_can_be_fired(long weapon_index);

extern struct weapon_datum * object_try_and_dynamic_cast_to_weapon(long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __WEAPONS_H__

