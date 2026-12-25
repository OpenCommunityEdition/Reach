#pragma once
#ifndef __THREADS_H__
#define __THREADS_H__

/* ---------- headers */

/* ---------- constants */

#define update_stack_high_water_mark() current_thread_update_stack_high_water_mark_internal(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, __LINE__)

/* ---------- definitions */

/* ---------- prototypes */

extern bool current_thread_update_stack_high_water_mark_internal(char const * file, long line);
extern long get_current_thread_index(void);
extern bool is_main_thread(void);

/* ---------- globals */

/* ---------- public code */

#endif // __THREADS_H__
