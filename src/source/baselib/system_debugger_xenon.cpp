/* ---------- headers */

#include "baselib\system_debugger_xenon.h"
#include <xtl.h>
#include <xbdm.h>

/* ---------- public code */

bool system_is_debugger_present(void)
{
    bool present = false;
    present = DmIsDebuggerPresent() != 0;
    return present;
}
