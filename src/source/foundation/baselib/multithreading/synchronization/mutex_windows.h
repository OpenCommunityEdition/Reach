#pragma once
#ifndef __MUTEX_WINDOWS_H__
#define __MUTEX_WINDOWS_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"

/* ---------- constants */

/* ---------- definitions */

enum e_mutex_recursive
{
    _mutex_recursive_0 = 0,
    _mutex_recursive_1 = 1
};

struct s_mutex
{
    s_synchronization_handle handle;
};

/* ---------- prototypes */

extern void mutex_take_internal(s_mutex mutex, e_mutex_recursive recursive);
extern void mutex_release_internal(s_mutex mutex, e_mutex_recursive recursive);

/* ---------- globals */

/* ---------- public code */

#endif // __MUTEX_WINDOWS_H__

