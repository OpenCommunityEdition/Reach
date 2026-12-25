#pragma once
#ifndef __MEGALOGAMENGINE_USER_DEFINED_OPTIONS_H__
#define __MEGALOGAMENGINE_USER_DEFINED_OPTIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"

/* ---------- constants */

enum
{
    k_maximum_user_defined_options = 16,
    k_maximum_user_defined_option_values = 8,
};

/* ---------- definitions */

struct s_user_defined_option_value
{
    short value;
    unsigned char name_string_index;
    unsigned char description_string_index;
};

struct s_user_defined_option
{
    unsigned char name_string_index;
    unsigned char description_string_index;
    bool is_ranged_option;
    unsigned char default_value_index;
    long default_value;
    c_static_stack<s_user_defined_option_value, k_maximum_user_defined_option_values> values;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_USER_DEFINED_OPTIONS_H__

