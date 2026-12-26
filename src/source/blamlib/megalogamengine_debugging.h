#pragma once
#ifndef __MEGALOGAMENGINE_DEBUGGING_H__
#define __MEGALOGAMENGINE_DEBUGGING_H__

/* ---------- headers */

#include "omaha\profiler\profiler_stopwatch.h"

/* ---------- constants */

/* ---------- definitions */

class megalogamengine_log_trigger_execution :
    public c_stop_watch
{
public:
    megalogamengine_log_trigger_execution(long trigger_index);
    ~megalogamengine_log_trigger_execution(void);

private:
    long m_trigger_index; // 0x18
};

/* ---------- prototypes */

extern void megalogamengine_debugging_initialize(void);
extern void megalogamengine_debugging_update_before_engine(void);

/* ---------- globals */

extern bool g_debug_megalo_tracing;

/* ---------- public code */

#endif // __MEGALOGAMENGINE_DEBUGGING_H__

