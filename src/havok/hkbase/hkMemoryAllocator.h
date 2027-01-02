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
    enum MemoryState
    {
        MEMORY_STATE_OK,
        MEMORY_STATE_OUT_OF_MEMORY
    };

    static void operator delete(void * p);

    virtual ~hkMemoryAllocator();
    virtual void * blockAlloc(int numBytes) = 0;
    virtual void blockFree(void * p, int numBytes) = 0;
    virtual void * bufAlloc(int & reqNumElemInOut, int elemSize);
    virtual void bufFree(void * p, int currentNumBytes, int elemSize);
    virtual void * bufRealloc(void * p, int oldNumElem, int & reqNumElemInOut, int elemSize);
    virtual void blockAllocBatch(void ** blocks, int numBlocks, int blockSize);
    virtual void blockFreeBatch(void ** blocks, int numBlocks, int blockSize);
    virtual bool canAllocSingleBlock(int numBytes);
    virtual bool canAllocTotal(int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & stats) = 0;
    virtual int getAllocatedSize(void const * p, int numBytes) = 0;
    virtual void resetPeakMemoryStatistics();
};

// Only the library declaration supplies the nested statistics type.
#ifndef __HAVOK_BASE_H__
struct hkMemoryAllocator::MemoryStatistics
{
    MemoryStatistics();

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

struct hkContainerDebugAllocator
{
    hkMemoryAllocator & get(void * p);
};

#ifndef __HAVOK_BASE_H__
bool hkHasMemoryAvailable(int priority, int bytes);
void hkSetOutOfMemoryState(hkMemoryAllocator::MemoryState state);
#endif

/* ---------- prototypes */

void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int nbytes);

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYALLOCATOR_H__

