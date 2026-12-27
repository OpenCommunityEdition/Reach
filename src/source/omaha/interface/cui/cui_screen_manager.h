#ifndef __CUI_SCREEN_MANAGER_H__
#define __CUI_SCREEN_MANAGER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

enum e_surface;
class c_cui_screen_widget;

class c_cui_screen_manager
{
public:
    c_cui_screen_widget * load_and_add_by_name(e_window_index window_index, long screen_name, long theme_name);
    c_cui_screen_widget * load_and_add_by_name(long screen_name, s_cui_screen_parameters const * parameters);
    c_cui_screen_widget * load_and_add_by_tag_index(e_window_index window_index, long screen_tag_index, long theme_name);
    c_cui_screen_widget * load_and_add_by_tag_index(long screen_tag_index, s_cui_screen_parameters const * parameters);
    c_cui_screen_widget * load_and_insert_by_name(e_window_index window_index, long screen_name, long theme_name, long insert_index);
    bool category_active(e_cui_screen_category category) const;
    bool category_active(e_window_index window_index, e_cui_screen_category category) const;
    bool category_closing(e_window_index window_index, e_cui_screen_category category) const;
    void close_in_category(e_window_index window_index, e_cui_screen_category category);
    void close_all_in_category(e_cui_screen_category category);
    c_cui_screen_widget * get_active_in_category(e_window_index window_index, e_cui_screen_category category);
    c_cui_screen_widget * get_topmost(e_window_index window_index) const;
    bool insert(e_window_index window_index, long layer, c_cui_screen_widget * screen);
    unsigned long get_milliseconds(void) const;
    void set_reload(bool reload);
    void set_milliseconds(unsigned long milliseconds);
    void update_all(void);
    void destroy_all(void);
    c_cui_screen_widget * get_active(e_window_index window_index) const;
    void render(e_surface surface, e_window_index window_index, bool is_screenshot);

    c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> get_active_category_flags(e_window_index window_index) const
    {
        s_window const * window = get_window(window_index);
        return window->m_active_category_flags;
    }

    c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> get_closing_category_flags(e_window_index window_index) const
    {
        s_window const * window = get_window(window_index);
        return window->m_closing_category_flags;
    }

private:
    struct s_window
    {
        unsigned char m_data_00[0x94];
        c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> m_active_category_flags;
        c_flags_no_init<e_cui_screen_category, unsigned long, k_cui_screen_category_count> m_closing_category_flags;
        unsigned char m_data_9C[748 - 0x9C];
    };

    s_window const * get_window(long window_index) const;
    unsigned char m_header[0x04];
    s_window m_windows[k_number_of_render_windows];
    bool m_reload;
};

/* ---------- prototypes */

extern c_cui_screen_manager * cui_screen_manager_get(void);

extern bool cui_screen_manager_available(void);

extern void cui_screen_initialize(c_cui_screen_manager * screen_manager, c_cui_screen_widget * screen_widget, s_cui_screen_parameters const * screen_parameters);
extern long cui_get_window_resolution_name(e_window_index window_index);
extern void cui_screen_manager_initialize_for_new_map(void);
extern void cui_screen_manager_dispose_from_old_map(void);

/* ---------- globals */

extern long const k_cui_default_theme;

/* ---------- public code */

inline c_cui_screen_widget * c_cui_screen_manager::load_and_add_by_name(long screen_name, s_cui_screen_parameters const * parameters)
{
    assert_decomp(parameters, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_screen_manager.h", 123);
    return load_and_add_by_name(parameters->m_window_index, screen_name, parameters->m_unknown_08);
}

inline c_cui_screen_widget * c_cui_screen_manager::load_and_add_by_tag_index(long screen_tag_index, s_cui_screen_parameters const * parameters)
{
    assert_decomp(parameters, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_screen_manager.h", 132);
    return load_and_add_by_tag_index(parameters->m_window_index, screen_tag_index, parameters->m_unknown_08);
}

inline c_cui_screen_manager::s_window const * c_cui_screen_manager::get_window(long window_index) const
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_manager.h"
#line 150 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_manager.h"
    assert_tag_debug_untracked_jul_11_2011(150, VALID_INDEX(window_index, k_number_of_render_windows));
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    return &m_windows[window_index];
}

inline bool c_cui_screen_manager::category_closing(e_window_index window_index, e_cui_screen_category category) const
{
    s_window const * window = get_window(window_index);
    return window->m_closing_category_flags.test(category);
}

#endif // __CUI_SCREEN_MANAGER_H__
