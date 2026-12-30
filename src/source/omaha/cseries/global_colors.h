#pragma once
#ifndef __GLOBAL_COLORS_H__
#define __GLOBAL_COLORS_H__

/* ---------- constants */

enum e_global_color
{
    _global_color_white = 0,
    _global_color_grey,
    _global_color_black,
    _global_color_red,
    _global_color_green,
    _global_color_blue,
    _global_color_cyan,
    _global_color_yellow,
    _global_color_magenta,
    _global_color_pink,
    _global_color_lightblue,
    _global_color_orange,
    _global_color_purple,
    _global_color_aqua,
    _global_color_darkgreen,
    _global_color_salmon,
    k_global_color_count,
};

/* ---------- globals */

extern union argb_color const * global_real_argb_color_table;

#endif // __GLOBAL_COLORS_H__
