#pragma once
#ifndef __DEBUG_MENU_H__
#define __DEBUG_MENU_H__

/* ---------- headers */

#include "omaha\math\integer_math.h"

/* ---------- constants */

enum
{
    k_debug_menu_maximum_items = 128
};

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

    c_debug_menu(c_debug_menu * parent, char const * name);
    virtual void update(void);
    virtual void render(c_font_cache_base * font_cache, int16_point2d const & position);
    virtual void game_render(void);
    virtual void notify_selected(short selection);
    virtual void open(void);
    virtual char const * get_caption(void);
    virtual void notify_closed(void);
    virtual void notify_activated(void);
    void add_item(c_debug_menu_item * item);
    static void * operator new(unsigned int size);
    static short get_title_height(void);
    static short get_item_height(void);

protected:
    virtual short get_num_items_to_render(void);
    virtual void close(bool selected);
    virtual short get_value_width(void);
    virtual void notify_selection_closed(void);
    virtual void notify_selection_exited(void);
    virtual void notify_up(void);
    virtual void notify_down(void);
    virtual void notify_left(void);
    virtual void notify_right(void);
    void set_num_items(short num_items);
    void set_selection(short selection);
    void set_enabled(bool enabled);
    void render_background(c_font_cache_base * font_cache, int16_point2d const & position);
    void render_title(c_font_cache_base * font_cache, int16_point2d const & position);
    void render_caption(c_font_cache_base * font_cache, int16_point2d const & position);
    void render_global_caption(c_font_cache_base * font_cache, int16_point2d const & position);

private:
    enum
    {
        k_max_items = 128
    };

    short m_num_items;
    short m_selection;
    long m_last_up;
    long m_last_down;
    long m_last_left;
    long m_last_right;
    c_debug_menu_item * m_items[k_max_items];
    char * m_name;
    long m_name_length;
    char * m_caption;

protected:
    c_debug_menu * m_parent;

private:
    bool m_enabled;
};

/* ---------- prototypes */

extern void debug_menu_get_current_display_bounds(short_rectangle2d * bounds);

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_H__
