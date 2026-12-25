#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\hs\\remote\\hs_remote.cpp"

/* ---------- headers */

#include "omaha\hs\remote\hs_remote.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\hs\hs.h"
#include "omaha\networking\tools\remote_command.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool hs_process_remote_command(char const * command_string)
{
    long result = 0;
    e_hs_type result_type = _hs_type_void;
    bool success = hs_compile_and_evaluate_result(_event_verbose, "remote_command", command_string, false, false, &result, &result_type);
    if (success)
    {
        hs_result_coerce_to_native(&result, &result_type);
        remote_command_send_hs_result(result, result_type);
    }
    return success;
}

/* ---------- private code */
