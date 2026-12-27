#ifndef __FORGE_MENUS_H__
#define __FORGE_MENUS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_long_property_enum_table;

class c_forge_menu_item_base
{
public:
    enum e_forge_menu_item_type
    {
        k_forge_menu_item_type_count = 3,
    };
};

class c_forge_menu_value_list_base
{
public:
    enum e_forge_menu_value_type
    {
        k_forge_menu_value_type_count = 4,
    };
};

/* ---------- prototypes */

extern void forge_load_forge(enum e_controller_index controller_index, long screen_name);

/* ---------- globals */

extern c_cui_long_property_enum_table g_forge_menu_item_type_enum_table;
extern c_cui_long_property_enum_table g_forge_menu_value_type_enum_table;

/* ---------- public code */

#endif // __FORGE_MENUS_H__

