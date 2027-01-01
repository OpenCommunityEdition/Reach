#pragma once
#ifndef __HKLEAKDETECTALLOCATOR_H__
#define __HKLEAKDETECTALLOCATOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkStackTracer.h"
#include "havok/hkbase/hkWin32CriticalSection.h"

class hkDebugMemorySnapshot;

class hkLeakDetectAllocator : public hkMemoryAllocator
{
public:
    struct AllocInfo
    {
        int m_traceId;
        int m_size;
        hkBool m_isBuffer;
    };
    typedef hkMapBase<hkUlong, AllocInfo, hkMapOperations<hkUlong> > AllocMap;
    struct Dynamic
    {
        static void * operator new(unsigned int, void * p) { return p; }
        // The owning debug allocator releases this storage after destruction.
        static void operator delete(void *) {}
        explicit Dynamic(hkMemoryAllocator *) {}
        void quit(hkMemoryAllocator * allocator) { m_allocs.clearAndDeallocate(*allocator); }

        AllocMap m_allocs;
    };

    void init(hkMemoryAllocator * allocator, hkMemoryAllocator * debug, void (*output)(char const *, void *), void * userData);
    void quit();
    hkResult getMemorySnapshot(hkDebugMemorySnapshot & snapshot);
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void * bufAlloc(int & count, int elemSize);
    virtual void bufFree(void * p, int count, int elemSize);
    virtual void * bufRealloc(void * p, int oldCount, int & newCount, int elemSize);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual int getAllocatedSize(void const * p, int numBytes);

protected:
    void * checkedAlloc(int buffer, int numBytes);
    void checkedFree(int buffer, void * p, int numBytes);
    void danger(char const * message, void const * p, AllocInfo const & info) const;
    hkStackTracer * m_tracer;
    hkStackTracer::CallTree m_callTree;
    hkCriticalSection m_lock;
    hkMemoryAllocator * m_allocator;
    hkMemoryAllocator * m_debug;
    void (*m_output)(char const *, void *);
    void * m_userData;
    Dynamic * m_dynamic;
    unsigned int m_inUse;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKLEAKDETECTALLOCATOR_H__

