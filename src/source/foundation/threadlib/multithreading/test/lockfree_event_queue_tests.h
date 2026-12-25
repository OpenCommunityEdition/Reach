#pragma once
#ifndef __LOCKFREE_EVENT_QUEUE_TESTS_H__
#define __LOCKFREE_EVENT_QUEUE_TESTS_H__

/* ---------- headers */

#include "foundation\threadlib\multithreading\datatypes\lockfree_event_queue.h"

/* ---------- constants */

/* ---------- definitions */

struct __declspec(align(16)) s_test_event : public s_synchronized_list_entry
{
    long payload;
};

/* ---------- prototypes */

extern void lockfree_event_queue_run_unit_test(void);

/* ---------- globals */

/* ---------- public code */

#endif // __LOCKFREE_EVENT_QUEUE_TESTS_H__

