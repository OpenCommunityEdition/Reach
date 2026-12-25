#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\threads\\thread_manipulation_windows.cpp"

/* ---------- headers */

#include <xtl.h>
#include <pix.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "foundation\baselib\multithreading\threads\thread_manipulation_windows.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_thread_handle const k_thread_handle_invalid = { INVALID_HANDLE_VALUE };
s_thread_id const k_thread_id_invalid = { static_cast<unsigned long>(NONE) };

/* ---------- public code */

e_thread_priority thread_get_priority(s_thread_handle thread)
{
    void * handle = thread.handle;
    e_thread_priority thread_priority = _thread_priority_normal;
    assert_tag_debug_untracked_jul_11_2011(44, VALID_HANDLE(handle));
    long windows_priority = GetThreadPriority(handle);
    if (windows_priority == THREAD_PRIORITY_ERROR_RETURN)
    {
        static volatile long category_index = -1;
        s_event_properties event_info = { _event_error, 0, category_index };
        if (event_query(&event_info))
        {
            long event_id = event_process(&event_info, "threads: GetThreadPriority failed with error 0x%08X", GetLastError());
            if (event_info.category_index == -1)
            {
                event_store_category(event_id, &category_index);
            }
        }
    }
    else
    {
        switch (windows_priority)
        {
        case THREAD_PRIORITY_IDLE:
            thread_priority = _thread_priority_idle;
            break;
        case THREAD_PRIORITY_LOWEST:
            thread_priority = _thread_priority_lowest;
            break;
        case THREAD_PRIORITY_BELOW_NORMAL:
            thread_priority = _thread_priority_below_normal;
            break;
        case THREAD_PRIORITY_NORMAL:
            thread_priority = _thread_priority_normal;
            break;
        case THREAD_PRIORITY_ABOVE_NORMAL:
            thread_priority = _thread_priority_above_normal;
            break;
        case THREAD_PRIORITY_HIGHEST:
            thread_priority = _thread_priority_highest;
            break;
        case THREAD_PRIORITY_TIME_CRITICAL:
            thread_priority = _thread_priority_time_critical;
            break;
        default:
            if (windows_priority > THREAD_PRIORITY_NORMAL)
            {
                thread_priority = _thread_priority_above_normal;
            }
            else
            {
                thread_priority = _thread_priority_below_normal;
            }
            break;
        }
    }
    return thread_priority;
}

void thread_set_priority(s_thread_handle thread, e_thread_priority priority)
{
    void * handle = thread.handle;
    long windows_priority = THREAD_PRIORITY_NORMAL;
    assert_tag_debug_untracked_jul_11_2011(101, VALID_HANDLE(handle));
    switch (priority)
    {
    case _thread_priority_idle:
        windows_priority = THREAD_PRIORITY_IDLE;
        break;
    case _thread_priority_lowest:
        windows_priority = THREAD_PRIORITY_LOWEST;
        break;
    case _thread_priority_below_normal:
        windows_priority = THREAD_PRIORITY_BELOW_NORMAL;
        break;
    case _thread_priority_normal:
        windows_priority = THREAD_PRIORITY_NORMAL;
        break;
    case _thread_priority_above_normal:
        windows_priority = THREAD_PRIORITY_ABOVE_NORMAL;
        break;
    case _thread_priority_highest:
        windows_priority = THREAD_PRIORITY_HIGHEST;
        break;
    case _thread_priority_time_critical:
        windows_priority = THREAD_PRIORITY_TIME_CRITICAL;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(127, "unreachable");
        break;
    }
    if (SetThreadPriority(handle, windows_priority))
    {
    }
    else
    {
        static volatile long category_index = -1;
        s_event_properties event_info = { _event_error, 0, category_index };
        if (event_query(&event_info))
        {
            long event_id = event_process(&event_info, "threads: SetThreadPriority failed with error 0x%08X", GetLastError());
            if (event_info.category_index == -1)
            {
                event_store_category(event_id, &category_index);
            }
        }
    }
}

bool thread_handle_valid(s_thread_handle thread)
{
    return VALID_HANDLE(thread.handle);
}

s_thread_handle thread_get_current_handle(void)
{
    s_thread_handle handle = { GetCurrentThread() };
    assert_tag_debug_untracked_jul_11_2011(153, thread_handle_valid(handle));
    return handle;
}

