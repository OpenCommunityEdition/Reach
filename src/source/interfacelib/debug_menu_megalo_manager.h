#pragma once
#ifndef __DEBUG_MENU_MEGALO_MANAGER_H__
#define __DEBUG_MENU_MEGALO_MANAGER_H__

/* ---------- headers */

#include "interfacelib\debug_menu_item_megalo_user_defined_option.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "blamlib\megalogamengine_user_defined_options.h"
#include "omaha\interface\debug_menu\debug_menu_scroll.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_megalo_manager :
    public c_debug_menu_scroll
{
public:
    c_debug_menu_megalo_manager(c_debug_menu * parent);
    virtual void notify_activated(void);
    virtual void notify_closed(void);

private:
    void rebuild_menu(void);

    char m_user_defined_option_items[k_maximum_user_defined_options][sizeof(c_debug_menu_item_megalo_user_defined_option)];
    long m_user_defined_option_item_count;
};

/* ---------- prototypes */

extern void debug_menu_megalo_manager_add_if_necessary(c_debug_menu * menu);

extern void debug_menu_megalo_manager_notify_changed_variant(void);

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_MEGALO_MANAGER_H__

