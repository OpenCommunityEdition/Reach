#pragma once
#ifndef __SYSTEM_OS_INTERFACE_XENON_H__
#define __SYSTEM_OS_INTERFACE_XENON_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum e_application_exit_code
{
    _application_exit_code_success = 0,
    _application_exit_code_halt = 1,
    _application_exit_code_failure = 2,
};

enum
{
    k_version_string_component_count = 3
};

/* ---------- definitions */

struct s_operating_system_version
{
    long kernel_version;
    s_static_string<32> kernel_version_string;
    long xtl_version;
    s_static_string<32> xtl_version_string;
};

/* ---------- prototypes */

typedef void (* system_function_t)(void);

extern "C" unsigned long XGetSystemVersion(char * version_string, unsigned int maximum_length);

extern system_function_t system_get_halt_function(void);
extern void system_register_exit_function(system_function_t const exit_function);
extern void system_exit_application(e_application_exit_code exit_code);
extern bool system_get_operating_system_version(s_operating_system_version * out_version);
extern long system_execute_command(char const * command);
extern long parse_version_string(char const * version_string);

/* ---------- globals */

/* ---------- public code */

#endif // __SYSTEM_OS_INTERFACE_XENON_H__
