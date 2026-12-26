#pragma once
#ifndef __GAME_ENGINE_H__
#define __GAME_ENGINE_H__

/* ---------- headers */

/* ---------- constants */

enum e_game_engine_type;
enum e_network_game_simulation_protocol;

enum e_game_engine_end_condition
{
    _game_engine_end_condition_none = 0,
    _game_engine_end_condition_scripting = 1
};

/* ---------- definitions */

class c_game_engine;

/* ---------- prototypes */

extern e_network_game_simulation_protocol game_engine_get_desired_simulation_protocol(e_game_engine_type game_engine_type);
extern void game_engine_handle_client_wiped_game_engine_state(void);
extern long game_engine_get_betrayal_points(void);
extern float game_engine_calculate_player_probability_of_winning(long player_index);
extern bool incident_get_paused(void);
extern bool game_engine_running(void);
extern c_game_engine const * current_game_engine(void);
extern bool game_engine_has_teams(void);
extern bool game_engine_is_sandbox(void);
extern void game_engine_end_round_with_winner(long team_index, bool end_game, e_game_engine_end_condition end_condition);

extern bool game_engine_load_variant(long variant_name, enum e_game_mode * out_game_mode, class c_game_variant * out_variant);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_H__
