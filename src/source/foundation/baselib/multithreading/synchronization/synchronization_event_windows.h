#pragma once
#ifndef __SYNCHRONIZATION_EVENT_WINDOWS_H__
#define __SYNCHRONIZATION_EVENT_WINDOWS_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"

/* ---------- constants */

/* ---------- definitions */

struct s_synchronization_event
{
    s_synchronization_handle handle;
};

struct s_synchronization_event_definition
{
    char const * name;
    bool manual_reset;
    bool initially_signaled;
    bool allow_wait_while_holding_locks;
};

/* ---------- prototypes */

extern s_synchronization_event synchronization_event_declare(long group_index, s_synchronization_event_definition const * definition);
extern void synchronization_event_create(c_synchronization_handle * event, unsigned long object_id, s_synchronization_event_definition const * definition);
extern void synchronization_event_destroy(c_synchronization_handle * event);
extern void synchronization_event_wait_internal(s_synchronization_event event_handle);
extern bool synchronization_event_wait_timeout_internal(s_synchronization_event event_handle, long timeout_milliseconds);
extern void synchronization_event_set_internal(s_synchronization_event event_handle);
extern void synchronization_event_reset_internal(s_synchronization_event event_handle);
extern bool synchronization_event_has_automatic_reset(s_synchronization_event event_handle);

/* ---------- globals */

/* ---------- public code */

#endif // __SYNCHRONIZATION_EVENT_WINDOWS_H__

