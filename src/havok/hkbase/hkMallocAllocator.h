#pragma once
#ifndef __HKMALLOCALLOCATOR_H__
#define __HKMALLOCALLOCATOR_H__

/* ---------- headers */

#include "havok\hkbase\hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

class hkMallocAllocator : public hkMemoryAllocator
{
public:
    explicit hkMallocAllocator(int align = 16);
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual void resetPeakMemoryStatistics();
    virtual int getAllocatedSize(void const * p, int numBytes);

private:
    int m_align;
    unsigned int m_currentUse;
    unsigned int m_peakUse;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMALLOCALLOCATOR_H__

