#pragma once
#ifndef __ASYNC_SETUP_H__
#define __ASYNC_SETUP_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"
#include "foundation\baselib\multithreading\synchronization\virtual_guard_block.h"
#include "foundation\threadlib\multithreading\datatypes\thread_safe_linked_list.h"
#include "foundation\threadlib\async\async.h"
#include "foundation\threadlib\async\async_profile.h"

/* ---------- constants */

enum
{
    k_max_async_thread_count = 4,
    k_maximum_async_work_items_per_thread = 128
};

/* ---------- definitions */

struct s_async_task_compare_interface;

struct s_async_task_element
{
    s_async_task_id task_id;
    long category;
    long priority;
    unsigned char task_data[k_maximum_async_task_data_size];
    e_async_completion (*work_callback)(void *);
    c_async_completion_flag * completion_flag;
};

struct s_async_thread_internal_statistics
{
    long tasks_completed;
    c_interlocked_int32 full_count;
    s_static_array<long, k_maximum_async_category> tasks_by_category;
    s_static_array<long, k_maximum_async_priority> tasks_by_priority;
    s_static_array<s_async_task_priority_timings, k_maximum_async_priority> priority_timings;
};

struct s_async_thread_context
{
    t_thread_safe_list<s_async_task_element> free_list;
    t_thread_safe_list<s_async_task_element> work_list;
    s_static_array<t_thread_safe_list<s_async_task_element>::s_list_element, 128> element_storage;
    s_semaphore semaphore;
    s_virtual_guard_block yield_guard;
    void (*full_callback)(void);
    long unused0[3];
    long thread_index;
    c_synchronized_int32 work_list_size;
    s_async_thread_internal_statistics statistics;
    c_interlocked_int32 work_delay;
};

struct s_async_globals
{
    s_static_array<long, k_maximum_async_category> category_to_thread_index;
    s_static_array<s_async_thread_context, k_max_async_thread_count> thread_contexts;
    long max_thread_count;
    c_synchronized_int32 total_tasks_added;
    c_async_profile_interface * registered_profiler;
};

/* ---------- prototypes */

extern void async_setup_initialize(void);
extern void async_setup_dispose(void);
extern void async_setup_set_thread_count(long thread_count);
extern void async_setup_set_categories_for_thread(long thread_index, long const * categories, long category_count);
extern void async_setup_synchronization_for_thread(long thread_index, s_semaphore semaphore, s_critical_section free_list_critical_section, s_critical_section work_list_critical_section, s_virtual_guard_block yield_guard);
extern void async_setup_set_free_list_blocked_callback_for_thread(long thread_index, void (*free_list_blocked_callback)(void));
extern void async_setup_set_profiler(c_async_profile_interface * profiler);
extern void async_setup_set_compare_interface_for_thread(long thread_index, struct s_async_task_compare_interface * compare_interface);
extern long async_setup_get_thread_count(void);
extern long async_setup_get_thread_index_for_category(long category);
extern s_async_thread_context * async_setup_get_context_for_thread(long thread_index);
extern s_async_thread_context * async_setup_get_context_for_category(long category);
extern long async_setup_get_total_tasks_added(void);
extern long async_setup_increment_total_tasks_added(void);
extern long async_setup_get_thread_work_delay(long thread_index);
extern c_async_profile_interface * async_setup_get_registered_profiler(void);
extern s_async_task_id async_add_task_to_work_list_ordered(s_async_thread_context * thread_context, t_thread_safe_list<s_async_task_element>::s_list_element * task_element);
extern long async_setup_get_encoding_bit_count_for_thread_indices(void);

/* ---------- globals */

/* ---------- public code */

#endif // __ASYNC_SETUP_H__

