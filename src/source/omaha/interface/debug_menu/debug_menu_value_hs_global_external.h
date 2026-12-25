#ifndef __DEBUG_MENU_VALUE_HS_GLOBAL_EXTERNAL_H__
#define __DEBUG_MENU_VALUE_HS_GLOBAL_EXTERNAL_H__
#pragma once

/* ---------- headers */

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
    hs_global_external const * m_global;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_VALUE_HS_GLOBAL_EXTERNAL_H__

