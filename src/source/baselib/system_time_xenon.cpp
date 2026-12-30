/* ---------- headers */

#include "baselib\system_time_xenon.h"
#include <xtl.h>

/* ---------- public code */

unsigned long system_milliseconds(void)
{
    return GetTickCount();
}
