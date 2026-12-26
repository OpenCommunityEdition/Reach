#pragma once
#ifndef __SYSTEM_EXCEPTION_WINDOWS_H__
#define __SYSTEM_EXCEPTION_WINDOWS_H__

/* ---------- headers */

#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

struct s_exception_pointers;
struct s_exception_information;

struct s_windows_exception_information
{
    DWORD thread_id;
    CONTEXT context;
    DWORD exception_code;
    DWORD exception_flags;
    void * exception_address;
    DWORD parameter_count;
    ULONG_PTR parameters[4];
};

/* ---------- prototypes */

void system_build_exception_information(s_exception_pointers * exception_pointers, s_exception_information * exception_information);

/* ---------- globals */

/* ---------- public code */

#endif // __SYSTEM_EXCEPTION_WINDOWS_H__

