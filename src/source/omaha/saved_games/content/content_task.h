#pragma once
#ifndef __CONTENT_TASK_H__
#define __CONTENT_TASK_H__

/* ---------- headers */

#include "foundation\threadlib\async\async.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

enum e_content_task_type
{
    _content_task_enumerate = 0,
    _content_task_enumerate_cross_title = 1,
    _content_task_open = 2,
    _content_task_open_cross_title = 3,
    _content_task_flush = 4,
    _content_task_close = 5,
    _content_task_create = 6,
    _content_task_delete = 7,
    _content_task_rename = 8,
};

enum e_content_open_close_async_configuration_flag
{
    _content_open_close_async_configuration_flag_dlc = 0,
    k_content_open_close_async_configuration_flag_count = 1,
};

/* ---------- definitions */

struct s_content_task_private_data;
struct s_content_item_platform_handle;
class c_synchronized_int32;

class c_overlapped_task;

struct s_content_task_private_data
{
    enum e_handle_type
    {
        _content_task_handle_none = 0,
        _content_task_handle_overlapped = 1,
        _content_task_handle_async = 2,
        k_content_task_handle_type_count = 3
    };

    e_controller_index m_controller_index;
    e_content_task_type m_type;
    e_handle_type m_handle_type;
    struct
    {
        s_async_task_id task_id;
        c_async_completion_flag completion_flag;
    } m_async_handle;
    c_overlapped_task * m_overlapped_task;
    bool m_submitted;
    bool m_succeeded;
    c_synchronized_int32 m_complete;
};

class c_content_task
{
public:
    c_content_task(void);
    virtual ~c_content_task(void);
    bool in_progress(void) const;
    bool is_complete(void) const;
    bool is_complete_and_succeeded(void) const;
    bool is_complete_and_failed(void) const;
    void block_until_complete(void);
    e_controller_index get_controller_index(void) const;

    c_typed_opaque_data<s_content_task_private_data, 36, 4> m_private_data;
};

/* ---------- prototypes */

extern void content_task_initialize(c_content_task * const task, e_content_task_type type);
extern void content_task_pre_submit(c_content_task * const task, e_controller_index controller_index);
extern void content_task_post_submit(c_content_task * const task, bool success);
extern void content_task_set_complete(c_content_task * const task, bool succeeded);
extern bool content_task_async_task_add(c_content_task * const task, e_async_completion (*work_callback)(void *));
extern e_content_task_type content_task_get_type(c_content_task const * const task);
extern void content_task_per_use_initialize(c_content_task * const task);
extern void content_task_set_overlapped_handle(c_content_task * const task, c_overlapped_task * const overlapped_task);
extern bool content_task_in_progress(c_content_task const * const task);
extern bool content_task_is_complete(c_content_task const * const task);
extern bool content_task_is_complete_and_succeeded(c_content_task const * const task);
extern bool content_task_is_complete_and_failed(c_content_task const * const task);
extern void content_task_block_until_complete(c_content_task * const task);
extern e_controller_index content_task_get_controller_index(c_content_task const * const task);
extern void content_task_set_async_handle(c_content_task * const task);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_TASK_H__

