#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\mutex_windows.cpp"
/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\multithreading\synchronization\mutex_windows.h"
#include "foundation\baselib\multithreading\synchronization\lock_hierarchy.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_mutex mutex_declare(long group_index, s_mutex_definition const * definition)
{
    assert_tag_debug_untracked_jul_11_2011(23, definition);
    assert_tag_debug_untracked_jul_11_2011(24, definition->name);
    s_mutex mutex;
    mutex.handle.object_id = synchronization_declare_mutex(group_index, definition);
    vassert_tag_debug_untracked_jul_11_2011(27, mutex.handle.object_id != NONE, "too many mutexes, increase k_maximum_mutexes");
    return mutex;
}

void mutex_dependency(s_mutex parent, s_mutex child)
{
    long parent_node_index = synchronization_object_get_lock_node_index(parent.handle.object_id);
    long child_node_index = synchronization_object_get_lock_node_index(child.handle.object_id);
    vassert_tag_debug_untracked_jul_11_2011(39, parent_node_index != NONE, "parent mutex not part of hierarchy (only the base group is tracked in the hierarchy)");
    vassert_tag_debug_untracked_jul_11_2011(40, child_node_index != NONE, "child mutex not part of hierarchy (only the base group is tracked in the hierarchy)");
    synchronization_get_lock_hierarchy()->declare_blocking_dependency(parent_node_index, child_node_index);
}

void mutex_critical_section_dependency(s_mutex parent, unsigned long child_object_id)
{
    long parent_node_index = synchronization_object_get_lock_node_index(parent.handle.object_id);
    long child_node_index = synchronization_object_get_lock_node_index(child_object_id);
    vassert_tag_debug_untracked_jul_11_2011(52, parent_node_index != NONE, "parent mutex not part of hierarchy (only the base group is tracked in the hierarchy)");
    vassert_tag_debug_untracked_jul_11_2011(53, child_node_index != NONE, "child critical section not part of hierarchy (only the base group is tracked in the hierarchy)");
    synchronization_get_lock_hierarchy()->declare_blocking_dependency(parent_node_index, child_node_index);
}

void mutex_create(c_synchronization_handle * mutex, unsigned long object_id, long lock_node_index, s_mutex_definition const * definition)
{
    assert_tag_debug_untracked_jul_11_2011(66, object_id!=k_synchronization_object_id_invalid);
    assert_tag_debug_untracked_jul_11_2011(67, !(SYNCHRONIZATION_OBJECT_GROUP(object_id)==k_synchronization_group_base && lock_node_index==NONE));
    assert_tag_debug_untracked_jul_11_2011(68, definition);
    assert_tag_debug_untracked_jul_11_2011(69, definition->name);
    assert_tag_debug_untracked_jul_11_2011(70, mutex);
    HANDLE handle = CreateMutexA(NULL, definition->initially_owned, NULL);
    vassert_tag_debug_untracked_jul_11_2011(73, VALID_HANDLE(handle), "failed to create mutex");
    mutex->initialize(object_id);
    mutex->set_lock_node_index(lock_node_index);
    mutex->set_handle(handle);
    if (definition->initially_owned)
    {
        long thread_index = synchronization_get_current_thread_index();
        g_synchronization_lock_tracker->verify_push(mutex);
        mutex->set_lock_count(thread_index, 1);
        g_synchronization_lock_tracker->push(mutex);
    }
}

void c_synchronization_object::set_lock_count(long thread_index, long lock_count)
{
    m_locking_thread.set(thread_index);
    m_lock_count.set(lock_count);
}

void mutex_destroy(c_synchronization_handle * mutex)
{
    assert_tag_debug_untracked_jul_11_2011(96, mutex);
    HANDLE handle = mutex->get_handle();
    assert_tag_debug_untracked_jul_11_2011(99, VALID_HANDLE(handle));
    mutex->set_handle(INVALID_HANDLE_VALUE);
    BOOL success = CloseHandle(handle);
    vassert_tag_debug_untracked_jul_11_2011(103, success, "failed to close mutex handle");
}

void mutex_take_internal(s_mutex mutex_handle, e_mutex_recursive recursive)
{
    c_synchronization_handle * mutex_object = synchronization_get_mutex(mutex_handle.handle.object_id);
    long thread_index = synchronization_get_current_thread_index();
    assert_tag_debug_untracked_jul_11_2011(114, VALID_INDEX(recursive, k_mutex_recursive_count));
    c_synchronization_block_timer blocking_timer(mutex_handle.handle.object_id, mutex_object->get_locking_thread());
    if (recursive != _mutex_recursive_1)
    {
        mutex_object->acquire_prerequisites();
    }
    g_synchronization_lock_tracker->verify_push(mutex_object);
    bool wait_succeeded = wait_for_single_object_internal(mutex_object->get_handle(), INFINITE);
    vassert_tag_debug_untracked_jul_11_2011(129, wait_succeeded, "failed to take mutex");
    if (wait_succeeded)
    {
        mutex_object->increment_lock_count(thread_index);
        g_synchronization_lock_tracker->push(mutex_object);
    }
}

bool mutex_take_timeout_internal(s_mutex mutex_handle, long timeout_milliseconds)
{
    c_synchronization_handle * mutex_object = synchronization_get_mutex(mutex_handle.handle.object_id);
    long thread_index = synchronization_get_current_thread_index();
    bool result = false;
    {
        c_synchronization_block_timer block_timer(mutex_handle.handle.object_id, mutex_object->get_locking_thread());
        g_synchronization_lock_tracker->verify_push(mutex_object);
        result = wait_for_single_object_internal(mutex_object->get_handle(), timeout_milliseconds);
        if (result)
        {
            mutex_object->increment_lock_count(thread_index);
            g_synchronization_lock_tracker->push(mutex_object);
        }
    }
    return result;
}

void mutex_release_internal(s_mutex mutex_handle, e_mutex_recursive recursive)
{
    c_synchronization_handle * mutex = synchronization_get_mutex(mutex_handle.handle.object_id);
    assert_tag_debug_untracked_jul_11_2011(169, VALID_INDEX(recursive, k_mutex_recursive_count));
    g_synchronization_lock_tracker->pop(mutex);
    mutex->decrement_lock_count();
    BOOL success = ReleaseMutex(mutex->get_handle());
    assert_tag_debug_untracked_jul_11_2011(175, success!=0);
    if (recursive != _mutex_recursive_1)
    {
        mutex->release_prerequisites();
    }
}

void mutex_force_release_if_owned_by_thread(c_synchronization_handle * mutex, long thread_index)
{
    if (mutex->get_locking_thread() == thread_index)
    {
        s_mutex mutex_handle;
        mutex_handle.handle.object_id = mutex->get_object_id();
        while (mutex->get_lock_count() > 0)
        {
            mutex_release_internal(mutex_handle, _mutex_recursive_0);
        }
    }
}

long c_synchronization_object::get_lock_count(void) const
{
    return m_lock_count.peek();
}
