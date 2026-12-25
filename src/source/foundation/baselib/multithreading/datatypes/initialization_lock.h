#pragma once
#ifndef __INITIALIZATION_LOCK_H__
#define __INITIALIZATION_LOCK_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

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

private:
    t_type m_data; // 0x0
};

#endif // __INITIALIZATION_LOCK_H__

