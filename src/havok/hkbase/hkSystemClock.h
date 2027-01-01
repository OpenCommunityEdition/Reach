#pragma once
#ifndef __HKSYSTEMCLOCK_H__
#define __HKSYSTEMCLOCK_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"
#include "havok\hkbase\hkSingleton.h"

/* ---------- constants */

/* ---------- definitions */

class hkSystemClock : public hkReferencedObject, public hkSingleton<hkSystemClock>
{
public:
    hkSystemClock();
    virtual unsigned __int64 getTickCounter() = 0;
    virtual unsigned __int64 getTicksPerSecond() = 0;
};

/* ---------- prototypes */
class hkWindowsSystemClock : public hkSystemClock
{
public:
    virtual unsigned __int64 getTickCounter();
    virtual unsigned __int64 getTicksPerSecond();
};


/* ---------- globals */

/* ---------- public code */

#endif // __HKSYSTEMCLOCK_H__

