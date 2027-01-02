#pragma once
#ifndef __HKFREELISTMEMORYSYSTEM_H__
#define __HKFREELISTMEMORYSYSTEM_H__

/* ---------- headers */

#include "havok/hkbase/hkMemorySystem.h"
#include "havok/hkbase/hkSystemMemoryBlockServer.h"
#include "havok/hkbase/hkFreeListAllocator.h"
#include "havok/hkbase/hkLeakDetectAllocator.h"
#include "havok/hkbase/hkSolverAllocator.h"
#include "havok/hkbase/hkThreadMemory.h"

/* ---------- constants */

/* ---------- definitions */

class hkFreeListMemorySystem : public hkMemorySystem
{
public:
    enum { THREAD_MAX = 32 };

    struct ThreadData
    {
        ThreadData();
        ~ThreadData();

        __declspec(align(8)) hkThreadMemory m_heap;
        hkMemoryRouter * m_memoryRouter;
        char const * m_name;
        hkBool m_inUse;
        unsigned int m_stackSize;
        hkStackMemory * m_stack;
    };

    hkFreeListMemorySystem();
    virtual ~hkFreeListMemorySystem();
    void setAllocator(hkMemoryAllocator * allocator);
    virtual hkMemoryRouter * mainInit(FrameInfo const & info, Flags flags);
    virtual void mainQuit(Flags flags);
    virtual void threadInit(hkMemoryRouter & router, char const * name, Flags flags);
    virtual void threadQuit(hkMemoryRouter & router, Flags flags);
    virtual void printStatistics(hkOstream & stream);
    virtual hkResult walkMemory(MemoryWalkCallback callback, void * userData);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual hkResult getMemorySnapshot(hkDebugMemorySnapshot & snapshot);

protected:
    hkMemoryAllocator * m_systemAllocator;
    hkSystemMemoryBlockServer m_blockServer;
    hkFreeListAllocator m_freeListAllocator;
    hkLeakDetectAllocator m_leakDetectAllocator;
    FrameInfo m_frameInfo;
    hkMemoryAllocator * m_allocator;
    hkMemoryRouter m_mainRouter;
    hkSolverAllocator m_solver;
    ThreadData m_threadData[THREAD_MAX];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKFREELISTMEMORYSYSTEM_H__

