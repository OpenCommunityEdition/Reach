#pragma once
#ifndef __USER_INTERFACE_HS_H__
#define __USER_INTERFACE_HS_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

class c_hs_thread_handle
{
public:
    typedef long c_hs_thread_handle::* t_safe_bool;

    c_hs_thread_handle(void);
    explicit c_hs_thread_handle(long thread_index);
    ~c_hs_thread_handle(void);

    void release(void);
    void swap(c_hs_thread_handle & other);
    long get_name(void) const;

    operator t_safe_bool(void) const;

private:
    long m_thread_index;
};

/* ---------- prototypes */

extern long user_interface_start_hs_script_by_index(long script_index);
extern long user_interface_start_hs_script_by_name(long script_name);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_HS_H__
