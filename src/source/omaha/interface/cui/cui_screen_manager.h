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
    void set_reload(bool reload);
    void set_milliseconds(unsigned long milliseconds);
    unsigned long get_milliseconds(void) const;
    void update_all(void);
    void destroy_all(void);
    bool category_active(e_cui_screen_category category) const;
    bool category_active(e_window_index window_index, e_cui_screen_category category) const;
    bool category_closing(e_window_index window_index, e_cui_screen_category category) const;
    void close_in_category(e_window_index window_index, e_cui_screen_category category);
    void close_all_in_category(e_cui_screen_category category);
    c_cui_screen_widget * get_active(e_window_index window_index) const;
    c_cui_screen_widget * get_active_in_category(e_window_index window_index, e_cui_screen_category category);
    c_cui_screen_widget * load_and_add_by_name(e_window_index window_index, long screen_name, long theme_name);
    c_cui_screen_widget * load_and_add_by_tag_index(e_window_index window_index, long tag_index, long theme);
    void render(e_surface surface, e_window_index window_index, bool is_screenshot);

private:
    unsigned long m_milliseconds;
    unsigned char m_data[0x1188];
    bool m_reload;
};

/* ---------- prototypes */

extern c_cui_screen_manager * cui_screen_manager_get(void);
extern void cui_screen_manager_initialize_for_new_map(void);
extern void cui_screen_manager_dispose_from_old_map(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SCREEN_MANAGER_H__
