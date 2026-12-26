#pragma once
#ifndef __PLAYER_LOADOUT_UTILITIES_H__
#define __PLAYER_LOADOUT_UTILITIES_H__

/* ---------- headers */

#include "omaha\game\game_engine_loadout_traits.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool game_engine_get_loadouts_enabled_for_player(long player_index);
extern bool game_engine_get_loadouts_enabled_for_player(long player_index, e_loadout_palette_type loadout_palette_type);
extern bool loadout_player_loadout_menu_is_available(long player_index);
extern void player_sanitize_loadout_index(long player_index);
extern long loadout_palette_remap_visible_loadout_index(e_loadout_palette_type loadout_palette_type, long visible_loadout_index);
extern void player_set_starting_loadout_index_networked(long player_index, long loadout_index);
extern void loadout_reset_player_loadouts_for_new_round(void);
extern void player_set_loadout_palette_to_default(long player_index);
extern void player_set_loadout_palette_to_elite_default(long player_index);
extern void player_set_loadout_palette_type(long player_index, e_loadout_palette_type loadout_palette_type);
extern void team_designator_set_loadout_palette_type(enum e_multiplayer_team_designator team_designator, e_loadout_palette_type loadout_palette_type);
extern e_loadout_palette_type player_get_loadout_palette(long player_index);
extern long player_get_loadout_index(long player_index);
extern void player_set_loadout_index(long player_index, long loadout_index);
extern e_loadout_palette_type player_get_last_loadout_palette(long player_index);
extern long player_get_last_loadout_index(long player_index);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_LOADOUT_UTILITIES_H__
