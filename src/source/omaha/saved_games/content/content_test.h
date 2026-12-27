#pragma once
#ifndef __CONTENT_TEST_H__
#define __CONTENT_TEST_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_extensions.h"

/* ---------- constants */

enum e_test_state
{
    _inactive = 0,
    _enumerating = 1,
    _opening = 2,
    _closing = 3,
    _creating = 4,
    _deleting = 5,
    _renaming = 6,
    _deactivating = 7,
    k_test_state_count = 8,
};

enum
{
    k_content_test_max_items = 10,
    k_content_test_enumerate_buffer_size = 3612,
    k_content_test_open_buffer_size = 10052,
    k_content_test_max_states_per_pass = 10,
    k_content_test_max_passes_per_series = 10,
};

/* ---------- definitions */

struct s_test_pass
{
    e_test_state test_states[k_content_test_max_states_per_pass];
};

struct s_test_pass_series
{
    char const * name;
    long test_pass_count;
    s_test_pass test_passes[k_content_test_max_passes_per_series];
};

class c_test_enumerate_items_task :
    public c_content_enumerate_items_task
{
public:
    c_test_enumerate_items_task(void) :
        c_content_enumerate_items_task()
    {
    }

    unsigned char buffer[k_content_test_enumerate_buffer_size];
};

class c_test_open_items_task :
    public c_content_open_items_task
{
public:
    c_test_open_items_task(void) :
        c_content_open_items_task()
    {
    }

    s_static_array<c_content_open_items_task::s_input, k_content_test_max_items> inputs;
    unsigned char buffer[k_content_test_open_buffer_size];
};

class c_test_close_items_task :
    public c_content_close_items_task
{
public:
    c_test_close_items_task(void) :
        c_content_close_items_task()
    {
    }

    s_static_array<s_content_item_platform_handle, k_content_test_max_items> platform_handles;
};

struct s_content_test_globals
{
    long requested_test_pass_count;
    long current_test_pass_series;
    long current_test_pass;
    long current_test_pass_stage;
    e_test_state state;
    long substate;
    e_test_state deactivating_state;
    long deactivating_substate;
    c_test_enumerate_items_task enumerate_items_task;
    c_test_open_items_task open_items_task;
    c_test_close_items_task close_items_task;
    c_content_create_item_task create_item_task;
    c_content_delete_item_task delete_item_task;
    c_content_rename_item_task rename_item_task;
    bool first_enumeration;
    long total_enumerated_items;
    c_stop_watch stop_watch;
};

/* ---------- prototypes */

extern void content_test_initialize(void);
extern void content_test_dispose(void);
extern void content_test_update(void);
extern void content_test_set_active(long test_pass_count);
extern void content_test_set_active_test_pass(char const * series_name, long test_pass_count);
extern bool content_test_get_active(void);
extern s_content_test_globals * content_test_globals_get(void);
extern void content_test_reset(void);
extern void content_test_try_to_deactivate(void);

/* ---------- globals */

extern char const * test_state_names[k_test_state_count];

/* ---------- public code */

#endif // __CONTENT_TEST_H__

