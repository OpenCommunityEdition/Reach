#pragma once
#ifndef __EVENT_LOG_INTERFACE_H__
#define __EVENT_LOG_INTERFACE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\flags.h"

/* ---------- constants */

enum e_event_log_index
{
    k_event_log_invalid = -1,
    _event_log_index_invalid = -1,
    _event_log_index_first = 0,
    k_maximum_event_logs = 32,
};

enum e_event_log_flags
{
    _event_log_append_bit = 0,
    _event_log_use_root_directory_bit = 1,
    _event_log_requires_subfolder_bit = 2,
    _event_log_requires_no_subfolder_bit = 3,
    _event_log_trim_bit = 4,
    k_event_log_flags_count = 5,
};

enum e_report_file_location;

/* ---------- definitions */

class c_file_path;
struct s_critical_section;

class c_event_log_thread_interface
{
public:
    virtual void start_thread(unsigned long (* const thread_function)(void *)) = 0;
    virtual void stop_thread(void) = 0;
    virtual bool is_crashed(void) = 0;
    virtual void thread_idle(void) = 0;
    virtual bool thread_should_exit(void) = 0;
};

class c_event_logs_critical_section
{
public:
    c_event_logs_critical_section(void);
    ~c_event_logs_critical_section(void);

private:
    bool m_entered;
};

/* ---------- prototypes */

inline e_event_log_index & operator++(e_event_log_index & value)
{
    value = static_cast<e_event_log_index>(value + 1);
    return value;
}

extern void event_logs_initialize(void);
extern void event_logs_dispose(void);
extern void event_logs_set_thread_interface(c_event_log_thread_interface * thread_interface);
extern void event_logs_set_subfolder(char const * subfolder);
extern bool event_logs_get_subfolder(long maximum_length, char * out_subfolder);
extern e_event_log_index event_logs_create_log(char const * filename, s_flags<e_event_log_flags, unsigned long, k_event_log_flags_count> flags);
extern void event_logs_write(long event_log_count, e_event_log_index const * event_log_indices, char const * string);
extern void event_logs_flush(void);
extern long event_logs_build_snapshot_files(long maximum_file_count, c_file_path * out_file_paths);
extern bool event_logs_build_report_file_path(char const * filename, e_report_file_location location, c_file_path * out_path);
extern void event_logs_get_synchronization_objects(s_critical_section * out_critical_section);
extern bool event_logs_usable(void);
extern void event_logs_flush_cache(void);
extern void event_logs_dispose_atexit(void);
extern unsigned long event_logs_worker_thread_function(void * thread_parameter);
extern bool events_should_force_flush(unsigned long last_flush_time);

/* ---------- globals */

/* ---------- public code */

#endif // __EVENT_LOG_INTERFACE_H__

