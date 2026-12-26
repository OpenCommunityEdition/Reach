#pragma once
#ifndef __EQUIPMENT_H__
#define __EQUIPMENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_player_traits;
struct equipment_datum;

/* ---------- prototypes */

extern void equipment_apply_player_traits(long player_index, c_player_traits * traits);
extern bool equipment_is_active(long equipment_index);

/* ---------- globals */

/* ---------- public code */

#endif // __EQUIPMENT_H__

