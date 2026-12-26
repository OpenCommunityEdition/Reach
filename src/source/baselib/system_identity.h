#pragma once
#ifndef __SYSTEM_IDENTITY_H__
#define __SYSTEM_IDENTITY_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

struct s_system_identity_globals
{
    s_static_string<260> console_user_name;
};

extern void system_get_system_identifier(char * buffer, long maximum_length);
extern void system_set_console_user_name(char const * name);
extern bool system_get_console_user_name(char * buffer, long maximum_length);

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SYSTEM_IDENTITY_H__

