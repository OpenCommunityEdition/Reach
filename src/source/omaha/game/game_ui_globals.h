#pragma once
#ifndef __GAME_UI_GLOBALS_H__
#define __GAME_UI_GLOBALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_globals_interface_tag_references
{
    s_tag_reference obsolete1;
    s_tag_reference obsolete2;
    s_tag_reference screen_color_table;
    s_tag_reference hud_color_table;
    s_tag_reference editor_color_table;
    s_tag_reference dialog_color_table;
    s_tag_reference motion_sensor_sweep_bitmap;
    s_tag_reference motion_sensor_sweep_bitmap_mask;
    s_tag_reference multiplayer_hud_bitmap;
    s_tag_reference unused;
    s_tag_reference motion_sensor_blip_bitmap;
    s_tag_reference interface_goo_map1;
    s_tag_reference interface_goo_map2;
    s_tag_reference interface_goo_map3;
    s_tag_reference mainmenu_ui_globals;
    s_tag_reference singleplayer_ui_globals;
    s_tag_reference multiplayer_ui_globals;
    s_tag_reference chud_globals;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_UI_GLOBALS_H__
