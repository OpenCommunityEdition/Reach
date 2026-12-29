#pragma once
#ifndef __THREADLIB_UNIT_TESTS_H__
#define __THREADLIB_UNIT_TESTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


struct s_unit_test_function
{
    char const * name;
    void (*function)(void);
};

extern s_unit_test_function g_threadlib_unit_test_functions[];

extern void threadlib_run_unit_tests(void);

#endif // __THREADLIB_UNIT_TESTS_H__

