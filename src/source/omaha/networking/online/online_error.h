#pragma once
#ifndef __ONLINE_ERROR_H__
#define __ONLINE_ERROR_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_error_entry
{
    unsigned long error;
    char const * name;
};

/* ---------- prototypes */

extern c_static_string<256> const online_error_get_string(unsigned long hresult);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_ERROR_H__

