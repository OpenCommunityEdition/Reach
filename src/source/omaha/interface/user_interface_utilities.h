#pragma once
#ifndef __USER_INTERFACE_UTILITIES_H__
#define __USER_INTERFACE_UTILITIES_H__

/* ---------- headers */

#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string;

/* ---------- prototypes */

extern bool user_interface_global_string_get(long string_id, c_static_wchar_string<1024> * out_string);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_UTILITIES_H__
