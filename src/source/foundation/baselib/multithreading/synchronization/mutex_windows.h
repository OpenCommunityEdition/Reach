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
    _mutex_recursive_1,
    k_mutex_recursive_count
};

struct s_mutex
{
    s_synchronization_handle handle;
};

struct s_mutex_definition
{
    char const * name;
    bool initially_owned;
};

/* ---------- prototypes */

extern s_mutex mutex_declare(long group_index, s_mutex_definition const * definition);
extern void mutex_dependency(s_mutex parent, s_mutex child);
extern void mutex_critical_section_dependency(s_mutex parent, unsigned long child_object_id);
extern void mutex_create(c_synchronization_handle * mutex, unsigned long object_id, long lock_node_index, s_mutex_definition const * definition);
extern void mutex_destroy(c_synchronization_handle * mutex);
extern void mutex_take_internal(s_mutex mutex_handle, e_mutex_recursive recursive);
extern bool mutex_take_timeout_internal(s_mutex mutex_handle, long timeout_milliseconds);
extern void mutex_release_internal(s_mutex mutex_handle, e_mutex_recursive recursive);
extern void mutex_force_release_if_owned_by_thread(c_synchronization_handle * mutex, long thread_index);

/* ---------- globals */

/* ---------- public code */

#endif // __MUTEX_WINDOWS_H__

