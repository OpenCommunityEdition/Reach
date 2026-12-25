#pragma once
#ifndef __SIMULATION_GAME_ACTION_MEGALO_H__
#define __SIMULATION_GAME_ACTION_MEGALO_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_variable_values.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_megalo_object_datum;

/* ---------- prototypes */

extern void simulation_update_global_megalo_variable(e_variable_type variable_type, long variable_index);
extern void simulation_update_game_engine_player_megalo_variable(long player_index, e_variable_type variable_type, long variable_index);
extern void simulation_update_object_megalo_variable(long object_index, s_megalo_object_datum * megalo_object, e_variable_type variable_type, long variable_index);
extern void simulation_update_megalo_team(e_multiplayer_team_designator team_designator, c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_force_update_megalo_team(e_multiplayer_team_designator team_designator, c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_update_team_megalo_variable(e_multiplayer_team_designator team_designator, e_variable_type variable_type, long variable_index);
extern void simulation_update_megalo_team_respawn_data(e_multiplayer_team_designator team_designator);
extern void simulation_reset_megalo_team(e_multiplayer_team_designator team_designator);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ACTION_MEGALO_H__

