#pragma once
#ifndef __CONTENT_EXTENSIONS_H__
#define __CONTENT_EXTENSIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_task.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_content_rename_item_maximum_filename_count = 10,
    k_content_rename_item_open_buffer_size = 1016,
    k_content_rename_item_maximum_size = 12 * 1024 * 1024,
};

/* ---------- definitions */

struct s_content_rename_item_private_data
{
    enum e_state
    {
        _open_old = 0,
        _wait_for_open_old,
        _create_new,
        _wait_for_create_new,
        _copy_old_to_new,
        _patch_new_metadata,
        _close_new,
        _wait_for_close_new,
        _close_old,
        _wait_for_close_old,
        _delete_old,
        _wait_for_delete_old,
        k_state_count,
    };

    s_content_rename_item_private_data(void);

    long m_timeout_milliseconds;                                                            // +0x0000
    s_content_item_platform_handle m_old_platform_handle;                                   // +0x0004
    c_static_wchar_string<128> m_new_name;                                                  // +0x0138
    s_content_item_platform_handle m_unknown_platform_handle;                               // +0x0238
    s_static_string<256> m_filename_strings[k_content_rename_item_maximum_filename_count];  // +0x036C
    long m_filename_strings_count;                                                          // +0x0D6C
    long m_metadata_filename_index;                                                         // +0x0D70
    c_content_open_items_task m_open_items_task;                                            // +0x0D74
    c_content_open_items_task::s_input m_open_items_input;                                  // +0x1040
    unsigned char m_open_items_buffer[k_content_rename_item_open_buffer_size];              // +0x1274
    c_content_create_item_task m_create_item_task;                                          // +0x1670
    c_content_close_items_task m_close_items_task;                                          // +0x2608
    c_content_delete_item_task m_delete_item_task;                                          // +0x28C0
    s_content_item_platform_handle m_close_platform_handle;                                 // +0x2C94
    c_stop_watch m_stop_watch;                                                              // +0x2DC8
    e_state m_state;                                                                        // +0x2DE0
};

class c_content_rename_item_task :
    public c_content_task
{
public:
    void initialize(
        long timeout_milliseconds,
        s_content_item_platform_handle const * old_platform_handle,
        c_static_wchar_string<128> const * new_name,
        s_static_string<256> const * filename_strings,
        long filename_strings_count,
        long metadata_filename_index);
    bool submit(e_controller_index controller_index);

    __declspec(align(8)) c_opaque_data<s_content_rename_item_private_data, 11752, 8> m_rename_item_data;
};

/* ---------- prototypes */

extern e_async_completion content_rename_item_task_async_work_callback(void * context);
extern void handle_early_termination(c_content_rename_item_task * const rename_task);
extern bool check_for_timeout(c_content_rename_item_task * const rename_task);
extern void handle_timeout(c_content_rename_item_task * const rename_task);
extern bool timeout_has_elapsed(c_content_rename_item_task const * const rename_task);
extern bool submit_child_task(c_content_rename_item_task * const rename_task, c_content_task * const child_task);
extern bool poll_child_task(c_content_rename_item_task * const rename_task, c_content_task * const child_task, bool * out_succeeded);
extern void increment_task_state(c_content_rename_item_task * const rename_task);
extern void decrement_task_state(c_content_rename_item_task * const rename_task);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_EXTENSIONS_H__
