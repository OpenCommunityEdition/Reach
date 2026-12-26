#include "baselib\system_time_windows.h"
#include <time.h>
#include <xtl.h>

__int64 system_seconds_since_1970(void)
{
    __time64_t seconds;
    _time64(&seconds);
    return seconds;
}

unsigned long system_seconds_since_1970_UNSAFE(void)
{
    return static_cast<unsigned long>(system_seconds_since_1970());
}

__int64 system_performance_timer_get(void)
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return counter.QuadPart;
}

__int64 system_performance_timer_frequency(void)
{
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    return frequency.QuadPart;
}
