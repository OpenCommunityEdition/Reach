#pragma once
#ifndef __SYSTEM_EXECUTABLE_WINDOWS_H__
#define __SYSTEM_EXECUTABLE_WINDOWS_H__

/* ---------- headers */

#include "omaha\cseries\cseries_strings.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool debug_get_binary_filename(c_static_string<260> * out_filename);

/* ---------- globals */

/* ---------- public code */


extern char k_read_only_data_start;
extern char k_read_only_data_end;

extern bool system_executable_is_address_constant_and_static(void const volatile * address);

#endif // __SYSTEM_EXECUTABLE_WINDOWS_H__
