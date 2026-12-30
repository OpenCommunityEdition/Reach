/* ---------- headers */

#include "baselib\system_debugger_windows.h"
#include <xtl.h>

/* ---------- public code */

void system_output_debug_string(char const * string)
{
    OutputDebugStringA(string);
}
