#pragma once
#ifndef __HKSTOPWATCH_H__
#define __HKSTOPWATCH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkBaseTypes.h"

class hkStopwatch
{
public:
    explicit hkStopwatch(char const * name);
    void reset();
    void start();
    void stop();
    hkBool isRunning() const;
    float getElapsedSeconds() const;
    unsigned __int64 getElapsedTicks() const;

    static unsigned __int64 getTickCounter();
    static unsigned __int64 getTicksPerSecond();

protected:
    static float divide64(unsigned __int64 numerator, unsigned __int64 denominator);

    unsigned __int64 m_ticksAtStart;
    unsigned __int64 m_ticksTotal;
    unsigned __int64 m_ticksAtSplit;
    unsigned __int64 m_splitTotal;
    hkBool m_running_flag;
    int m_numTimings;
    char const * m_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/System/Stopwatch/hkStopwatch.inl"

inline hkStopwatch::hkStopwatch(char const * name)
{
    m_name = name;
    reset();
}

inline void hkStopwatch::reset()
{
    m_ticksAtStart = 0;
    m_ticksTotal = 0;
    m_ticksAtSplit = 0;
    m_splitTotal = 0;
    m_running_flag = false;
    m_numTimings = 0;
}

inline void hkStopwatch::start()
{
#line 27
    HK_ASSERT(0x28f9f73c, ! m_running_flag);
    m_running_flag = true;
    m_ticksAtStart = getTickCounter();
    m_ticksAtSplit = m_ticksAtStart;
}

inline void hkStopwatch::stop()
{
#line 35
    HK_ASSERT(0x1d900cad, m_running_flag);
    m_running_flag = false;
    unsigned __int64 now = getTickCounter();
    m_ticksTotal += now - m_ticksAtStart;
    m_splitTotal += now - m_ticksAtSplit;
    ++m_numTimings;
}

inline hkBool hkStopwatch::isRunning() const
{
    return m_running_flag;
}

inline float hkStopwatch::getElapsedSeconds() const
{
    return divide64(getElapsedTicks(), getTicksPerSecond());
}

inline unsigned __int64 hkStopwatch::getElapsedTicks() const
{
    unsigned __int64 ticks = m_ticksTotal;
    if (m_running_flag)
        ticks += getTickCounter() - m_ticksAtStart;
    return ticks;
}

#pragma pop_macro("__FILE_HAVOK__")

#endif // __HKSTOPWATCH_H__

