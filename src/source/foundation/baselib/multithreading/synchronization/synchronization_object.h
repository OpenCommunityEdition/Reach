#ifndef __SYNCHRONIZATION_OBJECT_H__
#define __SYNCHRONIZATION_OBJECT_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\datatypes\flags.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

enum
{
    k_synchronization_maximum_registered_threads = 23
};

enum
{
    k_synchronization_object_id_invalid = -1,
    k_synchronization_group_base = 0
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

#define SYNCHRONIZATION_OBJECT_GROUP(object_id) ((long)(((object_id) >> 28) & 0xF))
#define SYNCHRONIZATION_OBJECT_TYPE(object_id) (((object_id) >> 24) & 0xF)

#ifndef VALID_HANDLE
#define VALID_HANDLE(handle) ((handle) != NULL && (handle) != INVALID_HANDLE_VALUE)
#endif

/* ---------- definitions */

struct s_synchronization_handle
{
    union
    {
        unsigned long object_id;
        struct
        {
            unsigned long m_group : 4;
            unsigned long m_rest : 28;
        };
    };
};

class c_synchronization_object
{
public:
    void initialize(unsigned long object_id);
    void reset(void);
    unsigned long get_object_id(void) const;
    long get_synchronization_group_index(void) const;
    char const * get_name(void) const;
    long get_lock_node_index(void) const;
    void set_lock_node_index(long lock_node_index);
    bool get_non_stack_ordering(void) const;
    void set_non_stack_ordering(bool non_stack_ordering);
    long get_locking_thread(void) const;
    long get_lock_count(void) const;
    void set_lock_count(long thread_index, long lock_count);
    void increment_lock_count(long thread_index);
    void decrement_lock_count(void);
    void acquire_prerequisites(void) const;
    void release_prerequisites(void) const;

private:
    unsigned long m_object_id;
    s_flags<e_synchronization_object_flags, unsigned long, k_synchronization_object_flags_count> m_flags;
    long m_lock_node_index;
    c_interlocked_int32 m_locking_thread;
    c_interlocked_int32 m_lock_count;
};

class c_synchronization_handle : public c_synchronization_object
{
public:
    c_synchronization_handle(void) : m_handle(reinterpret_cast<void *>(-1))
    {
    }
    void * get_handle(void) const;
    void set_handle(void * handle);

private:
    void * m_handle;
};

/* ---------- prototypes */

extern bool synchronization_object_group_created(long group_index);

/* ---------- globals */

/* ---------- public code */

inline void c_synchronization_object::initialize(unsigned long object_id)
{
    m_object_id = object_id;
    m_lock_node_index = NONE;
    m_flags.clear();
    reset();
}

inline void c_synchronization_object::set_lock_node_index(long lock_node_index)
{
    m_lock_node_index = lock_node_index;
}

inline void c_synchronization_object::reset(void)
{
    m_locking_thread.set(NONE);
    m_lock_count.set(0);
}

#endif // __SYNCHRONIZATION_OBJECT_H__

