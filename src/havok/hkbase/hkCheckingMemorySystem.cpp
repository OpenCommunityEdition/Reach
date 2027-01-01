#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkWin32Thread.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkCheckingMemorySystem.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkDebugMemorySnapshot.h"

template class hkMapBase<hkUlong, hkCheckingMemorySystem::AllocInfo, hkMapOperations<hkUlong> >;
template class hkMap<hkUlong, hkCheckingMemorySystem::AllocInfo>;

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Memory\\System\\Checking\\hkCheckingMemorySystem.cpp"

void * hkCheckingMemorySystem::AllocatorForwarder::blockAlloc(int numBytes)
{
    return m_system->checkedAlloc(0, m_context, numBytes);
}

void hkCheckingMemorySystem::AllocatorForwarder::blockFree(void * p, int numBytes)
{
    if (p)
        m_system->checkedFree(0, m_context, p, numBytes);
    else
    {
#line 30
        HK_ASSERT(0x2c2527ed, numBytes == 0);
    }
}

void * hkCheckingMemorySystem::AllocatorForwarder::bufAlloc(int & count, int elemSize)
{
    return m_system->checkedAlloc(1, m_context, count * elemSize);
}

void hkCheckingMemorySystem::AllocatorForwarder::bufFree(void * p, int count, int elemSize)
{
    m_system->checkedFree(1, m_context, p, count * elemSize);
}

void * hkCheckingMemorySystem::AllocatorForwarder::bufRealloc(void * p, int oldCount, int & newCount, int elemSize)
{
    void * result = m_system->checkedAlloc(1, m_context, newCount * elemSize);
    hkMemUtil::memCpy(result, p, hkMath::min2(newCount, oldCount) * elemSize);
    m_system->checkedFree(1, m_context, p, oldCount * elemSize);
    return result;
}

void hkCheckingMemorySystem::AllocatorForwarder::getMemoryStatistics(MemoryStatistics & stats)
{
    stats.m_available = 0;
    stats.m_inUse = m_system->m_dynamic->m_inUse;
    stats.m_allocated = stats.m_inUse;
    stats.m_peakInUse = m_system->m_dynamic->m_peakInUse;
}

int hkCheckingMemorySystem::AllocatorForwarder::getAllocatedSize(void const *, int numBytes)
{
    return numBytes;
}

void hkCheckingMemorySystem::AllocatorForwarder::resetPeakMemoryStatistics()
{
    m_system->m_dynamic->m_peakInUse = m_system->m_dynamic->m_inUse;
}

hkCheckingMemorySystem::hkCheckingMemorySystem()
    : m_tracer(HK_NULL), m_checks(CHECK_LEAKS | CHECK_TRACE | CHECK_PADDING | CHECK_DELAYED_FREE),
      m_dynamic(HK_NULL), m_output(HK_NULL), m_userData(HK_NULL)
{
    m_stackSize = 0;
}

void hkCheckingMemorySystem::init(hkMemoryAllocator * allocator, void (*output)(char const *, void *), void * userData)
{
    if (!&hkStackTracer::getInstance())
        hkStackTracer::replaceInstance(hkStackTracer::create());
    m_tracer = &hkStackTracer::getInstance();
    m_tracer->addReferenceLockUnchecked();
    m_dynamic = new (allocator->blockAlloc(sizeof(Dynamic))) Dynamic(allocator);
    m_output = output;
    m_userData = userData;
    m_debug = allocator;
    if (m_checks.get(CHECK_DELAYED_FREE))
    {
        m_delayed.init(allocator, HK_NULL);
        allocator = &m_delayed;
    }
    if (m_checks.get(CHECK_PADDING))
    {
        m_padded.init(allocator, HK_NULL);
        allocator = &m_padded;
    }
    if (m_checks.get(CHECK_TRACE))
        m_callTree.init(m_debug);
    m_allocator = allocator;
}

hkBool hkCheckingMemorySystem::isInit()
{
    return m_dynamic != HK_NULL;
}

