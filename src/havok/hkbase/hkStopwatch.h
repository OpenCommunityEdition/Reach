#pragma once
#ifndef __HKSTOPWATCH_H__
#define __HKSTOPWATCH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkStopwatch
{
public:
    static unsigned __int64 getTickCounter();
    static unsigned __int64 getTicksPerSecond();

protected:
    static float divide64(unsigned __int64 numerator, unsigned __int64 denominator);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTOPWATCH_H__

