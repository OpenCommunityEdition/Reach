#pragma once
#ifndef __THREADS_H__
#define __THREADS_H__

/* ---------- headers */

/* ---------- constants */

enum e_registered_threads
{
    k_registered_thread_none = -1,
    _thread_main = 1,
    _registered_thread_main = 1,
    _thread_render = 2,
    _registered_thread_render = 2,
    _registered_thread_async_io = 3,
    _registered_thread_async_first = 4,
    _registered_thread_async_last = 6,
    _thread_job_manager_first = 12,
    _thread_job_manager_last = 15,
    k_registered_thread_count = 17,
};

#define update_stack_high_water_mark() current_thread_update_stack_high_water_mark_internal(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, __LINE__)

/* ---------- definitions */

/* ---------- prototypes */

extern bool current_thread_update_stack_high_water_mark_internal(char const * file, long line);
extern long get_current_thread_index(void);
extern bool is_render_thread(void);
extern char const * get_registered_thread_name(long thread_index);
extern bool is_main_thread(void);
extern bool is_any_async_thread(void);
extern void start_thread(e_registered_threads thread);
extern void stop_thread(e_registered_threads thread);
extern bool current_thread_should_exit(void);
extern void current_thread_update_test_functions(void);
extern bool thread_is_being_traced(e_registered_threads thread_index);
extern bool thread_has_crashed(e_registered_threads thread);
extern bool switch_to_thread(void);

/* ---------- globals */

/* ---------- public code */

#endif // __THREADS_H__
