#pragma once
#ifndef __LOCK_TRACKER_H__
#define __LOCK_TRACKER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"

/* ---------- constants */

enum
{
    k_lock_tracker_maximum_depth = 32
};

/* ---------- definitions */

class c_lock_hierarchy;
class c_synchronization_object;

struct s_lock_tracker_entry
{
    c_synchronization_object const * object;
    long lock_node_index;
    unsigned long object_id;
    bool non_stack_ordering;
};

class c_lock_tracker
{
public:
    ~c_lock_tracker(void)
    {
    }
    void initialize(c_lock_hierarchy const * hierarchy);
    void dispose(void);
    void set_enforcement_enabled(bool enabled);
    void check_empty(void) const;
    void verify_push(c_synchronization_object const * object);
    void push(c_synchronization_object const * object);
    void pop(c_synchronization_object const * object);

private:
    bool m_enforcement_enabled;
    c_static_stack<s_lock_tracker_entry, k_lock_tracker_maximum_depth> m_stack;
    c_lock_hierarchy const * m_hierarchy;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOCK_TRACKER_H__

