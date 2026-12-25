#pragma once
#ifndef __GAME_ENGINE_TEAM_H__
#define __GAME_ENGINE_TEAM_H__

/* ---------- headers */

/* ---------- constants */

enum e_map_id;
enum e_multiplayer_team;

/* ---------- definitions */

class c_game_variant;
union argb_color;

/* ---------- prototypes */

extern long game_engine_variant_get_maximum_team_count(c_game_variant const * variant, e_map_id map_id);

extern bool game_engine_variant_uses_fireteams(c_game_variant const * variant);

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

/* ---------- public code */

#endif // __GAME_ENGINE_TEAM_H__
