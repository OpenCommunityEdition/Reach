#pragma once
#ifndef __ASYNC_PROFILE_H__
#define __ASYNC_PROFILE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\threadlib\async\async.h"

/* ---------- constants */

enum e_async_profile_blocks
{
    _async_profile_block_thread_tick = 0,
    _async_profile_block_add_task = 1,
    k_async_profile_block_count = 2
};

/* ---------- definitions */

struct s_async_thread_context;
class c_async_profile_block;

struct s_async_task_priority_timings
{
    unsigned long maximum_milliseconds;
    unsigned long total_milliseconds;
    long task_count;
};

struct s_async_thread_statistics
{
    long work_list_size;
    long tasks_completed;
    long full_count;
    s_static_array<long, k_maximum_async_category> tasks_by_category;
    s_static_array<long, k_maximum_async_priority> tasks_by_priority;
    s_static_array<s_async_task_priority_timings, k_maximum_async_priority> priority_timings;
};

class c_async_profile_interface
{
public:
    virtual void initialize(char const * const * block_names, long block_count) = 0;
    virtual void begin_block(char const * name, c_async_profile_block * block) = 0;
    virtual void end_block(c_async_profile_block * block) = 0;
};

class c_async_profile_block
{
public:
    c_async_profile_block(char const * name);
    ~c_async_profile_block(void);

    unsigned char m_data[128];
};

/* ---------- prototypes */

extern void async_profile_get_statistics_for_thread(long thread_index, s_async_thread_statistics * statistics);
extern long async_profile_get_total_tasks_added(void);
extern char const * async_profile_get_block_name(e_async_profile_blocks block);
extern void async_profile_record_task_timings(s_async_thread_context * thread_context, long priority, unsigned long milliseconds);

/* ---------- globals */

/* ---------- public code */

#endif // __ASYNC_PROFILE_H__

