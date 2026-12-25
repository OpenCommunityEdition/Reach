#pragma once
#ifndef __THREAD_WRAPPER_TESTS_H__
#define __THREAD_WRAPPER_TESTS_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\threads\thread_wrappers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void thread_wrapper_run_unit_tests(void);
extern void thread_wrapper_test_set_affinity(void);
extern void thread_wrapper_test_affinity_single_thread(void);
extern unsigned long thread_wrapper_test_affinity_function(void * parameter);
extern e_thread_xenon_processor thread_wrapper_build_affinity(long processor_index);
extern void thread_wrapper_validate_affinity(long processor_affinity, e_thread_xenon_processor expected_processor_affinity);
extern void thread_wrapper_test_affinity_multiple_threads(void);
extern void thread_wrapper_test_affinity_thread_crew(void);
extern void thread_wrapper_test_affinity_suspension_thread_crew(void);

/* ---------- globals */

/* ---------- public code */

#endif // __THREAD_WRAPPER_TESTS_H__

