#pragma once
#ifndef __GAME_ENGINE_H__
#define __GAME_ENGINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void game_engine_handle_client_wiped_game_engine_state(void);
extern long game_engine_get_betrayal_points(void);
extern float game_engine_calculate_player_probability_of_winning(long player_index);
extern bool incident_get_paused(void);
extern bool game_engine_running(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_H__