void hkCheckingMemorySystem::danger(char const * message, void const * p, AllocInfo const & info) const
{
    hkCriticalSectionLock lock(&m_lock);
    char buffer[256];
    hkString::snprintf(buffer, sizeof(buffer), "\nAddress=0x%p size=%i tag='%s' thread=%i\n", p, info.size, info.name, info.threadId);
    m_output(message, m_userData);
    m_output(buffer, m_userData);
    hkUlong trace[32];
    int numFrames = m_callTree.getCallStack(info.traceId, trace, 32);
    m_tracer->dumpStackTrace(trace, numFrames, m_output, m_userData);
    m_output("-------------------------------------------------------------------\n\n", m_userData);
}

void hkCheckingMemorySystem::quit()
{
    hkCriticalSectionLock lock(&m_lock);
    if (m_allocators.getSize())
    {
        m_output("A thread did not clean up its allocators.\n", m_userData);
        __debugbreak();
    }
    if (m_dynamic->m_allocs.getSize())
    {
        m_output("**************************************************************\n"
                 "* BEGIN MEMORY LEAK REPORT                                   *\n"
                 "**************************************************************\n", m_userData);
        AllocMap::Iterator it;
        for (it = m_dynamic->m_allocs.getIterator(); m_dynamic->m_allocs.isValid(it); it = m_dynamic->m_allocs.getNext(it))
            danger("Memory Leaked:\n", reinterpret_cast<void *>(m_dynamic->m_allocs.getKey(it)), m_dynamic->m_allocs.getValue(it));
        char buffer[256];
        hkString::snprintf(buffer, sizeof(buffer), "\n%i leaks found\n", m_dynamic->m_allocs.getSize());
        m_output(buffer, m_userData);
        m_output("**************************************************************\n"
                 "* END MEMORY LEAK REPORT                                     *\n"
                 "**************************************************************\n", m_userData);
    }
    else
    {
        m_output("**************************************************************\n"
                 "* NO HAVOK MEMORY LEAKS FOUND                                *\n"
                 "**************************************************************\n", m_userData);
    }
    m_dynamic->quit(m_debug);
    m_dynamic->~Dynamic();
    m_debug->blockFree(m_dynamic, sizeof(Dynamic));
    m_dynamic = HK_NULL;
    if (m_checks.get(CHECK_TRACE))
        m_callTree.quit();
    m_padded.quit();
    m_delayed.quit();
    m_allocators._clearAndDeallocate(*m_debug);
    m_tracer->removeReferenceLockUnchecked();
    m_tracer = HK_NULL;
}

hkCheckingMemorySystem::AllocatorForwarder * hkCheckingMemorySystem::newAllocator(char const * name, unsigned __int64 threadId, int rules)
{
    hkCriticalSectionLock lock(&m_lock);
    AllocatorForwarder * p = new (m_allocator->blockAlloc(sizeof(AllocatorForwarder))) AllocatorForwarder;
    p->m_system = this;
    p->m_context.name = name;
    p->m_context.threadId = threadId;
    p->m_context.rules = rules;
    m_allocators._pushBack(*m_debug, p);
    return p;
}

void hkCheckingMemorySystem::deleteAllocators(unsigned __int64 threadId)
{
    hkCriticalSectionLock lock(&m_lock);
    for (int i = m_allocators.getSize() - 1; i >= 0; --i)
    {
        if (m_allocators[i]->m_context.threadId == threadId)
        {
            m_allocators[i]->~AllocatorForwarder();
            m_allocator->blockFree(m_allocators[i], sizeof(AllocatorForwarder));
            m_allocators.removeAt(i);
        }
    }
}

void hkCheckingMemorySystem::deleteAllocator(hkMemoryAllocator * allocator)
{
    for (int i = 0; i < m_allocators.getSize(); ++i)
    {
        if (m_allocators[i] == allocator)
        {
            m_allocators[i]->~AllocatorForwarder();
            m_allocator->blockFree(m_allocators[i], sizeof(AllocatorForwarder));
            m_allocators.removeAt(i);
            return;
        }
    }
    __debugbreak();
}

