#pragma once
#ifndef __HKDELAYEDFREEALLOCATOR_H__
#define __HKDELAYEDFREEALLOCATOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkColor.h"

class hkDelayedFreeAllocator : public hkMemoryAllocator
{
public:
    struct Limits
    {
        Limits();
        int m_seed;
        int m_maxAllocs;
        int m_maxBytes;
        int m_maxBlockSize;
    };
    struct Alloc
    {
        void * m_block;
        int m_size;
    };

    hkDelayedFreeAllocator();
    static void operator delete(void * p);
    void init(hkMemoryAllocator * allocator, Limits * limits);
    void quit();
    int isOk() const;
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual int getAllocatedSize(void const * p, int numBytes);

private:
    hkMemoryAllocator * m_allocator;
    hkArrayBase<Alloc> m_allocs;
    Limits m_limits;
    hkPseudoRandomGenerator m_random;
    int m_numBytes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDELAYEDFREEALLOCATOR_H__

