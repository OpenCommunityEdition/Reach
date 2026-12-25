#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\stop_watch.cpp"

/* ---------- headers */

#include <xtl.h>

#include "omaha\toolbox\stop_watch.h"

#include "baselib\system_time_xenon.h"
#include "omaha\game\game_time.h"
#include "omaha\main\main_time.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

__int64 c_default_stop_watch_traits::get_absolute_time(void)
{
    __int64 result = __mftb();
    return result;
}

__int64 c_default_stop_watch_traits::cycles_per_second(void)
{
    __int64 result = 49875000;
    return result;
}

__int64 c_thread_stop_watch_traits::get_absolute_time(void)
{
    __int64 result = 0;
    FILETIME unused_times[3];
    GetThreadTimes(GetCurrentThread(), &unused_times[0], &unused_times[1], &unused_times[2], reinterpret_cast<LPFILETIME>(&result));
    return result;
}

__int64 c_thread_stop_watch_traits::cycles_per_second(void)
{
    __int64 result = 10000000;
    return result;
}

__int64 c_kernel_stop_watch_traits::get_absolute_time(void)
{
    __int64 result = 0;
    FILETIME unused_times[3];
    GetThreadTimes(GetCurrentThread(), &unused_times[0], &unused_times[1], reinterpret_cast<LPFILETIME>(&result), &unused_times[2]);
    return result;
}

__int64 c_kernel_stop_watch_traits::cycles_per_second(void)
{
    __int64 result = 10000000;
    return result;
}

__int64 c_game_time_stop_watch_traits::get_absolute_time(void)
{
    return game_time_get();
}

__int64 c_game_time_stop_watch_traits::cycles_per_second(void)
{
    return game_tick_rate();
}

__int64 c_rasterizer_frame_stop_watch_traits::cycles_per_second(void)
{
    return main_time_get_absolute_rate();
}

__int64 c_rasterizer_frame_stop_watch_traits::get_absolute_time(void)
{
    return main_time_get_absolute();
}

__int64 c_tick_stop_watch_traits::cycles_per_second(void)
{
    return 1000;
}

__int64 c_tick_stop_watch_traits::get_absolute_time(void)
{
    return system_milliseconds();
}

/* ---------- private code */
