#pragma once
#ifndef __LOCKFREE_EVENT_FIFO_H__
#define __LOCKFREE_EVENT_FIFO_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\primitives\synchronized_list_windows.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_event_type, long k_maximum_count>
class t_event_fifo
{
public:
    t_event_fifo(void);
    ~t_event_fifo(void);

    void initialize(void);
    void dispose(void);
    void reset(void);
    long peek_pending_count(void) const;
    t_event_type * get_next_readable_event(void);
    t_event_type * get_next_writable_event(void);
    void queue_readable_event(t_event_type * event);
    void queue_writable_event(t_event_type * event);
    bool valid_event(t_event_type const * event) const;

private:
    enum e_readable_list
    {
        _readable_list_ordered = 0,
        _readable_list_incoming,
        k_readable_list_count
    };

    s_static_array<t_event_type, k_maximum_count> m_events;
    s_synchronized_list_header m_readable_lists[k_readable_list_count];
    s_synchronized_list_header m_writable_list;
    bool m_initialized;
};

#include "foundation\threadlib\multithreading\datatypes\lockfree_event_fifo.inl"

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOCKFREE_EVENT_FIFO_H__
