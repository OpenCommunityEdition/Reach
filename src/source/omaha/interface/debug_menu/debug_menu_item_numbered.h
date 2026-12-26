#pragma once
#ifndef __DEBUG_MENU_ITEM_NUMBERED_H__
#define __DEBUG_MENU_ITEM_NUMBERED_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_item.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_item_numbered :
    public c_debug_menu_item
{
public:
    c_debug_menu_item_numbered(c_debug_menu * menu, char const * name, c_debug_menu * child, bool active);
    virtual void render(c_font_cache_base * font_cache, int16_point2d const & position);

protected:
    void render_number(c_font_cache_base * font_cache, int16_point2d const & position);
    static short get_indent(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_ITEM_NUMBERED_H__

