#ifndef __CUI_DEBUG_PATH_H__
#define __CUI_DEBUG_PATH_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\cui\cui_vector.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_debug_path
{
    struct s_element
    {
        s_element(long type);
        s_element(long type, long index);

        long type;
        long index;
    };

    s_cui_debug_path(void)
    {
    }

    s_cui_debug_path(s_element const * first, s_element const * last);

    c_cui_static_vector<s_element, 8> elements;
};

/* ---------- prototypes */

bool operator==(s_cui_debug_path::s_element const & a, s_cui_debug_path::s_element const & b);
bool operator!=(s_cui_debug_path::s_element const & a, s_cui_debug_path::s_element const & b);
bool operator==(s_cui_debug_path const & a, s_cui_debug_path const & b);
bool cui_debug_parse_path(char const * path_string, s_cui_debug_path * path);
c_static_string<256> cui_debug_path_to_string(s_cui_debug_path const & path);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_DEBUG_PATH_H__
