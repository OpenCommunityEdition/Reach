#pragma once
#ifndef __HKSTATISTICSCOLLECTORUTIL_H__
#define __HKSTATISTICSCOLLECTORUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkStatisticsCollectorUtil
{
public:
    static hkBool hasContents(hkClass const & cls);
    static void addClassContentsAll(void const * object, hkClass const & cls, hkStatisticsCollector * collector);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTATISTICSCOLLECTORUTIL_H__

