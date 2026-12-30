/* ---------- headers */

#include "baselib\output_handler_default_xenon.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "baselib\system_debugger_xenon.h"
#include "baselib\system_debugger_windows.h"

/* ---------- public code */

void c_default_output_handler::handle_output_debug(char const * string)
{
    if (system_is_debugger_present())
    {
        system_output_debug_string(string);
    }
}
