#pragma once
#ifndef __DEBUG_MENU_ERROR_GEOMETRY_SETTINGS_H__
#define __DEBUG_MENU_ERROR_GEOMETRY_SETTINGS_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_scroll.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_error_geometry_settings :
    public c_debug_menu_scroll
{
public:
    c_debug_menu_error_geometry_settings(c_debug_menu * parent, short num_visible, char const * name);
    virtual void notify_up(void);
    virtual void notify_down(void);
    virtual void open(void);
    virtual void notify_selected(short selection);
    virtual char const * get_caption(void);

private:
    void update_caption(void);

    char m_caption[128];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_ERROR_GEOMETRY_SETTINGS_H__

