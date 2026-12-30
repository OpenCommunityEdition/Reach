#pragma once
#ifndef __GAME_ENGINE_SIMULATION_H__
#define __GAME_ENGINE_SIMULATION_H__

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_entities.h"
#include "omaha\simulation\simulation_entity_encoding.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern e_simulation_entity_type game_engine_globals_get_simulation_entity_type(void);

extern long game_engine_globals_get_simulation_object_glue_index(void);
extern void game_engine_globals_set_simulation_object_glue_index(long simulation_object_glue_index);
extern long game_engine_globals_get_statborg_simulation_object_glue_index(long statborg_index);
extern void game_engine_globals_set_statborg_simulation_object_glue_index(long statborg_index, long simulation_object_glue_index);
extern long game_engine_globals_get_player_simulation_object_glue_index(short player_absolute_index);
extern void game_engine_globals_set_player_simulation_object_glue_index(short player_absolute_index, long simulation_object_glue_index);
extern long game_engine_globals_get_ai_simulation_object_glue_index(void);
extern void game_engine_globals_build_statborg_baseline(long statborg_index, long state_data_size, void * state_data);
extern void game_engine_globals_build_statborg_update(long statborg_index, t_simulation_entity_update_mask * update_mask, long state_data_size, void * state_data);
extern bool game_engine_globals_apply_statborg_update(long statborg_index, t_simulation_entity_update_mask update_mask, long state_data_size, void const * state_data);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_SIMULATION_H__
