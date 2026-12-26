#pragma once
#ifndef __SYNCHRONIZATION_MANAGER_H__
#define __SYNCHRONIZATION_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\synchronization\lock_tracker.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"

/* ---------- constants */

/* ---------- definitions */

class c_lock_hierarchy;
class c_semaphore_instance;
struct s_busy_wait_definition;
struct s_mutex_definition;
struct s_semaphore_definition;
struct s_synchronization_event_definition;
struct s_virtual_guard_block_definition;

class c_synchronization_block_timer
{
public:
    c_synchronization_block_timer(unsigned long object_id, long blocking_thread_index);
    ~c_synchronization_block_timer(void);

private:
    __int64 m_start_time;
    unsigned long m_object_id;
    long m_blocking_thread_index;
};

/* ---------- prototypes */

extern void synchronization_manager_dispose(void);
extern bool synchronization_manager_initialized(void);
extern void synchronization_release_objects_owned_by_thread(void);
extern void synchronization_release_crash_required_objects_owned_by_thread(void);
extern void synchronization_enable_lock_enforcement(bool enable);
extern long synchronization_get_current_thread_index(void);
extern c_lock_hierarchy * synchronization_get_lock_hierarchy(void);
extern c_lock_hierarchy const * synchronization_get_lock_hierarchy_const(void);
extern unsigned long synchronization_declare_mutex(long group_index, s_mutex_definition const * definition);
extern unsigned long synchronization_declare_synchronization_event(long group_index, s_synchronization_event_definition const * definition);
extern unsigned long synchronization_declare_semaphore(long group_index, s_semaphore_definition const * definition);
extern unsigned long synchronization_declare_virtual_guard_block(long group_index, s_virtual_guard_block_definition const * definition);
extern char const * synchronization_object_get_name(unsigned long object_id);
extern long synchronization_object_get_lock_node_index(unsigned long object_id);
extern c_synchronization_handle * synchronization_get_mutex(unsigned long object_id);
extern c_synchronization_handle * synchronization_get_synchronization_event(unsigned long object_id);
extern c_semaphore_instance * synchronization_get_semaphore(unsigned long object_id);
extern c_synchronization_object * synchronization_get_virtual_guard_block(unsigned long object_id);
extern s_synchronization_event_definition const * synchronization_get_synchronization_event_definition(unsigned long object_id);
extern s_semaphore_definition const * synchronization_get_semaphore_definition(unsigned long object_id);
extern bool wait_for_single_object_internal(void * handle, long timeout_milliseconds);
extern long synchronization_declare_object_group(void);
extern void synchronization_create_object_group(long group_index);
extern void synchronization_destroy_object_group(long group_index);
extern unsigned long synchronization_declare_busy_wait(long lock_level, s_busy_wait_definition const * definition);

/* ---------- globals */

extern __declspec(thread) c_lock_tracker * g_synchronization_lock_tracker;

/* ---------- public code */

#endif // __SYNCHRONIZATION_MANAGER_H__

