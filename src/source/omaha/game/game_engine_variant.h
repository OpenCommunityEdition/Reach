#ifndef __GAME_ENGINE_VARIANT_H__
#define __GAME_ENGINE_VARIANT_H__
#pragma once

/* ---------- headers */

#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"

/* ---------- constants */

/* ---------- definitions */

enum e_map_id;
enum e_player_color_index;
enum e_player_model_choice;
union rgb_color;

template<long k_maximum_count>
class c_static_wchar_string;

/* ---------- prototypes */

template<typename t_definition>
extern void set_variant(t_definition const * definition, c_game_engine_base_variant * base_variant);

extern c_game_variant const * current_game_variant(void);
extern bool game_engine_variant_is_valid(c_game_variant const * variant);
extern void game_engine_variant_describe_invalidity(c_game_variant const * variant);
extern bool game_engine_variant_has_teams(c_game_variant const * variant);
extern bool game_engine_variant_validate(c_game_variant * variant);
extern rgb_color game_engine_variant_get_team_color(c_game_variant const * variant, e_multiplayer_team team);
extern void game_engine_variant_get_player_and_team_colors(c_game_variant const * variant, e_player_model_choice player_model_choice, e_multiplayer_team team, bool use_white, c_enum_no_init<e_player_color_index, char, -1, 32, s_default_enum_string_resolver> const * const color_indices, rgb_color * const colors);
extern c_game_variant * build_default_game_variant(c_game_variant * buffer, e_game_engine_type game_engine_type);
extern long game_engine_tag_defined_variant_get_default_variant_count(e_game_engine_type game_engine_type);
extern bool game_engine_tag_defined_variant_get_built_in_variant(e_game_engine_type game_engine_type, long variant_index, c_game_variant * game_variant);
extern long game_engine_tag_defined_variant_get_default_variant_index(c_game_variant const * variant);
extern bool game_engine_tag_defined_variant_get_strings(e_game_engine_type game_engine_type, long variant_index, c_static_wchar_string<48> * name, c_static_wchar_string<256> * description);
extern long game_engine_variant_get_maximum_team_count(c_game_variant const * variant, e_map_id map_id);

#endif // __GAME_ENGINE_VARIANT_H__
