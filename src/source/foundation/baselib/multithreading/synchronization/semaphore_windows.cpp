#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\semaphore_windows.cpp"
/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\files\file_path.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_semaphore const k_semaphore_invalid = { { k_synchronization_object_id_invalid } };

/* ---------- public code */

s_semaphore semaphore_declare(long group_index, s_semaphore_definition const * definition)
{
    assert_tag_debug_untracked_jul_11_2011(27, definition);
    assert_tag_debug_untracked_jul_11_2011(28, definition->name);
    assert_tag_debug_untracked_jul_11_2011(29, definition->maximum_count>0);
    assert_tag_debug_untracked_jul_11_2011(30, definition->initial_count>=0 && definition->initial_count<=definition->maximum_count);
    s_semaphore semaphore;
    semaphore.handle.object_id = synchronization_declare_semaphore(group_index, definition);
    vassert_tag_debug_untracked_jul_11_2011(33, semaphore.handle.object_id != NONE, "too many semaphores, increase k_maximum_semaphores");
    return semaphore;
}

void semaphore_create(c_semaphore_instance * semaphore, unsigned long object_id, long lock_node_index, s_semaphore_definition const * definition)
{
    assert_tag_debug_untracked_jul_11_2011(46, object_id!=k_synchronization_object_id_invalid);
    assert_tag_debug_untracked_jul_11_2011(47, !(SYNCHRONIZATION_OBJECT_GROUP(object_id)==k_synchronization_group_base && lock_node_index==NONE));
    assert_tag_debug_untracked_jul_11_2011(48, definition);
    assert_tag_debug_untracked_jul_11_2011(49, definition->name);
    assert_tag_debug_untracked_jul_11_2011(50, definition->maximum_count>0);
    assert_tag_debug_untracked_jul_11_2011(51, definition->initial_count>=0 && definition->initial_count<=definition->maximum_count);
    assert_tag_debug_untracked_jul_11_2011(52, semaphore);
    HANDLE handle = CreateSemaphoreA(NULL, definition->initial_count, definition->maximum_count, NULL);
    vassert_tag_debug_untracked_jul_11_2011(55, VALID_HANDLE(handle), "failed to create semaphore");
    semaphore->initialize(object_id);
    semaphore->set_lock_node_index(lock_node_index);
    semaphore->set_handle(handle);
    semaphore->reset_reference_counts(definition->universal_reference_count);
}

void c_synchronization_handle::set_handle(void * handle)
{
    m_handle = handle;
}

void semaphore_destroy(c_semaphore_instance * semaphore)
{
    assert_tag_debug_untracked_jul_11_2011(69, semaphore);
    HANDLE handle = semaphore->get_handle();
    assert_tag_debug_untracked_jul_11_2011(72, VALID_HANDLE(handle));
    semaphore->set_handle(INVALID_HANDLE_VALUE);
    BOOL success = CloseHandle(handle);
    vassert_tag_debug_untracked_jul_11_2011(76, success, "failed to close semaphore handle");
}

void * c_synchronization_handle::get_handle(void) const
{
    return m_handle;
}

long semaphore_release_internal(s_semaphore sem, bool * out_released)
{
    c_semaphore_instance * semaphore_object = synchronization_get_semaphore(sem.handle.object_id);
    long previous_semaphore_count = 0;
    bool released = false;
    BOOL success = ReleaseSemaphore(semaphore_object->get_handle(), 1, &previous_semaphore_count);
    vassert_tag_debug_untracked_jul_11_2011(89, success || semaphore_object->is_universal(), "failed to release semaphore - possible overflow of maximum count?");
    if (success)
    {
        semaphore_object->remove_reference();
        released = true;
    }
    if (out_released)
    {
        *out_released = released;
    }
    return previous_semaphore_count;
}

bool c_semaphore_instance::is_universal(void) const
{
    return m_universal_reference_count;
}

