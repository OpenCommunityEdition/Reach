/* ---------- headers */

#include "havok\hkbase\hkOptimizerMemorySystem.h"

#include "havok\hkbase\hkMemUtil.h"

#include "havok/hkbase/hkMapInline.h"

template class hkMapBase<hkUlong, hkTempDetectAllocator::AllocInfo, hkMapOperations<hkUlong> >;
template class hkMap<hkUlong, hkTempDetectAllocator::AllocInfo>;

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Memory\\System\\Optimizer\\hkOptimizerMemorySystem.cpp"

hkOptimizerMemorySystem::hkOptimizerMemorySystem() : m_allocator(HK_NULL)
{
}

void hkOptimizerMemorySystem::init(hkMemoryAllocator * allocator, void (*output)(char const *, void *), void * userData)
{
    m_output = output;
    m_userData = userData;
    m_allocator = allocator;
    m_temp.init(allocator, output, userData);
}

hkMemoryRouter * hkOptimizerMemorySystem::mainInit(FrameInfo const & info, Flags flags)
{
    m_frameInfo = info;
    m_temp.init(m_allocator, m_output, m_userData);
    if (flags.get(FLAG_PERSISTENT))
        threadInit(m_mainRouter, "main", flags);
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = m_frameInfo.m_solverBufferSize;
        if (size)
        {
            void * buffer = m_allocator->blockAlloc(size);
            m_solver.setBuffer(buffer, size);
        }
    }
    return &m_mainRouter;
}

void hkOptimizerMemorySystem::mainQuit(Flags flags)
{
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = m_solver.getBufferSize();
        if (size)
        {
            m_allocator->blockFree(m_solver.m_buffer, size);
            m_solver.setBuffer(0, 0);
        }
    }
    if (flags.get(FLAG_PERSISTENT))
    {
        threadQuit(m_mainRouter, flags);
        m_temp.quit();
    }
}

void hkOptimizerMemorySystem::threadInit(hkMemoryRouter & router, char const *, Flags flags)
{
    if (flags.get(FLAG_PERSISTENT))
    {
        router.setTemp(0);
        router.setHeap(&m_temp);
        router.setDebug(m_allocator);
        router.setGlobal(m_allocator);
        router.setSolver(0);
    }
    if (flags.get(FLAG_TEMPORARY))
    {
#line 72
        HK_ASSERT(0x52555219, &router.heap());
        int size = m_frameInfo.m_stackSize;
        void * buffer = m_allocator->blockAlloc(size);
        router.stack().initMemory(buffer, size);
        router.setUserData(reinterpret_cast<void *>(size));
        router.setTemp(m_allocator);
        router.setSolver(&m_solver);
    }
}

void hkOptimizerMemorySystem::threadQuit(hkMemoryRouter & router, Flags flags)
{
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = reinterpret_cast<int>(router.getUserData());
        if (size)
        {
#line 88
            HK_ASSERT(0x7cbc9d47, router.stack().getStackStart() == router.stack().getStackNext());
            m_allocator->blockFree(const_cast<void *>(router.stack().getStackStart()), size);
            router.stack().initMemory(0, 0);
            router.setUserData(0);
        }
        router.setTemp(0);
        router.setSolver(0);
    }
    if (flags.get(FLAG_PERSISTENT))
        hkMemUtil::memSet(&router, 0, sizeof(router));
}

void hkOptimizerMemorySystem::printStatistics(hkOstream & stream)
{
    hkMemoryAllocator::MemoryStatistics stats;
    m_allocator->getMemoryStatistics(stats);
    stream.printf("%i in use, %i available, %i peak", stats.m_inUse, stats.m_available, stats.m_peakInUse);
}

void hkOptimizerMemorySystem::advanceFrame()
{
    m_temp.advanceFrame();
}

hkResult hkOptimizerMemorySystem::walkMemory(MemoryWalkCallback, void *)
{
    // This allocator has no block enumeration support.
    return HK_FAILURE;
}

