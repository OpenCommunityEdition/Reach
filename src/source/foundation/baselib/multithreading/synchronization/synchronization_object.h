#ifndef __SYNCHRONIZATION_OBJECT_H__
#define __SYNCHRONIZATION_OBJECT_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\flags.h"

/* ---------- constants */

enum
{
    k_synchronization_maximum_registered_threads = 23
};

enum e_synchronization_object_type
{
    _synchronization_object_type_critical_section = 1,
    _synchronization_object_type_mutex = 2,
};

enum e_synchronization_object_flags
{
    _synchronization_object_non_stack_ordering_bit = 0,
    k_synchronization_object_flags_count
};

#define SYNCHRONIZATION_OBJECT_GROUP(object_id) (((object_id) >> 28) & 0xF)
#define SYNCHRONIZATION_OBJECT_TYPE(object_id) (((object_id) >> 24) & 0xF)

/* ---------- definitions */

struct s_synchronization_handle
{
    unsigned long m_group : 4;
    unsigned long m_rest : 28;
};

class c_interlocked_int32
{
public:
    long set(long value);

private:
    long volatile m_value;
};

class c_synchronization_object
{
public:
    long get_synchronization_group_index(void) const;
    char const * get_name(void) const;
    void acquire_prerequisites(void) const;
    void release_prerequisites(void) const;

private:
    unsigned long m_object_id;
    s_flags<e_synchronization_object_flags, unsigned long, k_synchronization_object_flags_count> m_flags;
    long m_lock_node_index;
    c_interlocked_int32 m_locking_thread_index;
    c_interlocked_int32 m_lock_count;
};

/* ---------- prototypes */

extern bool synchronization_object_group_created(long group_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SYNCHRONIZATION_OBJECT_H__

