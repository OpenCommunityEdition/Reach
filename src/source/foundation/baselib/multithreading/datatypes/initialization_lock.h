#pragma once
#ifndef __INITIALIZATION_LOCK_H__
#define __INITIALIZATION_LOCK_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\multithreading\threads\thread_manipulation_windows.h"

/* ---------- constants */

/* ---------- definitions */

struct s_initialization_lock_globals
{
    s_initialization_lock_globals(void);
    ~s_initialization_lock_globals(void);

    c_synchronized_int32 initialization_started;
    c_synchronized_int32 initialization_complete;
    c_synchronized_int32 thread_initializing;
    struct s_thread_id initializing_thread_id;
};

/* ---------- prototypes */

extern void initialization_lock_startup_begin(void);
extern void initialization_lock_thread_begin(void);
extern void initialization_lock_thread_end(void);
extern void initialization_lock_startup_complete(void);
extern void initialization_lock_assert_thread_read_valid(void);
extern void initialization_lock_assert_thread_write_valid(void);

/* ---------- globals */

/* ---------- public code */

template<typename t_type>
class t_initialization_lock
{
public:
    t_type const * get_const(void) const
    {
        initialization_lock_assert_thread_read_valid();
        return &m_data;
    }

    t_type * get_writable(void)
    {
        initialization_lock_assert_thread_write_valid();
        return &m_data;
    }

    t_type * get_writable_UNSAFE(void)
    {
        return &m_data;
    }

private:
    t_type m_data; // 0x0
};

#endif // __INITIALIZATION_LOCK_H__

