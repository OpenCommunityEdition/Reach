#pragma once
#ifndef __PROFILER_COUNTERS_H__
#define __PROFILER_COUNTERS_H__

/* ---------- headers */

#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

struct s_performance_counter_globals
{
    LARGE_INTEGER frequency;
    bool initialized;
};

/* ---------- prototypes */

extern void initialize_performance_counters(void);

/* ---------- globals */

/* ---------- public code */

#endif // __PROFILER_COUNTERS_H__