bool thread_id_valid(s_thread_id thread)
{
    return thread.id != 0 && thread.id != NONE;
}

s_thread_id thread_get_current_id(void)
{
    s_thread_id thread = { GetCurrentThreadId() };
    assert_tag_debug_untracked_jul_11_2011(170, thread_id_valid(thread));
    return thread;
}

s_thread_handle thread_create(
    thread_function_t thread_function,
    void * parameter,
    e_thread_creation_state creation_state,
    e_thread_creation_inheritance creation_inheritance,
    unsigned int stack_size,
    s_thread_id * out_thread_id)
{
    void * handle = INVALID_HANDLE_VALUE;
    unsigned long thread_id = static_cast<unsigned long>(NONE);
    LPSECURITY_ATTRIBUTES attributes = NULL;
    assert_tag_debug_untracked_jul_11_2011(188, thread_function);
    assert_tag_debug_untracked_jul_11_2011(189, VALID_INDEX(creation_state, k_thread_creation_state_count));
    s_thread_handle thread_handle = { NULL };
    handle = CreateThread(
        attributes,
        stack_size,
        thread_function,
        parameter,
        creation_state == _thread_creation_state_suspended ? CREATE_SUSPENDED : 0,
        &thread_id);
    if (VALID_HANDLE(handle))
    {
        thread_handle.handle = handle;
    }
    else
    {
        static volatile long category_index = -1;
        s_event_properties event_info = { _event_error, 0, category_index };
        if (event_query(&event_info))
        {
            long event_id = event_process(&event_info, "threads: CreateThread failed with error 0x%08X", GetLastError());
            if (event_info.category_index == -1)
            {
                event_store_category(event_id, &category_index);
            }
        }
    }
    if (out_thread_id)
    {
        out_thread_id->id = thread_id;
    }
    return thread_handle;
}

void thread_resume(s_thread_handle thread)
{
    void * handle = thread.handle;
    assert_tag_debug_untracked_jul_11_2011(227, VALID_HANDLE(handle));
    unsigned long suspend_count = ResumeThread(handle);
    if (suspend_count > 0)
    {
    }
    else if (suspend_count == 0)
    {
    }
    else
    {
        static volatile long category_index = -1;
        s_event_properties event_info = { _event_error, 0, category_index };
        if (event_query(&event_info))
        {
            long event_id = event_process(&event_info, "threads: ResumeThread failed(%d) with error 0x%08X", suspend_count, GetLastError());
            if (event_info.category_index == -1)
            {
                event_store_category(event_id, &category_index);
            }
        }
    }
}

void thread_destroy(s_thread_handle thread)
{
    void * handle = thread.handle;
    assert_tag_debug_untracked_jul_11_2011(248, VALID_HANDLE(handle));
    if (CloseHandle(handle))
    {
    }
    else
    {
        static volatile long category_index = -1;
        s_event_properties event_info = { _event_error, 0, category_index };
        if (event_query(&event_info))
        {
            long event_id = event_process(&event_info, "threads: thread_destroy failed in CloseHandle with error 0x%08X", GetLastError());
            if (event_info.category_index == -1)
            {
                event_store_category(event_id, &category_index);
            }
        }
    }
}

void thread_wait(s_thread_handle thread)
{
    bool success = wait_for_single_object_internal(thread.handle, NONE);
    vassert_tag_debug_untracked_jul_11_2011(265, success, "thread_wait: wait_for_single_object_internal failed");
}

bool thread_wait_timeout(s_thread_handle thread, long timeout_milliseconds)
{
    return wait_for_single_object_internal(thread.handle, timeout_milliseconds);
}

void thread_set_current_thread_name_for_platform(char const * name)
{
    s_thread_name_information information;
    assert_tag_debug_untracked_jul_11_2011(282, name);
    csmemset(&information, 0, sizeof(information));
    information.type = k_thread_name_information_type;
    information.name = name;
    information.thread_id = static_cast<unsigned long>(NONE);
    __try
    {
        RaiseException(k_thread_name_exception_code, 0, sizeof(information) / sizeof(unsigned long), reinterpret_cast<unsigned long *>(&information));
    }
    __except (EXCEPTION_CONTINUE_EXECUTION)
    {
    }
    PIXNameThread(name);
}

/* ---------- private code */
