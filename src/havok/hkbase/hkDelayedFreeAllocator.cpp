#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkbase\hkDelayedFreeAllocator.h"

#include "havok\hkbase\hkArrayInline.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkString.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Memory\\Allocator\\Checking\\hkDelayedFreeAllocator.cpp"

hkDelayedFreeAllocator::Limits::Limits()
    : m_seed(0)
    , m_maxAllocs(2048)
    , m_maxBytes(5 * 1024 * 1024)
    , m_maxBlockSize(m_maxBytes / 5)
{
}

hkDelayedFreeAllocator::hkDelayedFreeAllocator()
    : m_allocator(HK_NULL)
    , m_random(0)
{
}

void hkDelayedFreeAllocator::operator delete(void * p)
{
}

void hkDelayedFreeAllocator::init(hkMemoryAllocator * allocator, Limits * limits)
{
    Limits defaultLimits;
    m_allocator = allocator;
    m_allocs._reserveExactly(*allocator, m_limits.m_maxAllocs);
    m_limits = limits ? *limits : defaultLimits;
    m_random.setSeed(m_limits.m_seed);
    m_numBytes = 0;
}

void hkDelayedFreeAllocator::quit()
{
    for (int i = 0; i < m_allocs.getSize(); ++i)
    {
        Alloc & a = m_allocs[i];
        m_allocator->blockFree(a.m_block, a.m_size);
    }
    m_allocs._clearAndDeallocate(*m_allocator);
    m_allocator = HK_NULL;
}

void * hkDelayedFreeAllocator::blockAlloc(int numBytes)
{
    return m_allocator->blockAlloc(numBytes);
}

int blockOk(void const * p, int numBytes)
{
    for (int i = 0; i < numBytes / 4; ++i)
    {
        if (static_cast<unsigned int const *>(p)[i] != 0xfeee)
        {
            return 0;
        }
    }
    return 1;
}

void hkDelayedFreeAllocator::blockFree(void * p, int numBytes)
{
    if (numBytes > m_limits.m_maxBlockSize)
    {
        m_allocator->blockFree(p, numBytes);
    }
    else
    {
        while (numBytes + m_numBytes > m_limits.m_maxBytes || m_allocs.getSize() >= m_limits.m_maxAllocs)
        {
            int idx = m_random.getRand32() % m_allocs.getSize();
            Alloc a = m_allocs[idx];
            m_allocs.removeAt(idx);
            if (!blockOk(a.m_block, a.m_size))
            {
                __debugbreak();
            }
            m_numBytes -= a.m_size;
            m_allocator->blockFree(a.m_block, a.m_size);
        }

        Alloc a;
        a.m_block = p;
        a.m_size = numBytes;
        hkString::memSet4(p, 0xfeee, numBytes / 4);
        m_numBytes += numBytes;
        m_allocs._pushBack(*static_cast<hkMemoryAllocator *>(HK_NULL), a);
    }
}

int hkDelayedFreeAllocator::isOk() const
{
    for (int i = 0; i < m_allocs.getSize(); ++i)
    {
        if (!blockOk(m_allocs[i].m_block, m_allocs[i].m_size))
        {
            return 0;
        }
    }
    return 1;
}

void hkDelayedFreeAllocator::getMemoryStatistics(MemoryStatistics & stats)
{
#line 108
    HK_WARN(0xf0345465, "hkDelayedFreeAllocator does not support getMemoryStatistics(), data will be wrong");
    m_allocator->getMemoryStatistics(stats);
}

int hkDelayedFreeAllocator::getAllocatedSize(void const * p, int numBytes)
{
    return m_allocator->getAllocatedSize(p, numBytes);
}
