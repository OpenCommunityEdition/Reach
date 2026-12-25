#pragma once
#ifndef __SYSTEM_IDENTITY_XENON_H__
#define __SYSTEM_IDENTITY_XENON_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_xenon_user_count = 4
};

/* ---------- definitions */

struct s_system_global_unique_identifier
{
    unsigned long data[4];
};

/* ---------- prototypes */

extern bool system_get_console_user_name(char * buffer, long maximum_length);
extern void system_global_unique_identifier_create(s_system_global_unique_identifier * identifier);
extern bool system_global_unique_identifiers_equal(s_system_global_unique_identifier const * identifier1, s_system_global_unique_identifier const * identifier2);
extern void system_get_user_name(char * buffer, long maximum_length);
extern void system_get_machine_name(char * buffer, long maximum_length);

/* ---------- globals */

/* ---------- public code */

#endif // __SYSTEM_IDENTITY_XENON_H__
