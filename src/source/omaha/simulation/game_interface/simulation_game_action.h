#pragma once
#ifndef __SIMULATION_GAME_ACTION_H__
#define __SIMULATION_GAME_ACTION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_game_engine_player_update(short player_index, c_flags<long, unsigned __int64, 64> update_flags);

template<typename t_update_flag>
extern void simulation_action_object_update(long object_index, t_update_flag update_flag);
extern bool simulation_query_object_is_predicted(long object_index);
extern bool simulation_query_control(long object_index, long a2, long * out_player_index);
extern void simulation_action_debug_globals_create(void);
extern void simulation_action_debug_globals_update(c_flags<long, unsigned __int64, 64> update_flags);
extern void simulation_action_debug_globals_delete(void);

extern bool simulation_object_is_attached_to_distributed_networking(long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ACTION_H__

