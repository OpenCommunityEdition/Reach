#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkbase\hkFreeListMemorySystem.h"

#include "havok\hkbase\hkArrayInline.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMemUtil.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Memory\\System\\FreeList\\hkFreeListMemorySystem.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

hkFreeListAllocator * s_freeListMemory = HK_NULL;

/* ---------- public code */

hkFreeListMemorySystem::hkFreeListMemorySystem()
    : m_systemAllocator(HK_NULL)
    , m_blockServer(m_systemAllocator, 0)
    , m_freeListAllocator(&m_blockServer)
{
    s_freeListMemory = &m_freeListAllocator;
    m_allocator = &m_freeListAllocator;
}

hkFreeListMemorySystem::~hkFreeListMemorySystem()
{
    s_freeListMemory = HK_NULL;
}

hkMemoryRouter * hkFreeListMemorySystem::mainInit(FrameInfo const & info, Flags flags)
{
    m_frameInfo = info;
    if (flags.get(FLAG_PERSISTENT))
    {
        threadInit(m_mainRouter, "main", flags);
    }
    if (flags.get(FLAG_TEMPORARY))
    {
        if (!(m_solver.m_buffer == HK_NULL))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "m_solverAllocator.m_bufferStart == HK_NULL" << "\n";
            ostr << "stack already initialized";
#line 70
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x70b97484, buf, __FILE_HAVOK__, __LINE__))
            {
                __debugbreak();
            }
        }
        if (info.m_solverBufferSize != 0)
        {
            m_solver.setBuffer(m_systemAllocator->blockAlloc(info.m_solverBufferSize), info.m_solverBufferSize);
        }
    }
    return &m_mainRouter;
}

void hkFreeListMemorySystem::mainQuit(Flags flags)
{
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = m_solver.getBufferSize();
        if (size != 0)
        {
            m_systemAllocator->blockFree(m_solver.m_buffer, m_solver.getBufferSize());
            m_solver.setBuffer(HK_NULL, 0);
        }
    }
    if (flags.get(FLAG_PERSISTENT))
    {
        threadQuit(m_mainRouter, flags);
        m_freeListAllocator.garbageCollect();
    }
    m_systemAllocator = HK_NULL;
}

void hkFreeListMemorySystem::threadInit(hkMemoryRouter & router, char const * name, Flags flags)
{
    if (flags.get(FLAG_PERSISTENT))
    {
        int threadIndex = 0;
        for (; threadIndex < THREAD_MAX; ++threadIndex)
        {
            if (!m_threadData[threadIndex].m_inUse)
            {
                m_threadData[threadIndex].m_inUse = true;
                break;
            }
        }
#line 117
        HK_ASSERT(0xf03454fe, threadIndex < THREAD_MAX);
        ThreadData * data = &m_threadData[threadIndex];
        data->m_name = name;
        data->m_heap.setMemory(m_allocator, 8);
        router.setTemp(HK_NULL);
        hkMemoryAllocator * threadMemory = &data->m_heap;
        router.setHeap(threadMemory);
        router.setGlobal(m_allocator);
        router.setDebug(m_systemAllocator);
        router.setSolver(HK_NULL);
        router.setUserData(reinterpret_cast<void *>(threadIndex));
        router.stack().initMemory(HK_NULL, 0);
    }
    if (flags.get(FLAG_TEMPORARY))
    {
        int threadIndex = reinterpret_cast<int>(router.getUserData());
        ThreadData * data = &m_threadData[threadIndex];
        int numBytes = m_frameInfo.m_stackSize;
        if (numBytes != 0)
        {
            void * stackMem = m_freeListAllocator.blockAlloc(numBytes);
            router.stack().initMemory(stackMem, numBytes);
            data->m_stackSize = numBytes;
            data->m_stack = &router.stack();
        }
        hkMemoryAllocator * threadMemory = &data->m_heap;
        router.setTemp(threadMemory);
        router.setSolver(&m_solver);
    }
}

void hkFreeListMemorySystem::threadQuit(hkMemoryRouter & router, Flags flags)
{
    int threadIndex = reinterpret_cast<int>(router.getUserData());
    ThreadData * data = &m_threadData[threadIndex];
    if (flags.get(FLAG_TEMPORARY))
    {
        if (data->m_stackSize != 0)
        {
            hkStackMemory & stack = router.stack();
#line 185
            HK_ASSERT(0x5f9cc50a, stack.getStackStart() == stack.getStackNext());
            int numBytes = hkGetByteOffsetInt(stack.getStackStart(), stack.getStackEnd());
            if (numBytes != 0)
            {
                m_freeListAllocator.blockFree(const_cast<void *>(stack.getStackStart()), numBytes);
                stack.initMemory(HK_NULL, 0);
            }
        }
        data->m_heap.releaseCachedMemory();
        router.setTemp(HK_NULL);
        router.setSolver(HK_NULL);
    }
    if (flags.get(FLAG_PERSISTENT))
    {
        data->m_heap.releaseCachedMemory();
        data->m_name = HK_NULL;
        data->m_inUse = false;
        hkMemUtil::memSet(&router, 0, sizeof(router));
    }
}

void hkFreeListMemorySystem::printStatistics(hkOstream & stream)
{
    stream << "hkFreeListMemorySystem memory overview:\n";
    stream << "=======================================\n\n";
    _PrintStatisticsInput input;
    input.m_softLimit = m_freeListAllocator.getMemorySoftLimit();
    input.m_heap = m_allocator;
    for (int i = 0; i < THREAD_MAX; ++i)
    {
        ThreadData * data = &m_threadData[i];
        if (data->m_inUse)
        {
            input.m_threads.pushBack(&data->m_heap);
            input.m_stacks.pushBack(data->m_stack);
            continue;
        }
    }
    _printStatistics(stream, input);
}

void hkFreeListMemorySystem::setAllocator(hkMemoryAllocator * allocator)
{
#line 235
    HK_ASSERT(0x62b32838, m_systemAllocator==HK_NULL);
    m_systemAllocator = allocator;
    m_blockServer.setAllocator(allocator);
}

hkResult hkFreeListMemorySystem::walkMemory(MemoryWalkCallback callback, void * userData)
{
    return m_freeListAllocator.walkMemory(callback, userData);
}

void hkFreeListMemorySystem::getMemoryStatistics(MemoryStatistics & stats)
{
    for (int i = 0; i < THREAD_MAX; ++i)
    {
        ThreadData * data = &m_threadData[i];
        if (data->m_inUse)
        {
            stats.m_inUse += data->m_heap.getCachedSizeUnchecked();
            stats.m_allocated += data->m_stackSize;
        }
    }
    stats.m_available = 0;
}

hkResult hkFreeListMemorySystem::getMemorySnapshot(hkDebugMemorySnapshot & snapshot)
{
    return HK_FAILURE;
}

hkFreeListMemorySystem::ThreadData::ThreadData()
    : m_name(HK_NULL)
    , m_inUse(false)
    , m_stackSize(0)
{
}

hkFreeListMemorySystem::ThreadData::~ThreadData()
{
}

int hkSolverAllocator::getBufferSize()
{
    return static_cast<int>(m_bufferEnd - m_buffer);
}

void * hkMemoryRouter::getUserData() const
{
    return m_userData;
}

void hkMemoryRouter::setUserData(void * data)
{
    m_userData = data;
}

int hkGetByteOffsetInt(void const * base, void const * p)
{
    return static_cast<int>(hkGetByteOffset(base, p));
}

void hkSystemMemoryBlockServer::setAllocator(hkMemoryAllocator * allocator)
{
    m_allocator = allocator;
}

/* ---------- private code */
