#pragma once
#ifndef __ASYNC_COMPARE_PRIVATE_H__
#define __ASYNC_COMPARE_PRIVATE_H__

/* ---------- headers */

#include "foundation\threadlib\async\async_setup.h"

/* ---------- constants */

/* ---------- definitions */

struct s_async_task_compare_data
{
    long priority;
    e_async_completion (*work_callback)(void *);
    void const * task_data;
};

struct s_async_task_compare_interface
{
    void (*begin)(unsigned char * context);
    bool (*compare)(unsigned char * context, s_async_task_compare_data const * a, s_async_task_compare_data const * b);
    void (*end)(unsigned char * context);
};

class c_async_task_element_comparer
{
public:
    c_async_task_element_comparer(long thread_index);
    ~c_async_task_element_comparer(void);
    bool operator()(s_async_task_element const & a, s_async_task_element const & b);

private:
    unsigned char m_context[128];
    long m_thread_index;
};

/* ---------- prototypes */

extern s_async_task_compare_interface * async_setup_get_compare_interface_for_thread(long thread_index);

/* ---------- globals */

/* ---------- public code */

#endif // __ASYNC_COMPARE_PRIVATE_H__

