#pragma once
#ifndef __PLAYER_TRAINING_H__
#define __PLAYER_TRAINING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_damage_reporting_info;

/* ---------- prototypes */

extern void player_training_handle_saved_game(long game_state_proc_flags);

extern void player_training_handle_incident(long incident_name, long cause_player_index, long effect_object_index, s_damage_reporting_info const & damage_reporting_info);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_TRAINING_H__

