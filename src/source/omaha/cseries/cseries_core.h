#pragma once
#ifndef __CSERIES_CORE_H__
#define __CSERIES_CORE_H__

/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\memory\allocation_interface.h"

/* ---------- constants */

enum e_crash_type
{
    _crash_type_unhandled_exception = 0,
    _crash_type_assertion = 1,
};

enum
{
    k_assert_stack_walk_exception_code = 'stk',
};

/* ---------- definitions */

struct s_thread_assert_arguments
{
    char const * information;
    char const * file;
    long line;
    long fatal;
};

class c_engine_assert_interface
{
public:
    virtual bool thread_manager_handle_assertion_via_exception(void) = 0;
    virtual void thread_manager_post_assertion(char const * information, char const * file, long line) = 0;
    virtual void call_fatal_error_callbacks(void) = 0;
    virtual void generate_stack_walk(char const * information) = 0;
    virtual void raise_exception_unhandled(char const * information, char const * file, long line) = 0;
    virtual void raise_exception_handled(char const * information, char const * file, long line) = 0;
};

class c_cseries_engine_assert_interface : public c_engine_assert_interface
{
public:
    c_cseries_engine_assert_interface(void)
    {
    }

private:
    virtual bool thread_manager_handle_assertion_via_exception(void);
    virtual void thread_manager_post_assertion(char const * information, char const * file, long line);
    virtual void call_fatal_error_callbacks(void);
    virtual void generate_stack_walk(char const * information);
    virtual void raise_exception_unhandled(char const * information, char const * file, long line);
    virtual void raise_exception_handled(char const * information, char const * file, long line);
};

class c_cseries_base_allocation : public c_allocation_interface
{
public:
    c_cseries_base_allocation(void)
    {
    }

    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name);
    virtual void deallocate(void * ptr, char const * file, long line);
};

/* ---------- prototypes */

extern void cseries_core_initialize(void);
extern void cseries_foundation_initialize(void);
extern void cseries_foundation_dispose(void);
extern void cseries_core_dispose(void);
extern void halt_function_initialize(void);
extern void halt_function_dispose(void);
extern long assert_stack_walk_exception_filter(unsigned long exception_code, _EXCEPTION_POINTERS * exception_information);
extern void raise_managed_dll_exception_immediate(char const * information, char const * file, long line, e_crash_type crash_type);
extern void raise_unmanaged_exception_immediate(char const * information, char const * file, long line);
extern unsigned long debug_memory_checksum_buffer(void const * buffer, unsigned int size);
extern unsigned short debug_memory_local_random(void);

extern void assert_handler_initialize(c_engine_assert_interface * assert_interface);
extern void assert_handler_dispose(void);
extern void initialization_lock_startup_begin(void);
extern void initialization_lock_thread_begin(void);
extern void initialize_performance_counters(void);
extern void synchronization_manager_initialize(c_allocation_interface * allocator);
extern void initialize_thread_management(void);
extern void initialize_synchronization_objects(void);
extern void debug_memory_manager_initialize(
    unsigned long (* const checksum_buffer)(void const *, unsigned int),
    unsigned short (* const local_random)(void));
extern void profiler_initialize_system(void);
extern void debug_memory_begin_exit(void);
extern void events_dispose(void);
extern void destroy_thread_management(void);
extern void destroy_synchronization_objects(void);
extern void system_register_halt_function(void (* const halt_function)(void));
extern void main_halt_and_catch_fire(void);
extern long generic_exception_filter(unsigned long exception_code, _EXCEPTION_POINTERS * exception_information);
extern void post_thread_assert_arguments(s_thread_assert_arguments const * arguments);
extern void call_fatal_error_callbacks(void);
extern void main_write_stack_to_crash_info_status_file(char const * information, void * context);

/* ---------- globals */

extern bool const g_managed_dll;

#endif // __CSERIES_CORE_H__
