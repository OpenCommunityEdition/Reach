#pragma once
#ifndef __GAME_ENGINE_TEAM_H__
#define __GAME_ENGINE_TEAM_H__

/* ---------- headers */

#include "omaha\game\game_constants.h"
#include "omaha\game\player_configuration.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_engine_team_options_designator_switch_type;
enum e_game_engine_team_options_model_override_type;
enum e_map_id;
enum e_multiplayer_team;
enum e_player_model_choice;

/* ---------- definitions */

class c_game_variant;
union argb_color;
union rgb_color;

template<long k_maximum_count>
class c_static_wchar_string;

/* ---------- prototypes */

extern e_multiplayer_team_designator & operator++(e_multiplayer_team_designator & team_designator);

extern bool game_engine_is_team_valid(e_multiplayer_team team);
extern bool game_engine_is_team_active(e_multiplayer_team team);
extern bool game_engine_is_team_ever_active(e_multiplayer_team team);
extern bool game_engine_player_is_enemy(long player_index, long other_player_index);
extern bool game_engine_team_is_enemy(e_multiplayer_team our_team, e_multiplayer_team other_team);
extern bool game_engine_team_designator_is_enemy(e_multiplayer_team_designator our_team_designator, e_multiplayer_team_designator other_team_designator);
extern c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> game_engine_get_available_teams(void);
extern bool game_engine_team_designator_is_valid(e_multiplayer_team_designator team_designator);
extern bool game_engine_is_team_designator_valid(e_multiplayer_team_designator team_designator);
extern e_multiplayer_team game_engine_team_designator_to_team_index(e_multiplayer_team_designator team_designator);
extern e_multiplayer_team_designator game_engine_team_index_to_team_designator(e_multiplayer_team team_index);
extern e_multiplayer_team_designator game_engine_team_get_designator(e_multiplayer_team team);
extern void game_engine_build_teams(void);
extern void game_engine_build_initial_teams(void);
extern void game_engine_build_random_team_mapping(void);
extern void game_engine_build_valid_team_mapping(void);
extern void game_engine_handle_new_team_mapping(void);
extern void game_engine_recompute_active_teams(void);
extern e_multiplayer_team game_engine_next_active_team(e_multiplayer_team team_index);
extern e_multiplayer_team game_engine_next_inactive_team(e_multiplayer_team team_index);

extern long game_engine_get_any_player_from_team(e_multiplayer_team team);
extern bool game_engine_team_is_out_of_lives(e_multiplayer_team team);
extern long game_engine_team_get_number_of_shared_lives(e_multiplayer_team team);
extern bool game_engine_teams_use_one_shared_life(e_multiplayer_team team);
extern long game_engine_teams_get_number_of_players(e_multiplayer_team team);
extern long game_engine_teams_get_number_of_players_alive(e_multiplayer_team team);
extern bool game_engine_teams_player_can_change_teams(long player_index);

extern bool game_engine_variant_has_teams(c_game_variant const * variant);
extern bool game_engine_variant_is_observer_allowed(c_game_variant const * variant);
extern bool game_engine_variant_uses_fireteams(c_game_variant const * variant);
extern long game_engine_variant_get_maximum_team_count(c_game_variant const * variant, e_map_id map_id);
extern long game_engine_variant_get_available_team_count(c_game_variant const * variant);
extern long game_engine_variant_get_team_fireteam_count(c_game_variant const * variant, e_multiplayer_team team);
extern bool game_engine_variant_team_available(c_game_variant const * variant, e_multiplayer_team team);
extern bool game_engine_variant_try_and_get_team_available(c_game_variant const * variant, e_multiplayer_team team);
extern bool game_engine_variant_get_first_available_team(c_game_variant const * variant, e_multiplayer_team * team_out);
extern bool game_engine_variant_get_next_available_team(c_game_variant const * variant, e_multiplayer_team current_team, e_multiplayer_team * team_out);
extern void game_engine_variant_get_model_override_type(c_game_variant const * variant, c_enum<e_game_engine_team_options_model_override_type, unsigned char, 0, 5> * type_out);
extern void game_engine_variant_get_designator_switch_type(c_game_variant const * variant, c_enum<e_game_engine_team_options_designator_switch_type, unsigned char, 0, 3> * type_out);
extern void game_engine_variant_get_team_model_choice(c_game_variant const * variant, e_multiplayer_team team, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out);
extern void game_engine_variant_get_team_initial_designator(c_game_variant const * variant, e_multiplayer_team team, c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> * team_designator_out);
extern e_multiplayer_team_designator game_engine_variant_team_get_initial_designator(c_game_variant const * variant, e_multiplayer_team multiplayer_team_index);
extern bool game_engine_variant_team_get_description(c_game_variant const * variant, e_multiplayer_team team, c_static_wchar_string<256> * description);
extern void game_engine_variant_team_get_model(c_game_variant const * variant, e_multiplayer_team team, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out);
extern void game_engine_variant_team_get_model(c_game_variant const * variant, e_multiplayer_team team, e_multiplayer_team_designator team_designator, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out);
extern void game_engine_variant_team_get_model_for_initial_designator(c_game_variant const * variant, e_multiplayer_team team, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out);
extern void game_engine_variant_team_get_visible_model_and_team(c_game_variant const * variant, e_multiplayer_team team, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, e_multiplayer_team * team_out, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out);
extern bool game_engine_variant_team_get_color_override(c_game_variant const * variant, e_multiplayer_team team, rgb_color * out_color);
extern bool game_engine_variant_team_get_ui_text_tint_color_override(c_game_variant const * variant, e_multiplayer_team team, bool allow_invalid_team, argb_color * out_color);
extern bool game_engine_variant_team_get_ui_bitmap_tint_color_override(c_game_variant const * variant, e_multiplayer_team team, bool allow_invalid_team, argb_color * out_color);

extern bool game_engine_variant_team_get_ui_text_tint_color_override(
    c_game_variant const * variant,
    e_multiplayer_team team,
    bool use_override,
    argb_color * out_color);

extern bool game_engine_variant_team_get_ui_bitmap_tint_color_override(
    c_game_variant const * variant,
    e_multiplayer_team team,
    bool use_override,
    argb_color * out_color);

/* ---------- globals */

extern char const * global_multiplayer_team_names[];

/* ---------- public code */

#endif // __GAME_ENGINE_TEAM_H__
