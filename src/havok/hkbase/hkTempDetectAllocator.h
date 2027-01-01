#pragma once
#ifndef __HKTEMPDETECTALLOCATOR_H__
#define __HKTEMPDETECTALLOCATOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkStackTracer.h"
#include "havok/hkbase/hkWin32CriticalSection.h"

class hkTempDetectAllocator : public hkMemoryAllocator
{
public:
    struct AllocInfo
    {
        unsigned __int64 m_threadId;
        int m_traceId;
    };

    hkTempDetectAllocator();
    static void operator delete(void * p);
    void init(hkMemoryAllocator * allocator, void (*output)(char const *, void *), void * userData);
    void quit();
    void advanceFrame();
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void * bufAlloc(int & count, int elemSize);
    virtual void bufFree(void * p, int count, int elemSize);
    virtual void * bufRealloc(void * p, int oldCount, int & newCount, int elemSize);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual int getAllocatedSize(void const * p, int numBytes);

private:
    hkCriticalSection m_lock;
    hkMemoryAllocator * m_allocator;
    hkStackTracer::CallTree m_callTree;
    hkStackTracer * m_tracer;
    hkMapBase<void *, AllocInfo, hkMapOperations<void *> > m_allocs;
    hkMapBase<int, int, hkMapOperations<int> > m_traces;
    void (*m_output)(char const *, void *);
    void * m_userData;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTEMPDETECTALLOCATOR_H__

