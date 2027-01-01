/* ---------- headers */

#include "havok\hkbase\hkMallocAllocator.h"

#include <malloc.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void * hkMallocAllocator::blockAlloc(int numBytes)
{
    m_currentUse += numBytes;
    if (m_currentUse > m_peakUse)
    {
        m_peakUse = m_currentUse;
    }
    return _aligned_malloc(numBytes, m_align);
}

void hkMallocAllocator::blockFree(void * p, int numBytes)
{
    m_currentUse -= numBytes;
    _aligned_free(p);
}

void hkMallocAllocator::getMemoryStatistics(MemoryStatistics & stats)
{
    stats.m_allocated = m_currentUse;
    stats.m_inUse = m_currentUse;
    stats.m_peakInUse = m_peakUse;
    stats.m_available = 0;
}

void hkMallocAllocator::resetPeakMemoryStatistics()
{
    m_peakUse = m_currentUse;
}

int hkMallocAllocator::getAllocatedSize(void const * p, int numBytes)
{
    return numBytes;
}