void semaphore_take_internal(s_semaphore sem)
{
    c_semaphore_instance * semaphore_instance = synchronization_get_semaphore(sem.handle.object_id);
    c_synchronization_block_timer blocking_timer(sem.handle.object_id, NONE);
    bool wait_succeeded = wait_for_single_object_internal(semaphore_instance->get_handle(), INFINITE);
    vassert_tag_debug_untracked_jul_11_2011(110, wait_succeeded, "failed to take semaphore");
    if (wait_succeeded)
    {
        g_synchronization_lock_tracker->verify_push(semaphore_instance);
        semaphore_instance->add_reference();
    }
}

bool semaphore_try_and_take_internal(s_semaphore sem)
{
    c_semaphore_instance * semaphore_instance = synchronization_get_semaphore(sem.handle.object_id);
    bool success;
    {
        c_synchronization_block_timer blocking_timer(sem.handle.object_id, NONE);
        success = wait_for_single_object_internal(semaphore_instance->get_handle(), 0);
        if (success)
        {
            g_synchronization_lock_tracker->verify_push(semaphore_instance);
            semaphore_instance->add_reference();
        }
    }
    return success;
}

bool semaphore_is_valid(s_semaphore sem)
{
    return sem.handle.object_id != k_semaphore_invalid.handle.object_id;
}

long semaphore_get_initial_count(s_semaphore sem)
{
    s_semaphore_definition const * definition = synchronization_get_semaphore_definition(sem.handle.object_id);
    return definition->initial_count;
}

long semaphore_get_maximum_count(s_semaphore sem)
{
    s_semaphore_definition const * definition = synchronization_get_semaphore_definition(sem.handle.object_id);
    return definition->maximum_count;
}

long semaphore_get_current_thread_reference_count(s_semaphore sem)
{
    c_semaphore_instance * semaphore_instance = synchronization_get_semaphore(sem.handle.object_id);
    return semaphore_instance->get_reference_count();
}

void c_semaphore_instance::reset_reference_counts(bool universal_reference_count)
{
    m_universal_reference_count = universal_reference_count;
    m_reference_counts.set_all(0);
}

void c_semaphore_instance::force_release_if_owned_by_thread(long thread_index)
{
    long reference_count;
    s_semaphore semaphore;
    semaphore.handle.object_id = get_object_id();
    if (!m_universal_reference_count)
    {
        while ((reference_count = get_reference_count()) > 0)
        {
            bool released = false;
            semaphore_release_internal(semaphore, &released);
            vassert_tag_debug_untracked_jul_11_2011(207, released, "unable to force-release semaphore");
            if (!released)
            {
                static long category = -1;
                s_event_properties properties = { _event_error, 0, category };
                if (event_query(&properties))
                {
                    long event_id = event_process(
                        &properties,
                        "synchronization:semaphore: semaphore '%s' unable to force-release thread %d %s reference-count (%d)",
                        synchronization_object_get_name(get_object_id()),
                        thread_index,
                        m_universal_reference_count ? "universal" : "per-thread",
                        reference_count);
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &category);
                    }
                }
                break;
            }
        }
    }
    else
    {
        bool universal_reference_released = false;
        do
        {
            semaphore_release_internal(semaphore, &universal_reference_released);
        }
        while (universal_reference_released);
    }
}

unsigned long c_synchronization_object::get_object_id(void) const
{
    return m_object_id;
}

long c_semaphore_instance::get_reference_count(void) const
{
    long thread_index = synchronization_get_current_thread_index();
    assert_tag_debug_untracked_jul_11_2011(236, !m_universal_reference_count);
    return m_reference_counts[thread_index];
}

void c_semaphore_instance::add_reference(void)
{
    if (!m_universal_reference_count)
    {
        long thread_index = synchronization_get_current_thread_index();
        m_reference_counts[thread_index]++;
    }
}

void c_semaphore_instance::remove_reference(void)
{
    if (!m_universal_reference_count)
    {
        long thread_index = synchronization_get_current_thread_index();
        m_reference_counts[thread_index] = int_max(m_reference_counts[thread_index] - 1, 0);
    }
}
