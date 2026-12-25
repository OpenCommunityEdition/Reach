#ifndef __CUI_SCREEN_WIDGET_H__
#define __CUI_SCREEN_WIDGET_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum e_gui_location
{
    _gui_location_none = -1,
    _gui_location_main_menu = 0,
};

/* ---------- definitions */

class c_cui_component;

class c_cui_screen_widget :
    public c_cui_widget
{
public:
    bool evaluate_string(c_cui_component const * component, long string_id, wchar_t * buffer, unsigned int buffer_size);
    bool is_controller_index_input(e_controller_index controller_index) const
    {
        return m_controller_flags.test(controller_index);
    }
    bool get_recognize_unsigned_in_input(void) const
    {
        return test_flag(24);
    }
    void set_controller_index_input(e_controller_index controller_index, bool value);
    void set_close_on_sign_out(bool close_on_sign_out);
    e_gui_location get_gui_location(void) const;
    c_enum<e_cui_screen_category, long, _cui_screen_category_none, k_cui_screen_category_count> get_category(void) const;
    void transition_in(void);

private:
    c_flags_no_init<e_controller_index, unsigned char, k_number_of_controllers> m_controller_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SCREEN_WIDGET_H__
