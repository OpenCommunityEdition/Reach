#pragma once
#ifndef __OBJECT_SCHEDULER_H__
#define __OBJECT_SCHEDULER_H__

/* ---------- headers */

/* ---------- constants */

enum e_object_scheduler_task
{
    k_object_scheduler_task_count
};

/* ---------- definitions */

/* ---------- prototypes */

extern void __tls_set_g_object_schedule_globals_allocator(void * new_address);
extern long object_scheduler_window_size_get(void);
extern void object_scheduler_initialize(void);
extern void object_scheduler_initialize_for_new_map(void);
extern void object_scheduler_dispose_from_old_map(void);
extern void object_scheduler_dispose(void);
extern void object_scheduler_update(void);
extern bool object_scheduler_update_phase_index(long object_index, e_object_scheduler_task task, long frequency, float cost);

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_SCHEDULER_H__

