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
    bool initial_state;
};

/* ---------- prototypes */

extern s_synchronization_event synchronization_event_declare(long lock_node_index, s_synchronization_event_definition const * definition);
extern void synchronization_event_set_internal(s_synchronization_event event);
extern void synchronization_event_reset_internal(s_synchronization_event event);
extern bool synchronization_event_wait_timeout_internal(s_synchronization_event event, long timeout_milliseconds);

/* ---------- globals */

/* ---------- public code */

#endif // __SYNCHRONIZATION_EVENT_WINDOWS_H__

