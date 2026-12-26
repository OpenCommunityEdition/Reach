#pragma once
#ifndef __GAME_LAUNCH_H__
#define __GAME_LAUNCH_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_options.h"

/* ---------- constants */

enum e_game_launch_option_bit
{
    _game_launch_force_map_bit = 0,
    _game_launch_one_time_only_bit = 1,
    k_number_of_game_launch_bits = 2
};

/* ---------- definitions */

struct s_game_options_launch_settings
{
    s_game_options_launch_settings(void);

    long field_000;
    c_static_string<256> scenario_path;
    e_campaign_difficulty_level campaign_difficulty; // 0x104
    e_game_mode game_mode; // 0x108
    unsigned long launch_flags; // 0x10C
    c_static_string<128> initial_script_name; // 0x110
    c_static_string<128> insertion_zone_set_name; // 0x190
};

/* ---------- prototypes */

extern bool game_options_get_launch_settings(s_game_options * options, bool map_change_already_pending);
extern bool game_launch_get_settings(s_game_options_launch_settings * out_launch_settings);
extern bool game_options_read_launch_settings_from_string(char const * string, s_game_options_launch_settings * out_launch_settings);
extern bool game_launch_get_initial_script_name(c_static_string<128> * out_initial_script_name);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_LAUNCH_H__

