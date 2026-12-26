#pragma once
#ifndef __GAME_ENGINE_GROUP_H__
#define __GAME_ENGINE_GROUP_H__

/* ---------- headers */

#include "omaha\ai\ai_traits.h"
#include "omaha\game\game_engine_traits_structures.h"

/* ---------- constants */

enum
{
    GAME_ENGINE_SETTINGS_DEFINITION_TAG = 'wezr'
};

/* ---------- definitions */

struct s_game_engine_player_traits;
struct s_game_engine_settings_definition;
struct s_game_engine_sandbox_variant_definition;

struct s_game_engine_ai_traits_list
{
    long name;
    s_game_engine_ai_traits traits;
};

struct s_game_engine_survival_variant_definition;
struct s_game_engine_campaign_variant_definition;

/* ---------- prototypes */

extern bool game_engine_team_options_new_block_proc(void *block);
extern s_game_engine_settings_definition const * game_engine_settings_try_and_get(void);
extern s_game_engine_ai_traits const * game_engine_settings_ai_traits_get_by_name(long name);
extern s_game_engine_player_traits const * game_engine_settings_player_traits_get_by_name(long name);
extern s_game_engine_sandbox_variant_definition const * game_engine_settings_sandbox_variant_definition_get_by_name(long name);
extern s_game_engine_sandbox_variant_definition const * game_engine_settings_sandbox_variant_definition_get_by_name(char const *name);
extern s_game_engine_survival_variant_definition const * game_engine_settings_survival_variant_definition_get_by_name(long name);
extern s_game_engine_survival_variant_definition const * game_engine_settings_survival_variant_definition_get_by_name(char const *name);
extern s_game_engine_campaign_variant_definition const * game_engine_settings_campaign_variant_definition_get_by_name(long name);
extern s_game_engine_campaign_variant_definition const * game_engine_settings_campaign_variant_definition_get_by_name(char const *name);
extern s_game_engine_base_variant_definition const * game_engine_settings_variant_definition_get_by_name(long name, s_tag_block const *tag_block, long variant_size);
extern s_game_engine_base_variant_definition const * game_engine_settings_variant_definition_get_by_name(char const *name, s_tag_block const *tag_block, long variant_size);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_GROUP_H__
