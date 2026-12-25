/* ---------- headers */

#include "omaha\profiler\profiler_tracedump.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\tag_resource_threading.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void trace_next_frame(long thread)
{
    (void)thread;
    generate_event(_event_warning, "trace: tracedumps are not supported on this build");
}

void trace_next_frame_to_file(long thread, char const * filename)
{
    (void)thread;
    (void)filename;
    generate_event(_event_warning, "trace: tracedumps are not supported on this build");
}

void trace_tick(long tick_index)
{
    (void)tick_index;
    generate_event(_event_warning, "trace: tracedumps are not supported on this build");
}

bool trace_dump_is_trace_enabled(void)
{
    return false;
}

bool trace_dump_is_trace_enabled_for_thread(enum e_registered_threads thread)
{
    (void)thread;
    return false;
}

void trace_dump_process_thread_start(enum e_registered_threads thread)
{
    (void)thread;
}

void trace_dump_process_thread_stop(enum e_registered_threads thread)
{
    (void)thread;
}

/* ---------- private code */