void * hkCheckingMemorySystem::checkedAlloc(int, AllocationContext const & context, int numBytes)
{
    hkCriticalSectionLock lock(&m_lock);
    void * p = m_allocator->blockAlloc(numBytes);
    AllocInfo info;
    info.threadId = context.threadId;
    info.name = context.name;
    info.size = numBytes;
    info.locks = 0;
    info.tag = HK_NULL;
    if (m_checks.get(CHECK_TRACE))
    {
        hkUlong trace[32];
        int depth = m_tracer->getStackTrace(trace, 32);
        info.traceId = m_callTree.insertCallStack(trace, depth);
    }
    else
        info.traceId = 0;
    m_dynamic->m_allocs.insert(*m_debug, reinterpret_cast<hkUlong>(p), info);
    m_dynamic->m_inUse += numBytes;
    m_dynamic->m_peakInUse = hkMath::max2(m_dynamic->m_inUse, m_dynamic->m_peakInUse);
    return p;
}

void hkCheckingMemorySystem::checkedFree(int, AllocationContext const & context, void * p, int numBytes)
{
    hkCriticalSectionLock lock(&m_lock);
    if (p && !numBytes)
    {
        m_output("Given zero bytes to free with an nonnull address\n", m_userData);
        __debugbreak();
        return;
    }
    else if (!p && numBytes)
    {
        m_output("Given nonzero bytes to free with an null address\n", m_userData);
        __debugbreak();
        return;
    }
    else if (!p && !numBytes)
        return;

    AllocMap::Iterator it = m_dynamic->m_allocs.findKey(reinterpret_cast<hkUlong>(p));
    if (m_dynamic->m_allocs.isValid(it) == false)
    {
        m_output("Freeing block not from this allocator", m_userData);
        __debugbreak();
    }
    AllocInfo info = m_dynamic->m_allocs.getValue(it);
    if (info.size != numBytes)
    {
        danger("Freeing block of incorrect size", p, info);
        __debugbreak();
    }
    if (info.name != context.name)
    {
        danger("Freeing block with different tag", p, info);
        __debugbreak();
    }
    if (context.rules.get(SAME_THREAD) && info.threadId != context.threadId)
    {
        danger("Freeing block from a different thread", p, info);
        __debugbreak();
    }
    if (info.locks)
    {
        danger("Freeing locked block", p, info);
        __debugbreak();
    }
    m_dynamic->m_allocs.remove(it);
    m_dynamic->m_inUse -= info.size;
    m_allocator->blockFree(p, numBytes);
}

int hkCheckingMemorySystem::isOk() const
{
    hkCriticalSectionLock lock(&m_lock);
    int result = 1;
    if (m_checks.get(CHECK_PADDING))
    {
        for (AllocMap::Iterator it = m_dynamic->m_allocs.getIterator(); m_dynamic->m_allocs.isValid(it); it = m_dynamic->m_allocs.getNext(it))
        {
            void * p = reinterpret_cast<void *>(m_dynamic->m_allocs.getKey(it));
            AllocInfo info = m_dynamic->m_allocs.getValue(it);
            if (!m_padded.isOk(p, info.size))
            {
                danger("Damaged block:\n", p, info);
                result = 0;
            }
        }
    }
    // The delayed-free check reports damage internally and preserves the padding result.
    if (m_checks.get(CHECK_DELAYED_FREE) && !m_delayed.isOk())
        return result;
    return result;
}

hkResult hkCheckingMemorySystem::getMemorySnapshot(hkDebugMemorySnapshot & snapshot)
{
    hkCriticalSectionLock lock(&m_lock);
    snapshot.reset();
    AllocMap & active = m_dynamic->m_allocs;
    int total = active.getSize();
    if (!total)
        return HK_SUCCESS;

    snapshot.m_numPointers = total;
    snapshot.m_info = hkMemDebugBlockAlloc<hkDebugMemorySnapshot::PointerInfo>(total);
    hkMemUtil::memSet(snapshot.m_info, 0, total * sizeof(hkDebugMemorySnapshot::PointerInfo));
    snapshot.m_pointers = hkMemDebugBlockAlloc<void *>(total);

    hkDebugMemorySnapshot::PointerInfo * outInfo = snapshot.m_info;
    void ** outPointers = snapshot.m_pointers;
    for (AllocMap::Iterator it = active.getIterator(); active.isValid(it); it = active.getNext(it))
    {
        AllocInfo info = active.getValue(it);
        *outPointers = reinterpret_cast<void *>(active.getKey(it));
        const int traceSize = 16;
        hkUlong trace[traceSize];
        int numFrames = m_callTree.getCallStack(info.traceId, trace, traceSize);
        outInfo->m_numStackTrace = numFrames;
        hkString::memCpy(outInfo->m_stackTrace, trace, numFrames * sizeof(hkUlong));
        outInfo->m_size = info.size;
        ++outInfo;
        ++outPointers;
    }
#line 393
    HK_ASSERT2(0xdafec31b, outInfo == ( snapshot.m_info + snapshot.m_numPointers ), "Allocated the wrong number of pointer info records.");
    return HK_SUCCESS;
}

