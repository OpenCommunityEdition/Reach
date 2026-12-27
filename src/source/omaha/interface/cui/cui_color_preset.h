#pragma once
#ifndef __CUI_COLOR_PRESET_H__
#define __CUI_COLOR_PRESET_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_user_interface_shared_globals;
class c_game_variant;
union argb_color;

/* ---------- prototypes */

extern bool cui_color_preset_get_named_preset(
    s_user_interface_shared_globals const * ui_shared_globals,
    long preset_name,
    argb_color * out_color);

extern bool cui_color_preset_get_player_text_tint(
    s_user_interface_shared_globals const * ui_shared_globals,
    long color_index,
    argb_color * out_color);

extern bool cui_color_preset_get_player_bitmap_tint(
    s_user_interface_shared_globals const * ui_shared_globals,
    long color_index,
    argb_color * out_color);

extern bool cui_color_preset_get_team_text_tint(
    c_game_variant const * variant,
    s_user_interface_shared_globals const * ui_shared_globals,
    long team_index,
    argb_color * out_color);

extern bool cui_color_preset_get_team_bitmap_tint(
    c_game_variant const * variant,
    s_user_interface_shared_globals const * ui_shared_globals,
    long team_index,
    argb_color * out_color);

/* ---------- globals */

/* ---------- public code */

extern bool cui_color_preset_get_player_text_tint(
    long color_index,
    argb_color * out_color);

extern bool cui_color_preset_get_player_bitmap_tint(
    long color_index,
    argb_color * out_color);

extern bool cui_color_preset_get_team_text_tint(
    c_game_variant const * variant,
    long team_index,
    argb_color * out_color);

extern bool cui_color_preset_get_team_bitmap_tint(
    c_game_variant const * variant,
    long team_index,
    argb_color * out_color);

#endif // __CUI_COLOR_PRESET_H__
