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

/* ---------- definitions */

struct s_cui_component_screen_definition
{
    long data[31]; // 0x7C bytes
};

/* ---------- prototypes */

/* ---------- globals */

extern long const k_cui_default_resolution;
extern long const k_cui_default_theme;

/* ---------- public code */

#endif // __CUI_DEFINITIONS_H__
