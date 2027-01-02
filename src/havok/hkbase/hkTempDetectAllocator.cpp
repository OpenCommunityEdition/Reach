/* ---------- headers */

#include "havok/hkbase/hkTempDetectAllocator.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkWin32Thread.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkError.h"
#include <string.h>

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Memory\\Allocator\\TempDetect\\hkTempDetectAllocator.cpp"

/* ---------- globals */

static char s_allocBuffer[768];
static char s_freeBuffer[128];

/* ---------- public code */

void hkTempDetectAllocator::operator delete(void * p)
{
}

hkTempDetectAllocator::hkTempDetectAllocator()
    : m_allocator(HK_NULL)
    , m_tracer(HK_NULL)
    , m_allocs(s_allocBuffer, sizeof(s_allocBuffer))
    , m_traces(s_freeBuffer, sizeof(s_freeBuffer))
    , m_output(HK_NULL)
    , m_userData(HK_NULL)
{
}

void hkTempDetectAllocator::init(hkMemoryAllocator * allocator, void (*output)(char const *, void *), void * userData)
{
    m_allocator = allocator;
    m_callTree.init(allocator);
    m_tracer = &hkSingleton<hkStackTracer>::getInstance();
    m_output = output;
    m_userData = userData;
    if (m_tracer == HK_NULL)
    {
        m_tracer = hkStackTracer::create();
        hkSingleton<hkStackTracer>::replaceInstance(m_tracer);
        m_tracer->addReference();
    }
}

static int shouldIgnoreCallstack(hkStackTracer * tracer, hkMemoryAllocator * alloc, unsigned long const * trace, int depth)
{
    struct PrintArgs
    {
        PrintArgs(hkMemoryAllocator * a)
            : m_allocator(a)
        {
        }

        ~PrintArgs()
        {
            m_buffer._clearAndDeallocate(*m_allocator);
        }

        static void appendToBuffer(char const * text, void * args)
        {
            PrintArgs * pa = static_cast<PrintArgs *>(args);
            pa->m_buffer._append(*pa->m_allocator, text, hkString::strLen(text));
        }

        hkArrayBase<char> m_buffer;
        hkMemoryAllocator * m_allocator;
    };

    PrintArgs args(alloc);
    tracer->dumpStackTrace(trace, depth, PrintArgs::appendToBuffer, &args);

    char const * ignore[] =
    {
        "hkVersionUtil::",
        "hkBinaryPackfileReader::",
        "hkBinaryPackfileWriter::",
        "hkXmlPackfileReader::",
        "hkPackfileWriter::",
        "hkDynamicClassNameRegistry::merge"
    };

    for (int i = 0; i < 6; ++i)
    {
        if (hkString::strStr(args.m_buffer.begin(), ignore[i]) != HK_NULL)
        {
            return 1;
        }
    }
    return 0;
}

void hkTempDetectAllocator::quit()
{
    if (m_allocs.getSize() && 0)
    {
        m_output("\n********************************************\n* LEAKS\n********************************************\n", HK_NULL);
        for (hkMapBase<void *, AllocInfo, hkMapOperations<void *> >::Iterator it = m_allocs.getIterator(); m_allocs.isValid(it); it = m_allocs.getNext(it))
        {
            unsigned long trace[64];
            int depth = m_callTree.getCallStack(m_allocs.getValue(it).m_traceId, trace, 64);
            m_tracer->dumpStackTrace(trace, depth, m_output, HK_NULL);
            m_output("-----------------------------------------------\n", HK_NULL);
        }
    }

    int anyDetected = 0;
    m_allocs.clearAndDeallocate(*m_allocator);

    for (hkMapBase<int, int, hkMapOperations<int> >::Iterator it = m_traces.getIterator(); m_traces.isValid(it); it = m_traces.getNext(it))
    {
        if (m_traces.getValue(it) > 0)
        {
            unsigned long allocTrace[64];
            memset(allocTrace, 0, sizeof(allocTrace));
            int allocDepth = m_callTree.getCallStack(m_traces.getKey(it), allocTrace, 64);
            if (!shouldIgnoreCallstack(m_tracer, m_allocator, allocTrace, allocDepth))
            {
                unsigned long freeTrace[64];
                memset(freeTrace, 0, sizeof(freeTrace));
                int freeDepth = m_callTree.getCallStack(m_traces.getValue(it), freeTrace, 64);

                int prefix = 0;
                while (allocTrace[allocDepth - 1 - prefix] == freeTrace[freeDepth - 1 - prefix])
                {
                    ++prefix;
                }
#line 119
                HK_ASSERT(0x2363c570, prefix > 0);
                m_output("\n\n", HK_NULL);
                m_output("\n\n********************************************\n* Possible temp allocation \n********************************************\n", HK_NULL);
                m_tracer->dumpStackTrace(&allocTrace[allocDepth - prefix - 1], 1, m_output, HK_NULL);
                m_output("> alloc >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n", HK_NULL);
                m_tracer->dumpStackTrace(allocTrace, allocDepth - prefix, m_output, HK_NULL);
                m_output("< free <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n", HK_NULL);
                m_tracer->dumpStackTrace(freeTrace, freeDepth - prefix, m_output, HK_NULL);
                m_output("- common prefix -------------------------------\n", HK_NULL);
                m_tracer->dumpStackTrace(&allocTrace[allocDepth - prefix], prefix, m_output, HK_NULL);
                m_output("\n\n", HK_NULL);
                anyDetected = 1;
            }
        }
    }

    if (!anyDetected)
    {
        m_output("\n********************************************\n* No temp allocations detected\n********************************************\n", HK_NULL);
    }

    m_tracer->removeReference();
    m_traces.clearAndDeallocate(*m_allocator);
    m_callTree.quit();
}

