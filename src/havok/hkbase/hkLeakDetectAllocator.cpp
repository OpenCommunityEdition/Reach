#include "havok/hkbase/hkLeakDetectAllocator.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkDebugMemorySnapshot.h"

template class hkMapBase<hkUlong, hkLeakDetectAllocator::AllocInfo, hkMapOperations<hkUlong> >;
template class hkMap<hkUlong, hkLeakDetectAllocator::AllocInfo>;

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Memory\\Allocator\\Checking\\hkLeakDetectAllocator.cpp"

void hkLeakDetectAllocator::init(hkMemoryAllocator * allocator, hkMemoryAllocator * debug, void (*output)(char const *, void *), void * userData)
{
    m_allocator = allocator;
    m_debug = debug;
    m_output = output;
    m_userData = userData;
    m_inUse = 0;
    if (!&hkStackTracer::getInstance())
        hkStackTracer::replaceInstance(hkStackTracer::create());
    m_tracer = &hkStackTracer::getInstance();
    m_tracer->addReferenceLockUnchecked();
    m_dynamic = new (debug->blockAlloc(sizeof(Dynamic))) Dynamic(allocator);
    m_callTree.init(debug);
}

hkResult hkLeakDetectAllocator::getMemorySnapshot(hkDebugMemorySnapshot & snapshot)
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
    hkMemoryRouter & router = hkMemoryRouter::getInstance();
    unsigned int sumAllocatedMemory = 0;
    for (AllocMap::Iterator it = active.getIterator(); active.isValid(it); it = active.getNext(it))
    {
        AllocInfo info = active.getValue(it);
        *outPointers = reinterpret_cast<void *>(active.getKey(it));
        const int traceSize = 16;
        hkUlong trace[traceSize];
        int numFrames = m_callTree.getCallStack(info.m_traceId, trace, traceSize);
        outInfo->m_numStackTrace = numFrames;
        hkString::memCpy(outInfo->m_stackTrace, trace, numFrames * sizeof(hkUlong));
        outInfo->m_size = info.m_size;
        sumAllocatedMemory += router.heap().getAllocatedSize(*outPointers, info.m_size);
        ++outInfo;
        ++outPointers;
    }
#line 71
    HK_ASSERT2(0xf0434565, sumAllocatedMemory == m_inUse, "Your memory statistics got out of sync");
    HK_ASSERT2(0xdafec31b, outInfo == ( snapshot.m_info + snapshot.m_numPointers ), "Allocated the wrong number of pointer info records.");
    return HK_SUCCESS;
}

void hkLeakDetectAllocator::quit()
{
    if (m_dynamic->m_allocs.getSize())
    {
        m_output("**************************************************************\n"
                 "* Begin hkLeakDetectorAllocator                              *\n"
                 "**************************************************************\n", m_userData);
        AllocMap::Iterator it;
        for (it = m_dynamic->m_allocs.getIterator(); m_dynamic->m_allocs.isValid(it); it = m_dynamic->m_allocs.getNext(it))
            danger("Memory Leaked:\n", reinterpret_cast<void *>(m_dynamic->m_allocs.getKey(it)), m_dynamic->m_allocs.getValue(it));
        char buffer[256];
        hkString::snprintf(buffer, sizeof(buffer), "\n%i leaks found\n", m_dynamic->m_allocs.getSize());
        m_output(buffer, m_userData);
        m_output("**************************************************************\n"
                 "* End hkLeadDetectorAllocator                                *\n"
                 "**************************************************************\n", m_userData);
        __debugbreak();
    }
    m_callTree.quit();
    m_dynamic->quit(m_allocator);
    m_dynamic->~Dynamic();
    m_debug->blockFree(m_dynamic, sizeof(Dynamic));
    m_tracer->removeReference();
}

void * hkLeakDetectAllocator::checkedAlloc(int buffer, int numBytes)
{
    hkCriticalSectionLock lock(&m_lock);
    void * p = m_allocator->blockAlloc(numBytes);
    int size = m_allocator->getAllocatedSize(p, numBytes);
    m_inUse += size;
    AllocInfo info;
    info.m_size = numBytes;
    info.m_isBuffer = buffer != 0;
    if (m_tracer)
    {
        hkUlong trace[32];
        int depth = m_tracer->getStackTrace(trace, 32);
        info.m_traceId = m_callTree.insertCallStack(trace, depth);
    }
    else
        info.m_traceId = 0;
    m_dynamic->m_allocs.insert(*m_debug, reinterpret_cast<hkUlong>(p), info);
    return p;
}

void hkLeakDetectAllocator::checkedFree(int, void * p, int numBytes)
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
    if (info.m_size != numBytes)
    {
        danger("Freeing block of incorrect size", p, info);
        __debugbreak();
    }
    m_dynamic->m_allocs.remove(it);
    int size = m_allocator->getAllocatedSize(p, numBytes);
    m_inUse -= size;
    m_allocator->blockFree(p, numBytes);
}

void * hkLeakDetectAllocator::blockAlloc(int numBytes)
{
    return checkedAlloc(0, numBytes);
}

void hkLeakDetectAllocator::blockFree(void * p, int numBytes)
{
    checkedFree(0, p, numBytes);
}

void * hkLeakDetectAllocator::bufAlloc(int & count, int elemSize)
{
    return checkedAlloc(1, count * elemSize);
}

void hkLeakDetectAllocator::bufFree(void * p, int count, int elemSize)
{
    checkedFree(1, p, count * elemSize);
}

void * hkLeakDetectAllocator::bufRealloc(void * p, int oldCount, int & newCount, int elemSize)
{
    void * result = checkedAlloc(1, newCount * elemSize);
    hkMemUtil::memCpy(result, p, hkMath::min2(newCount, oldCount) * elemSize);
    checkedFree(1, p, oldCount * elemSize);
    return result;
}

void hkLeakDetectAllocator::danger(char const * message, void const * p, AllocInfo const & info) const
{
    char buffer[256];
    hkString::snprintf(buffer, sizeof(buffer), "\nAddress=0x%p size=%i\n", p, info.m_size);
    m_output(message, m_userData);
    m_output(buffer, m_userData);
    hkUlong trace[32];
    int numFrames = m_callTree.getCallStack(info.m_traceId, trace, 32);
    m_tracer->dumpStackTrace(trace, numFrames, m_output, m_userData);
    m_output("-------------------------------------------------------------------\n\n", m_userData);
}

void hkLeakDetectAllocator::getMemoryStatistics(MemoryStatistics & stats)
{
    m_allocator->getMemoryStatistics(stats);
}

int hkLeakDetectAllocator::getAllocatedSize(void const * p, int numBytes)
{
    return m_allocator->getAllocatedSize(p, numBytes);
}
