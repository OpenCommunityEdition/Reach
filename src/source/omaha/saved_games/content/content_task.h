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
    _content_task_rename = 8,
};

/* ---------- definitions */

struct s_content_task_private_data;

class c_content_task
{
public:
    c_content_task(void);
    virtual ~c_content_task(void);
    bool is_complete(void) const;
    bool is_complete_and_succeeded(void) const;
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

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_TASK_H__

