#include "omaha\cseries\cseries_errors.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\stack_walk_windows.h"

static s_fatal_error_callbacks fatal_error_callbacks;

void errors_initialize(void)
{
    stack_walk_initialize();
}

void errors_dispose(void)
{
    stack_walk_dispose();
}

bool errors_add_fatal_error_callback(void (*callback)(void))
{
    bool result = false;
    if (VALID_INDEX(fatal_error_callbacks.count, k_maximum_fatal_error_callbacks))
    {
        fatal_error_callbacks.callbacks[fatal_error_callbacks.count] = callback;
        fatal_error_callbacks.count++;
        result = true;
    }
    else
    {
        dwarn(NULL);
    }
    return result;
}

void call_fatal_error_callbacks(void)
{
    for (long index = 0; index < fatal_error_callbacks.count; index++)
    {
        if (fatal_error_callbacks.callbacks[index])
            fatal_error_callbacks.callbacks[index]();
    }
}
