#pragma once
#ifndef __DEBUG_MENU_H__
#define __DEBUG_MENU_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_item;
class c_font_cache_base;
union int16_point2d;
union short_rectangle2d;

class c_debug_menu
{
public:
    bool get_enabled(void) const;
    short get_num_items(void);
    c_debug_menu_item * get_item(short index);
    short get_selection(void) const;
};

/* ---------- prototypes */

extern void debug_menu_get_current_display_bounds(short_rectangle2d * bounds);

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_H__
