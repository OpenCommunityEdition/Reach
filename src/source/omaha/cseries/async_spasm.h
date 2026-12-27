#pragma once
#ifndef __ASYNC_SPASM_H__
#define __ASYNC_SPASM_H__

/* ---------- headers */

#include "foundation\threadlib\async\async.h"
#include "foundation\threadlib\async\async_profile.h"
#include "omaha\multithreading\threads.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "threadlib\async_compare_private.h"

class c_async_completion_flag;
struct c_status_line;

/* ---------- constants */

/* ---------- definitions */

struct s_async_thread_setup_definition
{
    long const * categories;
    long category_count;
    long semaphore_index;
    long free_list_critical_section_index;
    long work_list_critical_section_index;
    long virtual_guard_block_index;
    void (*free_list_blocked_callback)(void);
    s_async_task_compare_interface compare_interface;
};

struct s_async_test_hang_data
{
    s_async_test_hang_data(float duration_seconds);
    ~s_async_test_hang_data(void);

    c_stop_watch stop_watch;
    float duration_seconds;
};

struct s_async_compare_context
{
    unsigned long previous_handle;
    unsigned long previous_offset;
    bool previous_valid;
};

struct s_async_profile_block_entry
{
    char const * name;
    long definition_index;
};

class c_async_omaha_profiler : public c_async_profile_interface
{
public:
    c_async_omaha_profiler(void);
    virtual void register_profile_blocks(char const ** block_names, long block_count);
    virtual void start_profile_block(char const * block_name, unsigned char * const block_data);
    virtual void end_profile_block(unsigned char * const block_data);

private:
    static long const k_maximum_profile_blocks_allowed = 4;
    s_async_profile_block_entry m_blocks[k_maximum_profile_blocks_allowed];
};

/* ---------- prototypes */

extern void async_omaha_initialize(void);
extern void async_omaha_dispose(void);
extern bool async_usable(void);
extern void async_yield_until_done_internal(c_async_completion_flag * completion_flag, bool a2, bool a3);
extern void async_test_hang(float duration_seconds, long category, long priority);
extern e_async_completion async_test_hang_callback(void * context);
extern void async_statistics_display(void);
extern void async_yield_until_done_function(c_async_completion_flag * completion_flag, bool pump_sound, bool enable_spinner);
extern void async_compare_tasks_begin(unsigned char * const context);
extern bool async_compare_tasks_compare_function(unsigned char * const context, s_async_task_compare_data const * a, s_async_task_compare_data const * b);
extern void async_compare_tasks_end(unsigned char * const context);
extern bool async_has_any_async_thread_crashed(void);
extern void async_omaha_profile_display_initialize(void);
extern void async_omaha_profile_display_dispose(void);
extern e_registered_threads & operator++(e_registered_threads & thread);

/* ---------- globals */

extern s_async_thread_setup_definition g_async_thread_definitions[];
extern bool g_async_display_statistics;
extern c_status_line g_async_status_lines[];
extern c_async_omaha_profiler g_async_profiler;

/* ---------- public code */

#endif // __ASYNC_SPASM_H__
