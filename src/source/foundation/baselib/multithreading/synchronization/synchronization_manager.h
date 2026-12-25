#pragma once
#ifndef __SYNCHRONIZATION_MANAGER_H__
#define __SYNCHRONIZATION_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_lock_hierarchy;

/* ---------- prototypes */

extern c_lock_hierarchy const * synchronization_get_lock_hierarchy_const(void);
extern char const * synchronization_object_get_name(unsigned long object_id);
extern bool wait_for_single_object_internal(void * object, long timeout_milliseconds);

/* ---------- globals */

/* ---------- public code */

#endif // __SYNCHRONIZATION_MANAGER_H__

