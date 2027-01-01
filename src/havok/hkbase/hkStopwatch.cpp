#include "havok\hkbase\hkStopwatch.h"
#include "havok\hkbase\hkSystemClock.h"

template<typename T>
inline T & hkSingleton<T>::getInstance()
{
    return *s_instance;
}

float hkStopwatch::divide64(unsigned __int64 numerator, unsigned __int64 denominator)
{
    return float(double(__int64(numerator)) / double(__int64(denominator)));
}

unsigned __int64 hkStopwatch::getTickCounter()
{
    return hkSystemClock::getInstance().getTickCounter();
}

unsigned __int64 hkStopwatch::getTicksPerSecond()
{
    return hkSystemClock::getInstance().getTicksPerSecond();
}
