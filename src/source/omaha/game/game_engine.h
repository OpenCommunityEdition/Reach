#pragma once
#ifndef __GAME_ENGINE_H__
#define __GAME_ENGINE_H__

/* ---------- headers */

/* ---------- constants */

enum e_game_engine_type;
enum e_multiplayer_team;
enum e_network_game_simulation_protocol;

enum e_game_engine_end_condition
{
    _game_engine_end_condition_none = 0,
    _game_engine_end_condition_scripting = 1
};

/* ---------- definitions */

class c_game_engine;
class c_game_results;
class c_game_statborg;

template<long k_maximum_count>
class c_static_wchar_string;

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
extern bool game_engine_limited_lives_active(e_multiplayer_team team_index);
extern void game_engine_get_default_team_name(e_multiplayer_team team_index, c_static_wchar_string<256> * team_name);
extern void game_engine_get_team_name(e_multiplayer_team team_index, c_static_wchar_string<256> * team_name);
extern c_game_statborg * game_engine_get_statborg(void);
extern long game_engine_get_round(void);
extern long game_engine_get_score_to_win_round(void);
extern long game_engine_get_team_score(e_multiplayer_team team_index);
extern long game_engine_get_player_score(long player_index);
extern void game_engine_get_score_string(long score, c_static_wchar_string<256> * score_string);
extern e_multiplayer_team game_engine_get_winning_team(void);
extern long game_engine_get_winning_player(void);
extern bool game_engine_player_is_playing(long player_index);
extern long game_engine_get_player_rating(long player_index, c_game_results const * results, bool a3);
extern bool game_engine_in_round(void);
extern bool game_engine_adjust_player_score(long player_index, long score_delta);
extern void game_engine_end_round_with_winner(long team_index, bool end_game, e_game_engine_end_condition end_condition);

extern bool game_engine_load_variant(long variant_name, enum e_game_mode * out_game_mode, class c_game_variant * out_variant);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_H__
