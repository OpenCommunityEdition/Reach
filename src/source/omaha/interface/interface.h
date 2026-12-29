#pragma once
#ifndef __INTERFACE_H__
#define __INTERFACE_H__

#include "omaha\text\draw_string.h"

enum e_text_style
{
    _text_style_none = -1,
    _text_style_plain = -1,
    _text_style_bold = 0,
    _text_style_italic,
    _text_style_condense,
    _text_style_underline,
    k_text_style_count,
};

extern void interface_initialize(void);
extern void interface_initialize_for_new_map(void);
extern void interface_dispose_from_old_map(void);
extern void interface_dispose(void);
extern long interface_get_tag_index(short interface_tag_index);
extern argb_color * interface_get_rgb_color(short interface_color_table_index, short color_index, argb_color * color);
extern argb_color * interface_get_real_argb_color(short interface_color_table_index, short color_index, argb_color * color);
extern void interface_set_bitmap_text_draw_mode(c_draw_string * draw_string, e_font_id font, e_text_style style, e_text_justification justification, unsigned long color, short a6, short a7);

extern void interface_draw_fullscreen_overlays(void);

extern bool interface_is_split_screen(void);

#endif // __INTERFACE_H__
