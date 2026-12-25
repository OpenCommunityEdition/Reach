#pragma once
#ifndef __DEBUG_MENU_SCROLL_H__
#define __DEBUG_MENU_SCROLL_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_scroll :
    public c_debug_menu
{
public:
    c_debug_menu_scroll(c_debug_menu * parent, short num_visible, char const * name);
    virtual void update(void);
    virtual void render(c_font_cache_base * font_cache, int16_point2d const & position);
    short get_num_visible(void) const;
    short get_first(void) const;
    virtual void open(void);

protected:
    virtual short get_num_items_to_render(void);

private:
    void set_first(short first);
    void set_num_visible(short num_visible);

    short m_num_visible;
    short m_first;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_SCROLL_H__

