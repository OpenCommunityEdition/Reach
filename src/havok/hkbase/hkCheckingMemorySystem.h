#pragma once
#ifndef __HKCHECKINGMEMORYSYSTEM_H__
#define __HKCHECKINGMEMORYSYSTEM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemorySystem.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkStackTracer.h"
#include "havok/hkbase/hkPaddedAllocator.h"
#include "havok/hkbase/hkDelayedFreeAllocator.h"
#include "havok/hkbase/hkWin32CriticalSection.h"

class hkCheckingMemorySystem : public hkMemorySystem
{
public:
    enum RuleBits { SAME_THREAD = 1 };
    enum CheckBits { CHECK_LEAKS = 2, CHECK_TRACE = 4, CHECK_PADDING = 8, CHECK_DELAYED_FREE = 16 };

    struct AllocInfo
    {
        unsigned __int64 threadId;
        void const * tag;
        char const * name;
        int traceId;
        int size;
        int locks;
    };

    struct AllocationContext
    {
        unsigned __int64 threadId;
        char const * name;
        hkFlags<RuleBits, int> rules;
    };

    struct AllocatorForwarder : public hkMemoryAllocator
    {
        static void * operator new(unsigned int, void * p) { return p; }
        // The memory system releases the forwarder's storage after destruction.
        static void operator delete(void *) {}
        AllocatorForwarder() : m_system(HK_NULL) {}
        virtual void * blockAlloc(int numBytes);
        virtual void blockFree(void * p, int numBytes);
        virtual void * bufAlloc(int & count, int elemSize);
        virtual void bufFree(void * p, int count, int elemSize);
        virtual void * bufRealloc(void * p, int oldCount, int & newCount, int elemSize);
        virtual void getMemoryStatistics(MemoryStatistics & stats);
        virtual int getAllocatedSize(void const * p, int numBytes);
        virtual void resetPeakMemoryStatistics();

        hkCheckingMemorySystem * m_system;
        AllocationContext m_context;
    };

    typedef hkMapBase<hkUlong, AllocInfo, hkMapOperations<hkUlong> > AllocMap;
    struct Dynamic
    {
        static void * operator new(unsigned int, void * p) { return p; }
        // The debug allocator owns the backing storage.
        static void operator delete(void *) {}
        explicit Dynamic(hkMemoryAllocator *) : m_inUse(0), m_peakInUse(0) {}
        void quit(hkMemoryAllocator * allocator) { m_allocs.clearAndDeallocate(*allocator); }

        AllocMap m_allocs;
        unsigned int m_inUse;
        unsigned int m_peakInUse;
    };

    hkCheckingMemorySystem();
    // Bootstrap memory systems use externally owned storage.
    static void * operator new(unsigned int, void * p) { return p; }
    static void operator delete(void *) {}
    void init(hkMemoryAllocator * allocator, void (*output)(char const *, void *), void * userData);
    hkBool isInit();
    void quit();
    void * checkedAlloc(int buffer, AllocationContext const & context, int numBytes);
    void checkedFree(int buffer, AllocationContext const & context, void * p, int numBytes);
    int isOk() const;
    virtual hkResult getMemorySnapshot(hkDebugMemorySnapshot & snapshot);
    virtual void const * debugFindBaseAddress(void const * pquery, int nbytes);
    void debugLockBlock(void const * p);
    void debugUnlockBlock(void const * p);
    virtual void debugTagAddress(void const * p, void const * tag);
    virtual hkMemoryRouter * mainInit(FrameInfo const & info, Flags flags);
    virtual void mainQuit(Flags flags);
    virtual void threadInit(hkMemoryRouter & router, char const * name, Flags flags);
    virtual void threadQuit(hkMemoryRouter & router, Flags flags);
    virtual void printStatistics(hkOstream & stream);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual void advanceFrame();
    virtual hkResult walkMemory(MemoryWalkCallback callback, void * userData);

protected:
    void danger(char const * message, void const * p, AllocInfo const & info) const;
    AllocatorForwarder * newAllocator(char const * name, unsigned __int64 threadId, int rules);
    void deleteAllocators(unsigned __int64 threadId);
    void deleteAllocator(hkMemoryAllocator * allocator);

    hkStackTracer * m_tracer;
    hkStackTracer::CallTree m_callTree;
    mutable hkCriticalSection m_lock;
    hkMemoryAllocator * m_allocator;
    hkPaddedAllocator m_padded;
    hkDelayedFreeAllocator m_delayed;
    hkMemoryAllocator * m_debug;
    hkArrayBase<AllocatorForwarder *> m_allocators;
    hkFlags<CheckBits, int> m_checks;
    Dynamic * m_dynamic;
    void (*m_output)(char const *, void *);
    void * m_userData;
    FrameInfo m_frameInfo;
    int m_stackSize;
    hkMemoryRouter m_mainRouter;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCHECKINGMEMORYSYSTEM_H__

