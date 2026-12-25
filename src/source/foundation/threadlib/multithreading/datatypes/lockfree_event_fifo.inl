#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib/multithreading/datatypes/lockfree_event_fifo.inl"

#include "core\corelib\cseries\cseries_asserts.h"

template<typename t_event_type, long k_maximum_count>
t_event_fifo<t_event_type, k_maximum_count>::t_event_fifo(void)
{
    m_initialized = false;
}

template<typename t_event_type, long k_maximum_count>
t_event_fifo<t_event_type, k_maximum_count>::~t_event_fifo(void)
{
}

template<typename t_event_type, long k_maximum_count>
void t_event_fifo<t_event_type, k_maximum_count>::initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(22, !m_initialized);

    synchronized_list_initialize(&m_readable_lists[_readable_list_ordered]);
    synchronized_list_initialize(&m_readable_lists[_readable_list_incoming]);
    synchronized_list_initialize(&m_writable_list);

    for (long index = 0; index < s_static_array<t_event_type, k_maximum_count>::get_count(); index++)
    {
        synchronized_list_entry_clear(&m_events[index].list_entry);
    }

    {
        s_static_array<s_synchronized_list_entry *, k_maximum_count> writable_entries;
        long writable_entry_count = 0;

        for (long index = 0; index < s_static_array<t_event_type, k_maximum_count>::get_count(); index++)
        {
            writable_entries[writable_entry_count++] = &m_events[index].list_entry;
        }

        synchronized_list_push_multiple(&m_writable_list, writable_entry_count, writable_entries.get_elements());
    }

    m_initialized = true;
}

template<typename t_event_type, long k_maximum_count>
void t_event_fifo<t_event_type, k_maximum_count>::dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(55, m_initialized);

    reset();
    m_initialized = false;
}

template<typename t_event_type, long k_maximum_count>
void t_event_fifo<t_event_type, k_maximum_count>::reset(void)
{
    assert_tag_debug_untracked_jul_11_2011(68, m_initialized);

    for (long index = 0; index < k_readable_list_count; index++)
    {
        s_synchronized_list_entry * next;
        s_synchronized_list_entry * entry = synchronized_list_flush(&m_readable_lists[index]);

        while (entry != NULL)
        {
            next = synchronized_list_entry_set(entry, NULL);
            synchronized_list_push(&m_writable_list, entry);
            entry = next;
        }
    }
}

template<typename t_event_type, long k_maximum_count>
long t_event_fifo<t_event_type, k_maximum_count>::peek_pending_count(void) const
{
    long count = 0;

    assert_tag_debug_untracked_jul_11_2011(94, m_initialized);

    for (long index = 0; index < k_readable_list_count; index++)
    {
        count += synchronized_list_get_count(const_cast<s_synchronized_list_header *>(&m_readable_lists[index]));
    }

    return count;
}

template<typename t_event_type, long k_maximum_count>
t_event_type * t_event_fifo<t_event_type, k_maximum_count>::get_next_readable_event(void)
{
    t_event_type * result = NULL;
    s_synchronized_list_entry * chain = synchronized_list_flush(&m_readable_lists[_readable_list_ordered]);

    if (chain == NULL)
    {
        chain = synchronized_list_flush(&m_readable_lists[_readable_list_incoming]);
    }

    if (chain != NULL)
    {
        s_synchronized_list_entry * event_entry = chain;
        s_synchronized_list_entry * previous = NULL;
        s_synchronized_list_entry * next = NULL;

        // events are pushed in LIFO order, so reverse the chain to find the oldest one
        while (event_entry != NULL)
        {
            next = synchronized_list_entry_set(event_entry, previous);
            previous = event_entry;
            event_entry = next;
        }

        result = reinterpret_cast<t_event_type *>(previous);
        event_entry = synchronized_list_entry_set(previous, NULL);

        assert_tag_debug_untracked_jul_11_2011(137, valid_event(result));
        assert_tag_debug_untracked_jul_11_2011(138, synchronized_list_entry_next(&result->list_entry)==NULL);

        // return the remaining events, which leaves them in LIFO order again
        while (event_entry != NULL)
        {
            next = synchronized_list_entry_next(event_entry);
            synchronized_list_push(&m_readable_lists[_readable_list_ordered], event_entry);
            event_entry = next;
        }
    }

    return result;
}

template<typename t_event_type, long k_maximum_count>
t_event_type * t_event_fifo<t_event_type, k_maximum_count>::get_next_writable_event(void)
{
    s_synchronized_list_entry * entry = synchronized_list_pop(&m_writable_list);
    t_event_type * event = reinterpret_cast<t_event_type *>(entry);

    assert_tag_debug_untracked_jul_11_2011(161, event==NULL || valid_event(event));

    return event;
}

template<typename t_event_type, long k_maximum_count>
void t_event_fifo<t_event_type, k_maximum_count>::queue_readable_event(t_event_type * event)
{
    assert_tag_debug_untracked_jul_11_2011(172, valid_event(event));

    synchronized_list_push(&m_readable_lists[_readable_list_incoming], &event->list_entry);
}

template<typename t_event_type, long k_maximum_count>
void t_event_fifo<t_event_type, k_maximum_count>::queue_writable_event(t_event_type * event)
{
    assert_tag_debug_untracked_jul_11_2011(181, valid_event(event));

    synchronized_list_push(&m_writable_list, &event->list_entry);
}

template<typename t_event_type, long k_maximum_count>
bool t_event_fifo<t_event_type, k_maximum_count>::valid_event(t_event_type const * event) const
{
    bool valid = true;

    valid = valid && m_initialized;
    valid = valid && event != NULL;
    valid = valid && event >= &m_events[0];
    valid = valid && event <= &m_events[s_static_array<t_event_type, k_maximum_count>::get_count() - 1];
    valid = valid && pointer_is_aligned(event, 4);

    return valid;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
