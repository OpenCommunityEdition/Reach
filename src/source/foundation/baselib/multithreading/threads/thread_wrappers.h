#pragma once
#ifndef __THREAD_WRAPPERS_H__
#define __THREAD_WRAPPERS_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\datatypes\flags.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\threads\thread_manipulation_windows.h"
#include "foundation\baselib\multithreading\threads\thread_manipulation_xenon.h"

/* ---------- constants */

/* ---------- definitions */

enum e_thread_platform_flags
{
    _thread_platform_start_suspended_bit = 0,
    k_thread_platform_flags_count,
};

typedef c_flags_zero_init<e_thread_platform_flags, unsigned long, k_thread_platform_flags_count> c_thread_platform_flags;
typedef unsigned long (* const thread_function_t)(void *);

struct s_thread_platform_parameters
{
    s_thread_platform_parameters(void)
    {
        stack_size = 0;
        priority = _thread_priority_normal;
    }

    s_thread_platform_parameters(long stack_size, e_thread_priority priority, e_thread_xenon_processor xenon_processor, c_thread_platform_flags flags) :
        stack_size(stack_size),
        priority(priority),
        xenon_processor(xenon_processor),
        flags(flags)
    {
    }

    long stack_size;
    e_thread_priority priority;
    e_thread_xenon_processor xenon_processor;
    c_thread_platform_flags flags;
};

class c_thread_base
{
public:
    c_thread_base(void);
    virtual ~c_thread_base(void);

    void start_with_parameters(s_thread_platform_parameters const * platform_parameters);
    void start(void);
    void resume(void);
    void wait(void);
    bool wait_timeout(long timeout_milliseconds);
    void stop(void);
    char const * get_name(void) const;
    void set_name(char const * name);
    void set_name_by_group(char const * group_name, long index, long count);
    long get_thread_index(void) const;
    void set_thread_index(long thread_index);
    static void allocate_thread_indices(long count, long * thread_indices);
    s_thread_id get_thread_id(void) const;
    unsigned long do_work_wrapper(void);
    unsigned long get_exit_code(void) const;
    bool has_been_started(void) const;
    bool has_crashed(void) const;
    void on_crash(void);
    static unsigned long entry_point(void * parameter);

protected:
    virtual unsigned long do_work(void) = 0;
    void validate_graceful_exit(void) const;

private:
    s_thread_handle m_thread_handle;
    s_thread_id m_thread_id;
    long m_thread_index;
    c_synchronized_int32 m_exit_code;
    c_synchronized_int32 m_has_crashed;
    char m_name[32];
    unsigned char m_exception_information_storage[2672];
};

class c_thread_wrapper : public c_thread_base
{
public:
    c_thread_wrapper(void);
    c_thread_wrapper(thread_function_t function, void * parameter);

    void setup(thread_function_t function, void * parameter);
    void setup_with_thread_index(thread_function_t function, void * parameter, long thread_index);

protected:
    virtual unsigned long do_work(void);

private:
    unsigned long (* m_function)(void *);
    void * m_parameter;
};

class c_thread_crew
{
public:
    c_thread_crew(void);

    void setup(char const * name, long count, thread_function_t function, void ** parameters);
    void setup_array(char const * name, long count, thread_function_t function, void * parameters, unsigned int parameter_size);
    void start(void);
    void start_with_parameters(s_thread_platform_parameters const * platform_parameters, long count);
    void resume(void);
    void wait(void);
    c_thread_wrapper * get_thread(long thread_index);

private:
    long m_count;
    s_static_array<c_thread_wrapper, 16> m_threads;
};

/* ---------- prototypes */

extern bool thread_switch(void);

/* ---------- globals */

/* ---------- public code */

#endif // __THREAD_WRAPPERS_H__

