#pragma once
#ifndef __MAIN_BLOCK_DETECTION_H__
#define __MAIN_BLOCK_DETECTION_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum e_block_detection_type
{
    _block_detection_type_0 = 0,
    _block_detection_type_1 = 1,
    k_block_detection_type_count = 2
};

/* ---------- definitions */

struct s_block_detection_type_data
{
    bool enabled;
    bool break_only_with_debugger;
    long threshold;
    unsigned long last_unblocked_time;
    long suspend_block_detection_stack;
    unsigned long suspend_start_time;
    long total_suspended_time;
    bool triggered;
};

struct s_block_detection_globals
{
    s_block_detection_globals(void);

    s_static_array<s_block_detection_type_data, k_block_detection_type_count> type_data;
    bool shutting_down;
    bool needs_wakeup;
};

class c_block_detection_globals_container
{
public:
    c_block_detection_globals_container(void);

    s_block_detection_globals m_globals;
};

class c_block_detection_globals_accessor
{
public:
    c_block_detection_globals_accessor(void);
    ~c_block_detection_globals_accessor(void);
    s_block_detection_globals const * operator->(void) const;
    s_block_detection_globals * operator->(void);
};

class c_block_detection_suspend_scope
{
public:
    c_block_detection_suspend_scope(e_block_detection_type type);
    ~c_block_detection_suspend_scope(void);

private:
    e_block_detection_type m_type;
};

/* ---------- prototypes */

extern void block_detection_suspend(e_block_detection_type type);
extern void block_detection_resume(e_block_detection_type type);

extern long block_detection_notify_unblocked(e_block_detection_type type);
extern void block_detection_configure(e_block_detection_type type, bool enabled, bool break_on_block, long threshold);

/* ---------- globals */

/* ---------- public code */

#endif // __MAIN_BLOCK_DETECTION_H__

