#pragma once
#ifndef __USER_INTERFACE_WIDGET_GROUP_H__
#define __USER_INTERFACE_WIDGET_GROUP_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_user_interface_color_preset
{
    long name;
    argb_color color;
};

struct s_user_interface_color_list
{
    s_tag_block player_text_tint_colors;
    s_tag_block team_text_tint_colors;
    s_tag_block player_bitmap_tint_colors;
    s_tag_block team_bitmap_tint_colors;
};

struct s_user_interface_shared_globals
{
    unsigned char pad_0[0x84];
    s_tag_block color_presets;
    s_tag_block color_lists;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_WIDGET_GROUP_H__
