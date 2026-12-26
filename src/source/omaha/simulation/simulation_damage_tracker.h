#pragma once
#ifndef __SIMULATION_DAMAGE_TRACKER_H__
#define __SIMULATION_DAMAGE_TRACKER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void simulation_damage_tracker_initialize_for_new_map(void);
extern void simulation_player_damaged_player(long damaging_player_index, long damaging_object_index, long damaged_player_index, bool friendly_fire);
extern long simulation_get_ticks_since_player_damaged_player(long damaging_absolute_player_index, long damaged_absolute_player_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_DAMAGE_TRACKER_H__
