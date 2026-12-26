/* ---------- headers */

#include "baselib\thread_execution_windows.h"

/* ---------- prototypes */

extern "C" int __stdcall SwitchToThread(void);
extern "C" void __stdcall Sleep(unsigned long milliseconds);

/* ---------- public code */

bool thread_switch(void)
{
    bool switched = false;
    if (SwitchToThread())
        switched = true;
    return switched;
}

void thread_sleep(unsigned long milliseconds)
{
    Sleep(milliseconds);
}
