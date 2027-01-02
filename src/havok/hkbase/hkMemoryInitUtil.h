#pragma once
#ifndef __HKMEMORYINITUTIL_H__
#define __HKMEMORYINITUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

class hkMemoryAllocator;
class hkMemoryRouter;

namespace hkMemoryInitUtil
{
    hkMemoryRouter * initFreeList(hkMemoryAllocator * systemAllocator = HK_NULL);
    hkMemoryRouter * initChecking(hkMemoryAllocator * systemAllocator = HK_NULL);
    hkMemoryRouter * initSimple(hkMemoryAllocator * systemAllocator = HK_NULL);
    hkMemoryRouter * initOptimizer(hkMemoryAllocator * systemAllocator = HK_NULL);
    void quit();
    void refreshDebugSymbols();
    void initMemoryTracker();
    void quitMemoryTracker();

    extern hkMemoryAllocator * defaultSystemAllocator;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYINITUTIL_H__