void * hkTempDetectAllocator::blockAlloc(int numBytes)
{
    hkCriticalSectionLock lock(&m_lock);
    AllocInfo info;
    info.m_threadId = hkThread::getMyThreadId();
    info.m_traceId = m_callTree.insertCallStack(hkSingleton<hkStackTracer>::getInstance());
    void * p = m_allocator->blockAlloc(numBytes);
#line 153
    HK_ASSERT(0x7994c3a4, m_allocs.hasKey(p) == false);
    m_allocs.insert(*m_allocator, p, info);
    return p;
}

void hkTempDetectAllocator::blockFree(void * p, int numBytes)
{
    if (p != HK_NULL)
    {
        hkCriticalSectionLock lock(&m_lock);
        AllocInfo info;
        info.m_threadId = -1;
        info.m_traceId = -1;
        hkResult knownPtr = m_allocs.get(p, &info);
#line 165
        HK_ASSERT(0x59b82f9a, knownPtr == HK_SUCCESS);
        int freeId = m_callTree.insertCallStack(hkSingleton<hkStackTracer>::getInstance());
        int oldFree = m_traces.getWithDefault(info.m_traceId, -1);
        if (oldFree == 0)
        {
        }
        else if (oldFree == -1)
        {
            m_traces.insert(*m_allocator, info.m_traceId, freeId);
        }
        else if (oldFree != freeId || info.m_threadId != hkThread::getMyThreadId())
        {
            m_traces.insert(*m_allocator, info.m_traceId, 0);
        }
        m_allocator->blockFree(p, numBytes);
        m_allocs.remove(p);
    }
}

void * hkTempDetectAllocator::bufAlloc(int & reqNumInOut, int elemSize)
{
    hkCriticalSectionLock lock(&m_lock);
#line 189
    HK_ASSERT(0x56c17368, reqNumInOut > 0);
    AllocInfo info;
    info.m_threadId = hkThread::getMyThreadId();
    info.m_traceId = m_callTree.insertCallStack(hkSingleton<hkStackTracer>::getInstance());
    void * p = m_allocator->bufAlloc(reqNumInOut, elemSize);
#line 194
    HK_ASSERT(0x7994c3a4, m_allocs.hasKey(p) == false);
    m_allocs.insert(*m_allocator, p, info);
    return p;
}

void hkTempDetectAllocator::bufFree(void * p, int currentNumBytes, int elemSize)
{
    if (p != HK_NULL)
    {
        hkCriticalSectionLock lock(&m_lock);
        AllocInfo info;
        info.m_threadId = -1;
        info.m_traceId = -1;
        hkResult knownPtr = m_allocs.get(p, &info);
#line 208
        HK_ASSERT(0x59b82f9a, knownPtr == HK_SUCCESS);
        int freeId = m_callTree.insertCallStack(hkSingleton<hkStackTracer>::getInstance());
        int oldFree = m_traces.getWithDefault(info.m_traceId, -1);
        if (oldFree == 0)
        {
        }
        else if (oldFree == -1)
        {
            m_traces.insert(*m_allocator, info.m_traceId, freeId);
        }
        else if (oldFree != freeId || info.m_threadId != hkThread::getMyThreadId())
        {
            m_traces.insert(*m_allocator, info.m_traceId, 0);
        }
        m_allocator->bufFree(p, currentNumBytes, elemSize);
        m_allocs.remove(p);
    }
}

void * hkTempDetectAllocator::bufRealloc(void * pold, int oldNum, int & reqNumInOut, int elemSize)
{
    hkCriticalSectionLock lock(&m_lock);
    if (pold != HK_NULL)
    {
        hkMapBase<void *, AllocInfo, hkMapOperations<void *> >::Iterator it = m_allocs.findKey(pold);
#line 236
        HK_ASSERT(0x67a1e3e7, m_allocs.isValid(it));
        AllocInfo info;
        info = m_allocs.getValue(it);
        void * pnew = m_allocator->bufRealloc(pold, oldNum, reqNumInOut, elemSize);
        if (pold != pnew)
        {
            m_allocs.remove(it);
            m_allocs.insert(*m_allocator, pnew, info);
        }
        if (info.m_threadId != hkThread::getMyThreadId())
        {
            m_traces.insert(*m_allocator, info.m_traceId, 0);
        }
        return pnew;
    }
    else
    {
        return bufAlloc(reqNumInOut, elemSize);
    }
}

void hkTempDetectAllocator::advanceFrame()
{
    hkCriticalSectionLock lock(&m_lock);
    for (hkMapBase<void *, AllocInfo, hkMapOperations<void *> >::Iterator it = m_allocs.getIterator(); m_allocs.isValid(it); it = m_allocs.getNext(it))
    {
        int traceId = m_allocs.getValue(it).m_traceId;
        m_traces.insert(*m_allocator, traceId, 0);
    }
}

void hkTempDetectAllocator::getMemoryStatistics(MemoryStatistics & stats)
{
#line 271
    HK_WARN(0xf0345465, "hkTempDetectAllocator does not support getMemoryStatistics(), data will be wrong");
    m_allocator->getMemoryStatistics(stats);
}

int hkTempDetectAllocator::getAllocatedSize(void const * p, int numBytes)
{
    return m_allocator->getAllocatedSize(p, numBytes);
}

template class hkMapBase<void *, int, hkMapOperations<void *> >;
