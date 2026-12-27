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
    c_async_profile_interface(void);
    virtual void register_profile_blocks(char const ** block_names, long block_count) = 0;
    virtual void start_profile_block(char const * block_name, unsigned char * const block_data) = 0;
    virtual void end_profile_block(unsigned char * const block_data) = 0;
    virtual ~c_async_profile_interface(void);

    void begin_block(char const * name, c_async_profile_block * block);
    void end_block(c_async_profile_block * block);
};

class c_async_profile_block
{
public:
    c_async_profile_block(char const * name);
    ~c_async_profile_block(void);

    unsigned char m_data[128];
};

inline void c_async_profile_interface::begin_block(char const * name, c_async_profile_block * block)
{
    start_profile_block(name, block->m_data);
}

inline void c_async_profile_interface::end_block(c_async_profile_block * block)
{
    end_profile_block(block->m_data);
}

/* ---------- prototypes */

extern void async_profile_get_statistics_for_thread(long thread_index, s_async_thread_statistics * statistics);
extern long async_profile_get_total_tasks_added(void);
extern char const * async_profile_get_block_name(e_async_profile_blocks block);
extern void async_profile_record_task_timings(s_async_thread_context * thread_context, long priority, unsigned long milliseconds);

/* ---------- globals */

/* ---------- public code */

#endif // __ASYNC_PROFILE_H__

