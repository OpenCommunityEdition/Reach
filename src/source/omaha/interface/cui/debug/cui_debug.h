#pragma once
#ifndef __CUI_DEBUG_H__
#define __CUI_DEBUG_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_vector.h"
#include "omaha\interface\cui\debug\cui_debug_path.h"

/* ---------- constants */

enum
{
    k_cui_debug_maximum_watches = 16,
};

/* ---------- definitions */

struct s_cui_debug_state
{
    s_cui_debug_state(void);

    c_cui_static_vector<s_cui_debug_path, k_cui_debug_maximum_watches> property_watches;
    c_cui_static_vector<s_cui_debug_path, k_cui_debug_maximum_watches> binding_watches;
};

/* ---------- prototypes */

s_cui_debug_state * cui_debug_get_global_state(void);
s_cui_debug_state * cui_debug_get_state(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_DEBUG_H__
