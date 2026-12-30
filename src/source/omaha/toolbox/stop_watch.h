#pragma once
#ifndef __STOP_WATCH_H__
#define __STOP_WATCH_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\stop_watch.h"

/* ---------- constants */

/* ---------- definitions */

class c_default_stop_watch_traits
{
public:
    static __int64 get_absolute_time(void);
    static __int64 cycles_per_second(void);
};

class c_thread_stop_watch_traits
{
public:
    static __int64 get_absolute_time(void);
    static __int64 cycles_per_second(void);
};

class c_kernel_stop_watch_traits
{
public:
    static __int64 get_absolute_time(void);
    static __int64 cycles_per_second(void);
};

class c_game_time_stop_watch_traits
{
public:
    static __int64 get_absolute_time(void);
    static __int64 cycles_per_second(void);
};

class c_rasterizer_frame_stop_watch_traits
{
public:
    static __int64 cycles_per_second(void);
    static __int64 get_absolute_time(void);
};

class c_tick_stop_watch_traits
{
public:
    static __int64 cycles_per_second(void);
    static __int64 get_absolute_time(void);
};

template<typename t_traits>
class c_stop_watch_template
{
public:
    c_stop_watch_template(void);
    c_stop_watch_template(__int64 start_time, bool paused) :
        m_elapsed_time(0),
        m_start_time(start_time),
        m_paused(paused)
    {
    }
    __int64 start(void)
    {
        __int64 elapsed = total_elapsed_time_in_cycles();
        if (m_paused)
        {
            m_paused = false;
            m_start_time = t_traits::get_absolute_time();
        }
        return elapsed;
    }
    __int64 hold(void);
    __int64 reset(void)
    {
        __int64 elapsed = stop();
        start();
        return elapsed;
    }
    __int64 stop(void)
    {
        __int64 elapsed = hold();
        m_elapsed_time = 0;
        return elapsed;
    }
    bool paused(void) const
    {
        return m_paused;
    }
    __int64 total_elapsed_time_in_cycles(void) const
    {
        __int64 elapsed = m_elapsed_time;
        if (!m_paused)
        {
            elapsed += get_current_delta();
        }
        return elapsed;
    }
    __int64 get_current_delta(void) const
    {
        __int64 delta = 0;
#line 105
        assert_tag_debug_untracked_jul_11_2011(105, !m_paused);
        delta = t_traits::get_absolute_time() - m_start_time;
        if (delta < 0)
        {
            delta = 0;
        }
        return delta;
    }
    static __int64 cycles_per_second(void)
    {
        return t_traits::cycles_per_second();
    }
    static float cycles_to_seconds(__int64 cycles)
    {
        __int64 cycles_per_second = t_traits::cycles_per_second();
        __int64 seconds = cycles / cycles_per_second;
        __int64 remainder = cycles - seconds * cycles_per_second;
        float decimal_seconds = static_cast<float>(remainder) / static_cast<float>(cycles_per_second);
        decimal_seconds += static_cast<float>(seconds);
        return decimal_seconds;
    }
    float total_elapsed_time_in_seconds(void) const;

private:
    __int64 m_elapsed_time;
    __int64 m_start_time;
    bool m_paused;
};

template<typename t_traits>
inline __int64 c_stop_watch_template<t_traits>::hold(void)
{
    if (!m_paused)
    {
        m_elapsed_time += get_current_delta();
        m_paused = true;
    }
    return m_elapsed_time;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STOP_WATCH_H__
