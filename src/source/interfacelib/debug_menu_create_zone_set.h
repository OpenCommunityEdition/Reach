#pragma once
#ifndef __DEBUG_MENU_CREATE_ZONE_SET_H__
#define __DEBUG_MENU_CREATE_ZONE_SET_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\interface\debug_menu\debug_menu_scroll.h"

/* ---------- constants */

enum
{
    k_debug_menu_create_zone_set_maximum_structure_bsps = 16,
    k_debug_menu_create_zone_set_maximum_structure_designs = 8,
    k_debug_menu_create_zone_set_item_storage_size = 512
};

/* ---------- definitions */

class c_debug_menu_create_zone_set :
    public c_debug_menu_scroll
{
public:
    c_debug_menu_create_zone_set(c_debug_menu * parent, short num_visible, char const * name);
    virtual void notify_up(void);
    virtual void notify_down(void);
    virtual void open(void);
    virtual void notify_selected(short selection);
    virtual char const * get_caption(void);

private:
    void rebuild_menu(void);
    void update_caption(void);

    long m_item_storage[k_debug_menu_create_zone_set_item_storage_size];
    long m_item_storage_used;
    char m_caption[128];
    s_static_array<bool, k_debug_menu_create_zone_set_maximum_structure_bsps> m_structure_bsp_flags;
    s_static_array<bool, k_debug_menu_create_zone_set_maximum_structure_designs> m_structure_design_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_CREATE_ZONE_SET_H__

