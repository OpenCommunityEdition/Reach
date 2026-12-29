/* ---------- headers */

#include "omaha\interface\cui\cui_screen_parameters.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\cui_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_parameters.cpp"

/* ---------- public code */

c_cui_screen_parameters::c_cui_screen_parameters(e_window_index window_index, e_controller_index controller_index)
{
    cui_screen_parameters_set_defaults(this, window_index, controller_index);
}

c_cui_screen_parameters::c_cui_screen_parameters(e_window_index window_index, c_flags<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver> controller_flags)
{
    cui_screen_parameters_set_defaults(this, window_index, controller_flags);
}

void cui_screen_parameters_set_defaults(s_cui_screen_parameters * parameters, e_window_index window_index, e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(35, parameters);

    c_flags<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver> controller_flags;
    if (controller_index == k_any_controller)
    {
        controller_flags.set_all();
    }
    else if (VALID_CONTROLLER(controller_index))
    {
        controller_flags.set(controller_index, true);
    }

    cui_screen_parameters_set_defaults(parameters, window_index, controller_flags);
}

void cui_screen_parameters_set_defaults(s_cui_screen_parameters * parameters, e_window_index window_index, c_flags<e_controller_index, unsigned char, k_number_of_controllers, s_default_enum_string_resolver> controller_flags)
{
    assert_tag_debug_untracked_jul_11_2011(56, parameters);
    assert_tag_debug_untracked_jul_11_2011(57, VALID_INDEX(window_index, k_number_of_render_windows));

    parameters->m_window_index = window_index;
    parameters->m_controller_flags = controller_flags;
    parameters->m_unknown_08 = k_cui_default_theme;
    parameters->m_unknown_0C = 0x000A000A;
    parameters->m_unknown_10 = true;
    parameters->m_unknown_14 = 2;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