void const * hkCheckingMemorySystem::debugFindBaseAddress(void const * pquery, int nbytes)
{
    hkCriticalSectionLock lock(&m_lock);
    AllocMap & active = m_dynamic->m_allocs;
    {
        AllocMap::Iterator it = active.findKey(reinterpret_cast<hkUlong>(pquery));
        if (active.isValid(it))
        {
            AllocInfo info = active.getValue(it);
#line 408
            HK_ASSERT2(0xf0457ef5, nbytes <= info.size, "Invalid Block");
            return pquery;
        }
    }
    {
        void * p = reinterpret_cast<void *>((reinterpret_cast<hkUlong>(pquery) + 15) & ~15);
        for (int i = 0; i < 50; ++i)
        {
            p = hkAddByteOffset(p, -16);
            AllocMap::Iterator it = active.findKey(reinterpret_cast<hkUlong>(p));
            if (active.isValid(it))
            {
                AllocInfo info = active.getValue(it);
#line 424
                HK_ASSERT2(0xf0457ef5, hkAddByteOffsetConst(pquery, nbytes) <= hkAddByteOffsetConst(p, info.size), "Invalid Block");
                return p;
            }
        }
    }
    for (AllocMap::Iterator it = active.getIterator(); active.isValid(it); it = active.getNext(it))
    {
        void const * p = reinterpret_cast<void const *>(active.getKey(it));
        if (p <= pquery)
        {
            AllocInfo info = active.getValue(it);
            if (hkAddByteOffsetConst(pquery, nbytes) <= hkAddByteOffsetConst(p, info.size))
                return p;
        }
    }
#line 448
    HK_ASSERT2(0xaf543fe2, false, "Invalid memory block.");
    return HK_NULL;
}

void hkCheckingMemorySystem::debugLockBlock(void const * p)
{
    hkCriticalSectionLock lock(&m_lock);
    AllocMap & active = m_dynamic->m_allocs;
    AllocMap::Iterator it = active.findKey(reinterpret_cast<hkUlong>(p));
#line 458
    HK_ASSERT(0x5f7f696b, active.isValid(it));
    AllocInfo info = active.getValue(it);
    ++info.locks;
    active.setValue(it, info);
}

void hkCheckingMemorySystem::debugUnlockBlock(void const * p)
{
    hkCriticalSectionLock lock(&m_lock);
    AllocMap & active = m_dynamic->m_allocs;
    AllocMap::Iterator it = active.findKey(reinterpret_cast<hkUlong>(p));
#line 470
    HK_ASSERT(0x5f7f696b, active.isValid(it));
    AllocInfo info = active.getValue(it);
    HK_ASSERT(0x52186a8f, info.locks > 0);
    --info.locks;
    active.setValue(it, info);
}

void hkCheckingMemorySystem::debugTagAddress(void const * p, void const * tag)
{
    AllocMap & active = m_dynamic->m_allocs;
    AllocMap::Iterator it = active.findKey(reinterpret_cast<hkUlong>(p));
#line 481
    HK_ASSERT(0x5f7f696b, active.isValid(it));
    AllocInfo info = active.getValue(it);
    info.tag = tag;
    active.setValue(it, info);
}

