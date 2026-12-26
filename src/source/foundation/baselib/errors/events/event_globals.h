#pragma once
#ifndef __EVENT_GLOBALS_H__
#define __EVENT_GLOBALS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void events_suppress_output(bool suppress);
extern void events_set_output_level_by_name(char const * name, enum e_event_level level);

extern void events_internal_error(char const * format, ...);
extern void events_blocking_begin(void);
extern void events_blocking_end(void);
extern void events_force_emergency_redirection_thread_push(void);
extern void events_force_emergency_redirection_thread_pop(void);
extern bool events_register_listener(class c_event_listener * listener);
extern void events_unregister_listener(class c_event_listener * listener);

/* ---------- globals */

/* ---------- public code */

#endif // __EVENT_GLOBALS_H__

