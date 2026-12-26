/* ---------- headers */

#include <string.h>

#include "omaha/cseries/progress.h"
#include "core/corelib/cseries/cseries_events.h"
#include "core/corelib/cseries/cseries_macros.h"
#include "core/corelib/cseries/cseries_string.h"
#include "baselib/system_time_xenon.h"

enum e_shell_tool_type;
extern e_shell_tool_type shell_tool_type(void);
static long const k_shell_tool_command_line = 2;

static s_progress_globals progress_globals;

/* ---------- public code */

void progress_set_default_callbacks(progress_callbacks const * callbacks)
{
    if (callbacks)
    {
        progress_globals.default_callbacks = *callbacks;
    }
    else
    {
        memset(&progress_globals.default_callbacks, 0, sizeof(progress_globals.default_callbacks));
    }
}

void progress_set_custom_callbacks(progress_callbacks const * callbacks)
{
    if (callbacks)
    {
        progress_globals.custom_callbacks = *callbacks;
    }
    else
    {
        memset(&progress_globals.custom_callbacks, 0, sizeof(progress_globals.custom_callbacks));
    }
}

void progress_disable_callbacks(bool disabled)
{
    progress_globals.disable_callbacks = disabled;
}

void progress_new(char const * description)
{
    progress_done();
    progress_globals.currently_valid = true;
    progress_globals.start_milliseconds = system_milliseconds();

    csstrnzcpy(progress_globals.description, description, NUMBEROF(progress_globals.description));

    progress_globals.last_progress = -1;
    progress_globals.last_milliseconds = 0;

    if (!progress_globals.disable_callbacks)
    {
        if (progress_globals.custom_callbacks.new_proc != NULL)
        {
            progress_globals.custom_callbacks.new_proc(
                progress_globals.description,
                progress_globals.custom_callbacks.user_data);
        }
        else if (progress_globals.default_callbacks.new_proc != NULL)
        {
            progress_globals.default_callbacks.new_proc(
                progress_globals.description,
                progress_globals.default_callbacks.user_data);
        }
    }
}

long progress_update(long current_amount, long total_amount)
{
    return progress_update_with_description(current_amount, total_amount, NULL);
}

long progress_update_with_description(long current_amount, long total_amount, char const * optional_description)
{
    unsigned long milliseconds = system_milliseconds();

    __int64 preciser_current_amount = PIN(current_amount, 0, total_amount);
    __int64 preciser_total_amount = MAX(total_amount, 1);

    long progress = static_cast<long>(100 * preciser_current_amount / preciser_total_amount);

    if (progress_globals.currently_valid)
    {
        if (shell_tool_type() != k_shell_tool_command_line ||
            progress >= progress_globals.last_progress + 20 ||
            milliseconds - progress_globals.last_milliseconds > 500)
        {
            progress_globals.last_progress = progress;
            progress_globals.last_milliseconds = milliseconds;

            if (!progress_globals.disable_callbacks)
            {
                if (progress_globals.custom_callbacks.update_proc != NULL)
                {
                    progress_globals.custom_callbacks.update_proc(
                        progress_globals.description,
                        optional_description,
                        progress,
                        progress_globals.custom_callbacks.user_data);
                }
                else if (progress_globals.default_callbacks.update_proc != NULL)
                {
                    progress_globals.default_callbacks.update_proc(
                        progress_globals.description,
                        optional_description,
                        progress,
                        progress_globals.default_callbacks.user_data);
                }
            }
        }
    }

    return progress;
}

void progress_done(void)
{
    if (progress_globals.currently_valid)
    {
        if (!progress_globals.disable_callbacks)
        {
            if (progress_globals.custom_callbacks.done_proc != NULL)
            {
                progress_globals.custom_callbacks.done_proc(
                    progress_globals.description,
                    progress_globals.custom_callbacks.user_data);
            }
            else if (progress_globals.default_callbacks.done_proc != NULL)
            {
                progress_globals.default_callbacks.done_proc(
                    progress_globals.description,
                    progress_globals.default_callbacks.user_data);
            }
        }

        generate_event(
            _event_message,
            "system:progress: %s, total time: %.2f seconds",
            progress_globals.description,
            static_cast<float>(system_milliseconds() - progress_globals.start_milliseconds) / 1000.0f);

        progress_globals.currently_valid = false;
    }
}