hkMemoryRouter * hkCheckingMemorySystem::mainInit(FrameInfo const & info, Flags flags)
{
    m_frameInfo = info;
    if (flags.get(FLAG_PERSISTENT))
        threadInit(m_mainRouter, "main", flags);
    // Thread setup owns temporary allocators. The main router only queries this flag.
    flags.get(FLAG_TEMPORARY);
    return &m_mainRouter;
}

void hkCheckingMemorySystem::mainQuit(Flags flags)
{
    // Thread setup owns temporary allocators. The main router only queries this flag.
    flags.get(FLAG_TEMPORARY);
    if (flags.get(FLAG_PERSISTENT))
    {
        threadQuit(m_mainRouter, flags);
        quit();
    }
}

void hkCheckingMemorySystem::threadInit(hkMemoryRouter & router, char const *, Flags flags)
{
    hkCriticalSectionLock lock(&m_lock);
    unsigned __int64 threadId = hkThread::getMyThreadId();
    if (flags.get(FLAG_PERSISTENT))
    {
        AllocatorForwarder * heap = newAllocator("PersistAndGlobal", threadId, 0);
        router.setTemp(HK_NULL);
        router.setHeap(heap);
        router.setDebug(m_debug);
        router.setGlobal(heap);
        router.setSolver(HK_NULL);
    }
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = m_frameInfo.m_stackSize;
        if (size)
        {
            void * buffer = m_allocator->blockAlloc(size);
            router.stack().initMemory(buffer, size);
            router.setUserData(reinterpret_cast<void *>(size));
            m_stackSize += m_allocator->getAllocatedSize(buffer, size);
        }
        router.setTemp(newAllocator("Temp", threadId, SAME_THREAD));
        router.setSolver(newAllocator("Solver", threadId, 0));
    }
}

void hkCheckingMemorySystem::threadQuit(hkMemoryRouter & router, Flags flags)
{
    hkCriticalSectionLock lock(&m_lock);
    unsigned __int64 threadId = hkThread::getMyThreadId();
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = reinterpret_cast<int>(router.getUserData());
        if (size)
        {
#line 564
            HK_ASSERT(0x7cbc9d47, router.stack().getStackStart() == router.stack().getStackNext());
            m_stackSize -= m_allocator->getAllocatedSize(router.stack().getStackStart(), size);
            m_allocator->blockFree(const_cast<void *>(router.stack().getStackStart()), size);
            router.stack().initMemory(HK_NULL, 0);
            router.setUserData(HK_NULL);
        }
        deleteAllocator(&router.temp());
        router.setTemp(HK_NULL);
        deleteAllocator(&router.solver());
        router.setSolver(HK_NULL);
    }
    if (flags.get(FLAG_PERSISTENT))
    {
        deleteAllocators(threadId);
        hkMemUtil::memSet(&router, 0, sizeof(router));
    }
}

void hkCheckingMemorySystem::printStatistics(hkOstream & stream)
{
    stream << "hkCheckingMemorySystem memory overview:\n";
    stream << "=======================================\n\n";
    _PrintStatisticsInput input;
    input.m_stackSize = m_stackSize;
    input.m_heap = &m_mainRouter.heap();
    _printStatistics(stream, input);
}

void hkCheckingMemorySystem::getMemoryStatistics(MemoryStatistics & stats)
{
    stats.m_allocated = 0;
    stats.m_available = 0;
    stats.m_inUse = 0;
}

void hkCheckingMemorySystem::advanceFrame()
{
    hkCriticalSectionLock lock(&m_lock);
    AllocMap & active = m_dynamic->m_allocs;
    for (AllocMap::Iterator it = active.getIterator(); active.isValid(it); it = active.getNext(it))
    {
        AllocInfo info = active.getValue(it);
        if (hkString::strCmp(info.name, "Temp") == 0)
        {
            danger("A temp allocation lived past a frame advance", reinterpret_cast<void *>(active.getKey(it)), info);
#line 616
            HK_ASSERT2(0x75a8f8dd, false, "A temp allocation lived past a frame advance, see console");
        }
    }
}

hkResult hkCheckingMemorySystem::walkMemory(MemoryWalkCallback, void *)
{
    // This allocator has no block enumeration support.
    return HK_FAILURE;
}
