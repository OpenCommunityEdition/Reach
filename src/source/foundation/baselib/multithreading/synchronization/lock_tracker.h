#pragma once
#ifndef __LOCK_TRACKER_H__
#define __LOCK_TRACKER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_lock_hierarchy;
class c_synchronization_object;

class c_lock_tracker
{
public:
    void initialize(c_lock_hierarchy const * hierarchy);
    void dispose(void);
    void set_enforcement_enabled(bool enabled);
    void check_empty(void) const;
    void verify_push(c_synchronization_object const * object);
    void push(c_synchronization_object const * object);
    void pop(c_synchronization_object const * object);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOCK_TRACKER_H__

