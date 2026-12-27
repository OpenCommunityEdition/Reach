#ifndef __DEBUG_MENU_VALUE_HS_GLOBAL_EXTERNAL_H__
#define __DEBUG_MENU_VALUE_HS_GLOBAL_EXTERNAL_H__
#pragma once

/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\hs_globals_external.h"

/* ---------- constants */

/* ---------- definitions */

struct hs_global_external;

template<typename t_type>
class c_debug_menu_value_hs_global_external
{
public:
    c_debug_menu_value_hs_global_external(char const * variable);
    t_type get(void);
    void set(t_type value);

private:
    short m_hs_global_external_index;
    bool m_is_deterministic;
};

/* ---------- prototypes */

extern long find_hs_global_by_name(char const * hs_global_name, bool * determinize);
extern void hs_evaluate_for_debug_menu_item(c_static_string<256> const * command);
extern void set_hs_global_to_value(hs_global_external const * global_external, bool value);
extern void set_hs_global_to_value(hs_global_external const * global_external, short value);
extern void set_hs_global_to_value(hs_global_external const * global_external, long value);
extern void set_hs_global_to_value(hs_global_external const * global_external, float value);

/* ---------- globals */

/* ---------- public code */

template<typename t_type>
c_debug_menu_value_hs_global_external<t_type>::c_debug_menu_value_hs_global_external(char const * hs_global_name)
{
    assert_decomp(hs_global_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_value_hs_global_external.h", 151);
    m_hs_global_external_index = static_cast<short>(find_hs_global_by_name(hs_global_name, &m_is_deterministic));
}

template<typename t_type>
t_type c_debug_menu_value_hs_global_external<t_type>::get(void)
{
    t_type value;
    memset(&value, 0, sizeof(value));

    if (m_hs_global_external_index != NONE)
    {
        assert_decomp(hs_external_globals[m_hs_global_external_index]->pointer!=NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_value_hs_global_external.h", 164);
        value = *static_cast<t_type *>(hs_external_globals[m_hs_global_external_index]->pointer);
    }

    return value;
}

template<typename t_type>
void c_debug_menu_value_hs_global_external<t_type>::set(t_type value)
{
    if (m_hs_global_external_index != NONE)
    {
        hs_global_external const * global_external = hs_external_globals[m_hs_global_external_index];
        assert_decomp(global_external->pointer!=NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_value_hs_global_external.h", 179);
        bool old_deterministic = hs_get_interactive_scripts_deterministic();
        if (m_is_deterministic)
        {
            hs_make_interactive_scripts_deterministic(m_is_deterministic);
        }
        set_hs_global_to_value(global_external, value);
        hs_make_interactive_scripts_deterministic(old_deterministic);
    }
}

#endif // __DEBUG_MENU_VALUE_HS_GLOBAL_EXTERNAL_H__

