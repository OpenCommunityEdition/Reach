/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include "omaha\saved_games\content\content_task.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\async_spasm.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_content_task_async_priority = 0,
    k_content_task_async_category = 10,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_content_task::c_content_task(void) :
    m_private_data()
{
    if (m_private_data.alive())
    {
        m_private_data.destruct();
    }
    m_private_data.construct();
}

c_content_task::~c_content_task(void)
{
    if (m_private_data.alive())
    {
        m_private_data.destruct();
    }
}

void content_task_initialize(c_content_task * const task, e_content_task_type type)
{
    if (task->m_private_data.alive())
    {
        task->m_private_data.destruct();
    }
    task->m_private_data.construct();
    task->m_private_data.get()->m_type = type;
    task->m_private_data.get()->m_handle_type = s_content_task_private_data::_content_task_handle_none;
    content_task_per_use_initialize(task);
}

void content_task_per_use_initialize(c_content_task * const task)
{
    task->m_private_data.get()->m_async_handle.task_id = k_invalid_async_task_id;
    task->m_private_data.get()->m_overlapped_task = NULL;
    task->m_private_data.get()->m_submitted = false;
    task->m_private_data.get()->m_succeeded = false;
    task->m_private_data.get()->m_complete.set(0);
}

void content_task_pre_submit(c_content_task * const task, e_controller_index controller_index)
{
    task->m_private_data.get()->m_controller_index = controller_index;
}

void content_task_post_submit(c_content_task * const task, bool success)
{
    if (success)
    {
        task->m_private_data.get()->m_submitted = true;
    }
}

void content_task_set_complete(c_content_task * const task, bool succeeded)
{
    task->m_private_data.get()->m_succeeded = succeeded;
    task->m_private_data.get()->m_complete.set(1);
}

void content_task_set_overlapped_handle(c_content_task * const task, c_overlapped_task * const overlapped_task)
{
    task->m_private_data.get()->m_handle_type = s_content_task_private_data::_content_task_handle_overlapped;
    task->m_private_data.get()->m_overlapped_task = overlapped_task;
}

bool content_task_async_task_add(c_content_task * const task, e_async_completion (*work_callback)(void *))
{
    bool task_added = false;
    task->m_private_data.get()->m_async_handle.task_id = async_task_add(
        k_content_task_async_priority,
        &task,
        k_content_task_async_category,
        work_callback,
        &task->m_private_data.get()->m_async_handle.completion_flag);
    if (async_task_id_is_valid(task->m_private_data.get()->m_async_handle.task_id))
    {
        task_added = true;
        content_task_set_async_handle(task);
    }
    return task_added;
}

e_content_task_type content_task_get_type(c_content_task const * const task)
{
    return task->m_private_data.get_const()->m_type;
}

bool content_task_in_progress(c_content_task const * const task)
{
    return task->m_private_data.get_const()->m_submitted && !content_task_is_complete(task);
}

bool content_task_is_complete(c_content_task const * const task)
{
    return task->m_private_data.get_const()->m_complete.peek();
}

bool content_task_is_complete_and_succeeded(c_content_task const * const task)
{
    return content_task_is_complete(task) && task->m_private_data.get_const()->m_succeeded;
}

bool content_task_is_complete_and_failed(c_content_task const * const task)
{
    return content_task_is_complete(task) && !task->m_private_data.get_const()->m_succeeded;
}

void content_task_block_until_complete(c_content_task * const task)
{
    if (content_task_in_progress(task))
    {
        switch (task->m_private_data.get()->m_handle_type)
        {
        case s_content_task_private_data::_content_task_handle_overlapped:
            overlapped_task_block_until_finished(task->m_private_data.get()->m_overlapped_task);
            break;

        case s_content_task_private_data::_content_task_handle_async:
            async_yield_until_done_internal(&task->m_private_data.get()->m_async_handle.completion_flag, true, false);
            break;

        default:
            #pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
            #undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
            #define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content_task.cpp"
            halt_tag_debug_untracked_jul_11_2011(217, "unreachable");
            #pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
            break;
        }
    }
}

e_controller_index content_task_get_controller_index(c_content_task const * const task)
{
    return task->m_private_data.get_const()->m_controller_index;
}

void content_task_set_async_handle(c_content_task * const task)
{
    task->m_private_data.get()->m_handle_type = s_content_task_private_data::_content_task_handle_async;
}

/* ---------- private code */
