#pragma once
#ifndef __PROFILER_TRACEDUMP_H__
#define __PROFILER_TRACEDUMP_H__

/* ---------- headers */

/* ---------- constants */

enum e_registered_threads;

/* ---------- definitions */

/* ---------- prototypes */

extern void trace_next_frame(long thread);
extern void trace_next_frame_to_file(long thread, char const * filename);
extern void trace_tick(long tick_index);
extern bool trace_dump_is_trace_enabled(void);
extern bool trace_dump_is_trace_enabled_for_thread(enum e_registered_threads thread);
extern void trace_dump_process_thread_start(enum e_registered_threads thread);
extern void trace_dump_process_thread_stop(enum e_registered_threads thread);

/* ---------- globals */

/* ---------- public code */

#endif // __PROFILER_TRACEDUMP_H__
