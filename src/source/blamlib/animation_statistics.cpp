/* ---------- headers */

#include "blamlib\animation_statistics.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"

/* ---------- prototypes */

extern bool console_get_command_slow(char const * name, c_static_string<256> * command);

/* ---------- globals */

bool g_animation_statistic_accumulator_enabled;

/* ---------- public code */

void animation_statistics_dump(void)
{
    generate_event(_event_critical, "Animation statistic gathering is not enabled in this build");
}

void animation_statistic_initialize_for_new_map(void)
{
}

void animation_statistic_dispose_from_old_map(void)
{
}

void animation_statistic_initialize(void)
{
    // This build still checks for the console setting even though gathering is disabled.
    bool enabled = false;
    c_static_string<256> command;
    if (console_get_command_slow("g_animation_statistic_accumulator_enabled", &command))
    {
        enabled = true;
    }

    generate_event(_event_critical, "Animation statistic gathering is not enabled in this build");
}

void animation_statistic_dispose(void)
{
    generate_event(_event_critical, "Animation statistic gathering is not enabled in this build");
}
