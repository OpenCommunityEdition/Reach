#pragma once
#ifndef __ASYNC_XOVERLAPPED_INTERNAL_H__
#define __ASYNC_XOVERLAPPED_INTERNAL_H__

/* ---------- headers */

#include <xtl.h>
#include "omaha\cseries\async_xoverlapped.h"

/* ---------- constants */

/* ---------- definitions */

struct s_task_slot
{
    XOVERLAPPED overlapped;
    c_overlapped_task * task;
    unsigned long calling_result;
    bool cancelled;
    unsigned long start_time;
};

struct s_overlapped_globals
{
    s_task_slot overlapped[k_maximum_task_slots];
    unsigned long last_task_launching_time;
    unsigned long last_task_polling_time;
    bool launched_task_this_frame;
    bool polled_tasks_this_frame;
    bool debug_render;
    bool error_injection_enabled;
    c_static_string<64> error_injection_task_description;
    bool pause_enabled;
    c_static_string<64> pause_task_description;
    long task_description_count;
    s_static_array<c_static_string<64>, 64> task_descriptions;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ASYNC_XOVERLAPPED_INTERNAL_H__
