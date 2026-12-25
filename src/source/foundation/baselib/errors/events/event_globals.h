#pragma once
#ifndef __EVENT_GLOBALS_H__
#define __EVENT_GLOBALS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void events_internal_error(char const * format, ...);
extern bool events_register_listener(class c_event_listener * listener);
extern void events_unregister_listener(class c_event_listener * listener);

/* ---------- globals */

/* ---------- public code */

#endif // __EVENT_GLOBALS_H__

