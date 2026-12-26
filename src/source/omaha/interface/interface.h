#pragma once
#ifndef __INTERFACE_H__
#define __INTERFACE_H__

#include "omaha\text\draw_string.h"

enum e_text_style
{
    _text_style_none = -1,
};

extern void interface_set_bitmap_text_draw_mode(c_draw_string * draw_string, e_font_id font, e_text_style style, e_text_justification justification, unsigned long color, short a6, short a7);

extern bool interface_is_split_screen(void);

#endif // __INTERFACE_H__
