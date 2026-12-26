#ifndef __CUI_DEFINITIONS_H__
#define __CUI_DEFINITIONS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_cui_screen_category
{
    _cui_screen_category_none = -1,
    _cui_screen_category_default = 0,
    _cui_screen_category_scoreboard = 1,
    _cui_screen_category_console = 6,
    _cui_screen_category_0 = 0,
    _cui_screen_category_1 = 1,
    _cui_screen_category_2 = 2,
    _cui_screen_category_3 = 3,
    _cui_screen_category_10 = 10,
    _cui_screen_category_17 = 17,
    k_cui_screen_category_count = 18
};

enum e_window_index;

/* ---------- definitions */

struct s_tag_block;
struct s_cui_overlay_camera_definition;

struct s_cui_component_screen_definition
{
    long data[31]; // 0x7C bytes
};

/* ---------- prototypes */

extern long cui_get_window_resolution_name(e_window_index window_index);
extern s_cui_overlay_camera_definition const * cui_definitions_find_overlay_camera(s_tag_block const * overlay_cameras, long resolution_name);

/* ---------- globals */

extern long const k_cui_default_resolution;
extern long const k_cui_default_theme;

/* ---------- public code */

#endif // __CUI_DEFINITIONS_H__
