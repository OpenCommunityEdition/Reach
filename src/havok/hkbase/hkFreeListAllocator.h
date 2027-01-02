#pragma once
#ifndef __HKFREELISTALLOCATOR_H__
#define __HKFREELISTALLOCATOR_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryAllocator.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkbase/hkLargeBlockAllocator.h"
#include "havok/hkbase/hkFreeList.h"

/* ---------- constants */

/* ---------- definitions */

class hkOstream;

class hkFreeListAllocator : public hkMemoryAllocator
{
public:
    enum { NUM_FREELISTS = 41 };
    explicit hkFreeListAllocator(hkMemoryBlockServer * server);
    virtual ~hkFreeListAllocator();
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void * bufAlloc(int & reqNumElemInOut, int elemSize);
    virtual void blockAllocBatch(void ** blocks, int numBlocks, int blockSize);
    virtual void blockFreeBatch(void ** blocks, int numBlocks, int blockSize);
    virtual bool canAllocTotal(int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual int getAllocatedSize(void const * p, int numBytes);
    virtual void resetPeakMemoryStatistics();
    virtual void quit();
    virtual void printStatistics(hkOstream * stream);
    virtual void reservePagesFromSystemMemory(int numBytes);
    virtual void garbageCollect();
    virtual void incrementalGarbageCollect(int maxBlocks);
    virtual void optimize();
    virtual void setMemorySoftLimit(unsigned int maxMemory);
    virtual unsigned int getMemorySoftLimit();
    virtual void releaseUnusedPagesToSystemMemory();
    virtual hkBool isOk() const;
    virtual hkResult walkMemory(void (*callback)(void *, unsigned int, hkBool, int, void *), void * userData);

protected:
    hkCriticalSection m_criticalSection;
    unsigned int m_totalAvailable;
    unsigned int m_peakInUse;
    hkMemoryBlockServer * m_blockServer;
    hkLargeBlockAllocator m_largeAllocator;
    hkFreeList * m_sizeToFreeList[NUM_FREELISTS];
    hkFreeList * m_freeLists[NUM_FREELISTS];
    int m_numFreeLists;
    hkFreeList * m_topFreeList;
    hkFreeList * m_lastFreeList;
    hkFreeList m_freeListMemory[NUM_FREELISTS];
    unsigned int m_softLimit;
    unsigned int m_incrementalFreeListIndex;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKFREELISTALLOCATOR_H__

