#ifndef __CUI_SCREEN_MANAGER_H__
#define __CUI_SCREEN_MANAGER_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\user_interface_window_manager.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_widget;

class c_cui_screen_manager
{
public:
    c_cui_screen_widget * load_and_add_by_name(e_window_index window_index, long screen_name, long theme_name);
    bool category_active(e_cui_screen_category category) const;
    bool category_active(e_window_index window_index, e_cui_screen_category category) const;
    void close_in_category(e_window_index window_index, e_cui_screen_category category);
    void close_all_in_category(e_cui_screen_category category);
    c_cui_screen_widget * get_active_in_category(e_window_index window_index, e_cui_screen_category category);
    unsigned long get_milliseconds(void) const;
};

/* ---------- prototypes */

extern c_cui_screen_manager * cui_screen_manager_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SCREEN_MANAGER_H__
