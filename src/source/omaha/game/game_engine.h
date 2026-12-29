#pragma once
#ifndef __GAME_ENGINE_H__
#define __GAME_ENGINE_H__

/* ---------- headers */

/* ---------- constants */

enum e_multiplayer_team;
enum e_output_user_index;
enum e_game_engine_type;
enum e_multiplayer_team;
enum e_network_game_simulation_protocol;
enum e_game_engine_round_condition;

enum e_game_engine_end_condition
{
    _game_engine_end_condition_none = 0,
    _game_engine_end_condition_scripting = 1,
    _game_engine_end_condition_sandbox_new_round = 22
};

/* ---------- definitions */

class c_game_engine;
class c_game_results;
class c_game_statborg;
enum e_game_engine_round_condition;
enum e_player_character_type;
struct s_player_appearance;
union rgb_color;

template<long k_maximum_count>
class c_static_wchar_string;
class c_game_team;
struct s_damage_reporting_info;

/* ---------- prototypes */

extern e_network_game_simulation_protocol game_engine_get_desired_simulation_protocol(e_game_engine_type game_engine_type);
extern void game_engine_handle_client_wiped_game_engine_state(void);
extern long game_engine_get_betrayal_points(void);
extern float game_engine_calculate_player_probability_of_winning(long player_index);
extern bool incident_get_paused(void);
extern bool game_engine_running(void);
extern c_game_engine const * current_game_engine(void);
extern bool game_engine_round_condition_test(e_game_engine_round_condition condition);
extern long game_engine_get_player_respawn_time_seconds(long player_index);
extern bool game_engine_adjust_player_score(long player_index, long adjustment);
extern bool game_engine_in_round(void);
extern enum e_multiplayer_team_designator game_engine_get_player_team_designator(long player_index);
extern void game_engine_player_set_spawn_timer(long player_index, long ticks);
extern void game_engine_player_set_unsafe_spawn_timer(long player_index, long ticks);
extern void game_engine_player_set_button_press_required_to_spawn(long player_index, bool required);
extern bool game_engine_coop_spawning_enabled(long player_index);
extern void game_engine_fade_to_black_immediately(e_output_user_index user_index, float fade_to_black_amount);
extern void game_engine_set_player_navpoint_action(long player_index, char action);
extern void game_engine_adjust_team_score_for_composition(e_multiplayer_team team_index);
extern void game_engine_set_player_fireteam_by_team(long player_index, e_multiplayer_team team_index);
extern c_game_statborg * game_engine_get_statborg(void);
extern bool game_engine_has_teams(void);
extern bool game_engine_is_sandbox(void);
extern bool game_engine_limited_lives_active(e_multiplayer_team team_index);
extern void game_engine_get_default_team_name(e_multiplayer_team team_index, c_static_wchar_string<256> * team_name);
extern void game_engine_get_team_name(e_multiplayer_team team_index, c_static_wchar_string<256> * team_name);
extern long game_engine_get_round(void);
extern long game_engine_get_score_to_win_round(void);
extern long game_engine_get_team_score(e_multiplayer_team team_index);
extern long game_engine_get_player_score(long player_index);
extern void game_engine_get_score_string(long score, c_static_wchar_string<256> * score_string);
extern e_multiplayer_team game_engine_get_winning_team(void);
extern long game_engine_get_winning_player(void);
extern bool game_engine_player_is_playing(long player_index);
extern bool game_engine_multiplayer_globals_are_available(bool campaign_or_survival);
extern e_game_engine_type game_engine_get_type(void);
extern long game_engine_get_player_kills(long player_index);
extern long game_engine_get_current_talker(long player_index);
extern long game_engine_get_round_time_limit_seconds(void);
extern long game_engine_get_number_of_rounds(void);
extern long game_engine_get_team_score_for_display(e_multiplayer_team team_index, bool use_total_score);
extern long game_engine_get_player_score_for_display(long player_index, bool use_total_score);
extern long game_engine_compare_players_by_custom_statistics(long player_index_a, long player_index_b);
extern long game_engine_compare_teams_by_custom_statistics(e_multiplayer_team team_a, e_multiplayer_team team_b);
extern long game_engine_compare_players(long player_index_a, long player_index_b, bool use_total_score);
extern long game_engine_compare_teams(e_multiplayer_team team_a, e_multiplayer_team team_b, bool use_total_score);
extern long game_engine_get_finalized_player_place(long player_index);
extern long game_engine_get_finalized_team_place(e_multiplayer_team team_index);
extern void game_engine_respond_to_betrayal(long betrayed_player_index, long betraying_player_index);
extern void game_engine_client_respond_to_new_state(long new_state);
extern void game_engine_get_universal_string(long string_id, c_static_wchar_string<256> * string);
extern void game_engine_get_change_colors(long player_index, s_player_appearance const * player_appearance, e_player_character_type character_type, e_multiplayer_team team_index, rgb_color * change_colors, bool * custom_colors);
extern long game_engine_get_player_rating(long player_index, c_game_results const * results, bool a3);
extern bool game_engine_adjust_player_score(long player_index, long score_delta);
extern void game_engine_end_round_with_winner(long team_index, bool end_game, e_game_engine_end_condition end_condition);

extern bool game_engine_load_variant(long variant_name, enum e_game_mode * out_game_mode, class c_game_variant * out_variant);
extern class c_game_engine const * current_game_engine(void);
extern short get_current_game_engine_index(void);
extern bool game_engine_player_is_being_respawned(long player_index);
extern void game_engine_get_universal_string(long string_index, class c_static_wchar_string<256> * string);
class c_game_statborg;
enum e_multiplayer_team;
enum e_multiplayer_team_designator;

extern e_multiplayer_team_designator game_engine_get_player_team_designator(long player_index);
extern long game_engine_get_player_place(long player_index);
extern long game_engine_get_team_place(e_multiplayer_team team_index);

extern bool game_engine_are_players_tied(void);
extern bool game_engine_player_is_out_of_lives(long player_index);
extern long game_engine_get_primary_respawn_object_index(long player_index);
extern bool game_engine_coop_spawning_extermination_synchronizes_location(void);
extern long game_engine_find_best_player_respawn_object_index(long player_index, bool allow_initial_spawn);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_H__
