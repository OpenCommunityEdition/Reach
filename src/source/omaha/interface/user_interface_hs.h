#pragma once
#ifndef __USER_INTERFACE_HS_H__
#define __USER_INTERFACE_HS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_hs_thread_handle
{
public:
    ~c_hs_thread_handle(void);
    long get_name(void) const;

private:
    long m_thread_index;
};

/* ---------- prototypes */

extern void user_interface_hs_update(void);
extern long user_interface_start_hs_script_by_index(long index);
extern long user_interface_start_hs_script_by_name(long name);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_HS_H__

