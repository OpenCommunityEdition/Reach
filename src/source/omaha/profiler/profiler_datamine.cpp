/* ---------- headers */

#include "omaha\profiler\profiler_datamine.h"

#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\profiler\profiler_export_io.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_profiler_datamine_uploads_enabled = false;

/* ---------- public code */

bool profiler_datamine_active(void)
{
    return profiler_export_io_connected();
}

/* ---------- private code */
