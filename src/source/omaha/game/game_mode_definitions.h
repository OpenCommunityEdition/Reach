#pragma once
#ifndef __GAME_MODE_DEFINITIONS_H__
#define __GAME_MODE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_type
{
    _game_type_campaign = 0,
    _game_type_firefight,
    _game_type_multiplayer,
    k_game_type_count
};

enum e_game_activity_type
{
    _game_activity_type_custom_game = 0,
    _game_activity_type_matchmaking,
    k_game_activity_type_count
};

enum e_game_type_player_count
{
    _game_type_player_count_any = 0,
    _game_type_player_count_solo,
    _game_type_player_count_four_players,
    _game_type_player_count_coop,
    k_game_type_player_count_count
};

// the single flags field that s_game_mode_flags replaced
enum e_game_type_legacy
{
    _game_type_legacy_campaign_solo = 0,
    _game_type_legacy_campaign_coop,
    _game_type_legacy_firefight,
    _game_type_legacy_matchmaking_arena,
    _game_type_legacy_matchmaking_invasion,
    _game_type_legacy_matchmaking_bungie,
    _game_type_legacy_matchmaking_community,
    _game_type_legacy_custom_game,
    k_game_type_legacy_count
};

/* ---------- definitions */

struct s_string_list_definition;
struct s_tag_struct_definition;

struct s_game_mode_flags
{
    c_flags<e_game_type, unsigned char, k_game_type_count, s_default_enum_string_resolver> game_types; // 0x0
    c_flags<e_game_activity_type, unsigned char, k_game_activity_type_count, s_default_enum_string_resolver> activity_types; // 0x1
    c_flags<e_campaign_difficulty_level, unsigned char, k_campaign_difficulty_levels_count, s_default_enum_string_resolver> difficulty_levels; // 0x2
    c_enum_no_init<e_game_type_player_count, unsigned char, _game_type_player_count_any, k_game_type_player_count_count, s_default_enum_string_resolver> player_count; // 0x3
}; // 0x4

/* ---------- prototypes */

extern bool test_game_type_player_count(e_game_type_player_count game_type_player_count, long player_count);
extern bool test_allowed_game_mode_flags(s_game_mode_flags const & game_mode_flags);
extern bool test_disallowed_game_mode_flags(s_game_mode_flags const & game_mode_flags);
extern void debug_game_mode_flags_force_campaign(void);
extern void debug_game_mode_flags_force_survival(void);
extern void debug_game_mode_flags_force_multiplayer(void);
extern void debug_game_mode_flags_force_matchmaking(void);
extern void debug_game_mode_flags_force_custom_games(void);
extern void debug_game_mode_flags_force_solo(void);
extern void debug_game_mode_flags_force_four_player_coop(void);
extern void debug_game_mode_flags_force_coop(void);
extern void debug_game_mode_flags_force_difficulty(e_campaign_difficulty_level difficulty_level);
extern void version_old_allowed_game_type_flags_to_new_flags(
    c_flags<e_game_type_legacy, unsigned char, k_game_type_legacy_count, s_default_enum_string_resolver> const * old_game_type_flags,
    long old_player_count,
    c_flags<e_campaign_difficulty_level, unsigned char, k_campaign_difficulty_levels_count, s_default_enum_string_resolver> const * old_difficulty_flags,
    s_game_mode_flags * out_game_mode_flags);
extern void version_old_disallowed_game_type_flags_to_new_flags(
    c_flags<e_game_type_legacy, unsigned char, k_game_type_legacy_count, s_default_enum_string_resolver> const * old_game_type_flags,
    long old_player_count,
    c_flags<e_campaign_difficulty_level, unsigned char, k_campaign_difficulty_levels_count, s_default_enum_string_resolver> const * old_difficulty_flags,
    s_game_mode_flags * out_game_mode_flags);

/* ---------- globals */

extern char const * game_type_flags_definition_strings[k_game_type_legacy_count];
extern s_string_list_definition game_type_flags_definition;
extern s_tag_struct_definition game_mode_flags_struct;

/* ---------- public code */

#endif // __GAME_MODE_DEFINITIONS_H__

