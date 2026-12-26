#pragma once
#ifndef __DEBUG_MENU_ITEM_HS_COMMAND_H__
#define __DEBUG_MENU_ITEM_HS_COMMAND_H__

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_item_numbered.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_item_hs_command :
    public c_debug_menu_item_numbered
{
public:
    c_debug_menu_item_hs_command(c_debug_menu * menu, char const * name, char const * command);

    virtual void notify_selected(void);
    virtual argb_color const * get_enabled_color(void);

private:
    char * m_command;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_ITEM_HS_COMMAND_H__

