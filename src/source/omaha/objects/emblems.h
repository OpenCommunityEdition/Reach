#pragma once
#ifndef __EMBLEMS_H__
#define __EMBLEMS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_emblem_info_flags
{
    k_emblem_info_flags_count = 3,
};

enum e_player_color_index;

/* ---------- definitions */

struct s_emblem_info
{
    unsigned char foreground_emblem_index;
    unsigned char background_emblem_index;
    c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> emblem_info_flags;
    c_enum_no_init<e_player_color_index, char, -1, 32> primary_color_index;
    c_enum_no_init<e_player_color_index, char, -1, 32> secondary_color_index;
    c_enum_no_init<e_player_color_index, char, -1, 32> background_color_index;
    unsigned short pad_06;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EMBLEMS_H__
