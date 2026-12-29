#pragma once
#ifndef __EMBLEMS_H__
#define __EMBLEMS_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_emblem_info_flags
{
    _emblem_info_flag_alternate_foreground_channel_off = 0,
    _emblem_info_flag_flip_foreground,
    _emblem_info_flag_flip_background,
    k_emblem_info_flags_count = 3,
};

enum e_player_color_index;

/* ---------- definitions */

typedef c_flags_no_init<e_emblem_info_flags, unsigned char, k_emblem_info_flags_count> c_emblem_info_flags;
typedef c_enum_no_init<e_player_color_index, char, -1, 32> c_emblem_player_color_index;

struct fRGBA;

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

extern argb_color player_emblem_get_argb_color(long color_index);
extern rgb_color player_emblem_get_rgb_color(long color_index);
extern void fRGBA_color_to_real_vector4d_color(fRGBA const * in_color, real_vector4d * out_color);
extern bool emblem_set_render_constants_from_user_interface(s_emblem_info const * emblem_info);
extern s_emblem_info * emblem_get_render_constants_emblem_info_from_user_interface(s_emblem_info * emblem_info);

/* ---------- globals */

/* ---------- public code */

#endif // __EMBLEMS_H__
