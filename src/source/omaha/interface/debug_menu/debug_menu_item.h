#pragma once
#ifndef __DEBUG_MENU_ITEM_H__
#define __DEBUG_MENU_ITEM_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_main.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu;
class c_font_cache_base;
union argb_color;
union int16_point2d;

class c_debug_menu_item
{
public:
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int size, void * address);

    c_debug_menu_item(c_debug_menu * menu, char const * name, c_debug_menu * child, bool active, bool constant_name);
    ~c_debug_menu_item(void);

    virtual void update(void);
    virtual void render(c_font_cache_base * font_cache, int16_point2d const & position);
    virtual void notify_selected(void);
    virtual void open(void);
    virtual void notify_left(void)
    {
    }
    virtual void notify_right(void)
    {
    }
    virtual argb_color const * get_enabled_color(void);
    virtual argb_color const * get_background_color(void);

    void set_name(char const * name);
    char const * get_name(void) const;
    bool get_active(void) const
    {
        return m_active;
    }
    void set_active(bool active)
    {
        m_active = active;
    }
    c_debug_menu * get_menu(void)
    {
        return m_menu_ref;
    }
    c_debug_menu * get_child(void);
    void set_data(long data)
    {
        m_data = data;
    }

protected:
    bool get_is_selection(void);
    short get_index(void);

private:
    char * m_name;              // 0x04
    c_debug_menu * m_menu_ref;  // 0x08
    c_debug_menu * m_child_ref; // 0x0C
    bool m_active;              // 0x10
    long m_data;                // 0x14
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_debug_menu * c_debug_menu_item::get_child(void)
{
    return m_child_ref;
}

#endif // __DEBUG_MENU_ITEM_H__
