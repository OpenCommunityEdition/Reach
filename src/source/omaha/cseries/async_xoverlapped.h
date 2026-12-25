#ifndef __ASYNC_XOVERLAPPED_H__
#define __ASYNC_XOVERLAPPED_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_overlapped_task_state
{
    _overlapped_task_state_none = 0,
    _overlapped_task_state_completing = 3,
    k_overlapped_task_state_count = 6
};

/* ---------- definitions */

class c_overlapped_task
{
public:
    enum e_overlapped_task_flags
    {
        _overlapped_task_recycled_during_completion_bit = 1,
        k_overlapped_task_flags_count = 2
    };

    c_overlapped_task(char const * file, long line);
    virtual ~c_overlapped_task(void);
    virtual char const * get_context_string(void) const = 0;
    virtual unsigned long start(void * platform_handle) = 0;
    virtual void update(unsigned long return_result);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete(void);
    virtual void reset(void);
    virtual void post_complete(e_overlapped_task_state task_state);
    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);

    void set_task_state_internal(e_overlapped_task_state task_state);
    e_overlapped_task_state get_task_state(void) const;
    bool busy(void) const;
    char const * get_file(void) const;
    long get_line(void) const;
    void set_file(char const * file);
    void set_line(long line);
    unsigned long get_minimum_duration_milliseconds(void);
    void set_minimum_duration_milliseconds(unsigned long minimum_duration_milliseconds);
    void task_recycled_during_completion(bool recycled);
    bool task_was_recycled_during_completion(void) const;

private:
    c_flags_no_init<e_overlapped_task_flags, unsigned short, k_overlapped_task_flags_count> m_flags; // 0x4
    c_enum_no_init<e_overlapped_task_state, unsigned short, 0, k_overlapped_task_state_count> m_task_state; // 0x6
    char const * m_file; // 0x8
    long m_line; // 0xC
    unsigned long m_minimum_duration_milliseconds; // 0x10
    unsigned long m_start_time; // 0x14
};

/* ---------- prototypes */

extern bool overlapped_task_start_internal(c_overlapped_task * task, char const * file, long line);

/* ---------- globals */

/* ---------- public code */

#endif // __ASYNC_XOVERLAPPED_H__

