#pragma once
#ifndef __HKMEMORYALLOCATOR_H__
#define __HKMEMORYALLOCATOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkMemoryAllocator
{
public:
    struct MemoryStatistics;
    enum MemoryState;

    virtual ~hkMemoryAllocator() {}
    virtual void * blockAlloc(int numBytes) = 0;
    virtual void blockFree(void * p, int numBytes) = 0;
    virtual void * bufAlloc(int & reqNumElemInOut, int elemSize);
    virtual void bufFree(void * p, int currentNumBytes, int elemSize);
    virtual void * bufRealloc(void * p, int oldNumElem, int & reqNumElemInOut, int elemSize);
};

// Only the library declaration supplies the nested statistics type.
#ifndef __HAVOK_BASE_H__
struct hkMemoryAllocator::MemoryStatistics
{
    unsigned int m_allocated;
    unsigned int m_inUse;
    unsigned int m_peakInUse;
    unsigned int m_available;
    unsigned int m_totalAvailable;
    unsigned int m_largestBlock;
};
#endif

struct hkContainerHeapAllocator
{
    hkMemoryAllocator & get(void * p);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYALLOCATOR_H__

