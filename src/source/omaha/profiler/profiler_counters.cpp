/* ---------- headers */

#include "omaha\profiler\profiler_counters.h"
#include "core\corelib\cseries\cseries_events.h"

/* ---------- constants */

static __int64 const k_performance_counter_frequency = 49875000;

/* ---------- globals */

static s_performance_counter_globals g_performance_counter_globals;

/* ---------- public code */

void initialize_performance_counters(void)
{
    if (!g_performance_counter_globals.initialized)
    {
        QueryPerformanceFrequency(&g_performance_counter_globals.frequency);
        if (g_performance_counter_globals.frequency.QuadPart != k_performance_counter_frequency)
        {
            generate_event(_event_warning, "system: QueryPerformanceFrequency returned %d instead of 49875000", g_performance_counter_globals.frequency.QuadPart);
            g_performance_counter_globals.frequency.QuadPart = k_performance_counter_frequency;
        }
    }
    g_performance_counter_globals.initialized = true;
}
