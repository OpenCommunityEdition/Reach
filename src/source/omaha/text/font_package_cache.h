#ifndef __FONT_PACKAGE_CACHE_H__
#define __FONT_PACKAGE_CACHE_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\cseries\cseries.h"
#include "omaha\main\console.h"
#include "omaha\text\font_cache.h"
#include "omaha\text\font_group.h"

/* ---------- constants */

enum e_font_package_status
{
    _font_package_unavailable = 0,
    _font_package_delayed_loading = 1,
    _font_package_loading = 2,
    _font_package_ready = 3,
};

enum
{
    k_package_cache_entries = 8,
    k_package_cache_status_line_count = 2,
    k_font_package_minimum_eviction_time = 2,
    k_font_package_busy_countdown_initial = 15,
    k_font_package_busy_countdown_active = 3,
    k_async_category_text = 3,
    k_async_priority_blocking_generic = 9,
    k_async_priority_important_non_blocking = 10,
};

/* ---------- definitions */

struct s_font_package_cache_entry
{
    long package_index;
    long package_allocation_time;
    long package_loaded_time;
    long package_last_used_time;
    s_async_task_id async_task;
    c_synchronized_int32 async_task_bytes_read;
    c_async_completion_flag async_task_complete;
    e_font_package_status status;
    unsigned char package[k_font_package_size];
};

struct s_font_package_cache
{
    c_synchronized_int32 initialized;
    long time;
    s_font_package_cache_entry entries[k_package_cache_entries];
    long load_count;
    c_status_line status_lines[k_package_cache_status_line_count];
    unsigned long busy_countdown;
};

/* ---------- prototypes */

inline void * offset_pointer(void * pointer, long offset)
{
    return static_cast<char *>(pointer) + offset;
}

extern void font_package_cache_new(void);
extern void font_package_cache_delete(void);
extern void font_package_cache_idle(void);
extern void font_package_cache_flush(void);
extern e_font_package_status font_package_get(
    long package_index,
    c_font_cache_flags flags,
    unsigned long requesting_key,
    s_font_package const ** out_package);
extern bool font_package_cache_busy(void);

/* ---------- globals */

/* ---------- public code */

#endif // __FONT_PACKAGE_CACHE_H__
