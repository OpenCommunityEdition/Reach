#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\synchronization_event_windows.cpp"
/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\multithreading\synchronization\synchronization_event_windows.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_synchronization_event synchronization_event_declare(long group_index, s_synchronization_event_definition const * definition)
{
    assert_tag_debug_untracked_jul_11_2011(24, definition);
    assert_tag_debug_untracked_jul_11_2011(25, definition->name);
    s_synchronization_event event;
    event.handle.object_id = synchronization_declare_synchronization_event(group_index, definition);
    vassert_tag_debug_untracked_jul_11_2011(28, event.handle.object_id != NONE, "too many events, increase k_maximum_events");
    return event;
}

void synchronization_event_create(c_synchronization_handle * event, unsigned long object_id, s_synchronization_event_definition const * definition)
{
    assert_tag_debug_untracked_jul_11_2011(40, definition);
    assert_tag_debug_untracked_jul_11_2011(41, definition->name);
    assert_tag_debug_untracked_jul_11_2011(42, event);
    HANDLE handle = CreateEventA(NULL, definition->manual_reset, definition->initially_signaled, NULL);
    vassert_tag_debug_untracked_jul_11_2011(45, VALID_HANDLE(handle), "failed to create event");
    event->initialize(object_id);
    event->set_handle(handle);
}

void synchronization_event_destroy(c_synchronization_handle * event)
{
    assert_tag_debug_untracked_jul_11_2011(57, event);
    HANDLE handle = event->get_handle();
    assert_tag_debug_untracked_jul_11_2011(60, VALID_HANDLE(handle));
    event->set_handle(INVALID_HANDLE_VALUE);
    BOOL success = CloseHandle(handle);
    vassert_tag_debug_untracked_jul_11_2011(64, success, "failed to close event handle");
}

void synchronization_event_wait_internal(s_synchronization_event event_handle)
{
    c_synchronization_handle * event_object = synchronization_get_synchronization_event(event_handle.handle.object_id);
    s_synchronization_event_definition const * definition = synchronization_get_synchronization_event_definition(event_handle.handle.object_id);
    if (definition->allow_wait_while_holding_locks)
    {
        // this event is explicitly allowed to be waited on while holding locks
    }
    else
    {
        g_synchronization_lock_tracker->check_empty();
    }
    c_synchronization_block_timer blocking_timer(event_handle.handle.object_id, NONE);
    bool wait_succeeded = wait_for_single_object_internal(event_object->get_handle(), INFINITE);
    vassert_tag_debug_untracked_jul_11_2011(89, wait_succeeded, "failed to wait on event");
}

bool synchronization_event_wait_timeout_internal(s_synchronization_event event_handle, long timeout_milliseconds)
{
    c_synchronization_handle * event_object = synchronization_get_synchronization_event(event_handle.handle.object_id);
    s_synchronization_event_definition const * definition = synchronization_get_synchronization_event_definition(event_handle.handle.object_id);
    bool success = false;
    if (timeout_milliseconds == 0)
    {
        // polling never blocks, so holding locks is fine
    }
    else if (definition->allow_wait_while_holding_locks)
    {
        // this event is explicitly allowed to be waited on while holding locks
    }
    else
    {
        g_synchronization_lock_tracker->check_empty();
    }
    {
        c_synchronization_block_timer blocking_timer(event_handle.handle.object_id, NONE);
        success = wait_for_single_object_internal(event_object->get_handle(), timeout_milliseconds);
    }
    return success;
}

void synchronization_event_set_internal(s_synchronization_event event_handle)
{
    c_synchronization_handle * event_object = synchronization_get_synchronization_event(event_handle.handle.object_id);
    BOOL success = SetEvent(event_object->get_handle());
    assert_tag_debug_untracked_jul_11_2011(132, success!=0);
}

void synchronization_event_reset_internal(s_synchronization_event event_handle)
{
    c_synchronization_handle * event_object = synchronization_get_synchronization_event(event_handle.handle.object_id);
    BOOL success = ResetEvent(event_object->get_handle());
    assert_tag_debug_untracked_jul_11_2011(142, success!=0);
}

bool synchronization_event_has_automatic_reset(s_synchronization_event event_handle)
{
    s_synchronization_event_definition const * definition = synchronization_get_synchronization_event_definition(event_handle.handle.object_id);
    return !definition->manual_reset;
}
