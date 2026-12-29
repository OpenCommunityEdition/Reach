#pragma once
#ifndef __CUI_SCREEN_PARAMETERS_H__
#define __CUI_SCREEN_PARAMETERS_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_screen_parameters
{
    e_window_index m_window_index;
    c_flags_no_init<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver> m_controller_flags;
    long m_unknown_08;
    long m_unknown_0C;
    bool m_unknown_10;
    long m_unknown_14;
};

class c_cui_screen_parameters : public s_cui_screen_parameters
{
public:
    c_cui_screen_parameters(e_window_index window_index, e_controller_index controller_index);
    c_cui_screen_parameters(e_window_index window_index, c_flags<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver> controller_flags);
};

/* ---------- prototypes */

extern void cui_screen_parameters_set_defaults(s_cui_screen_parameters * parameters, e_window_index window_index, e_controller_index controller_index);
extern void cui_screen_parameters_set_defaults(s_cui_screen_parameters * parameters, e_window_index window_index, c_flags<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver> controller_flags);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SCREEN_PARAMETERS_H__
