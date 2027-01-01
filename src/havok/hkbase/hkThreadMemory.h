#pragma once
#ifndef __HKTHREADMEMORY_H__
#define __HKTHREADMEMORY_H__

/* ---------- headers */

#include "havok\hkbase\hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

class hkThreadMemory : public hkMemoryAllocator
{
public:
    enum
    {
        MEMORY_MAX_ALL_ROW = 17,
        MEMORY_MAX_SIZE_LARGE_BLOCK = 8192,
        MEMORY_MAX_SIZE_SMALL_BLOCK = 640,
        BATCH_SIZE = 4
    };

    class FreeList
    {
    public:
        struct Block
        {
            Block * m_next;
        };

        FreeList();
        void put(void * p);
        void * get();

        Block * m_first;
        int m_numBlocks;
    };

    hkThreadMemory();
    explicit hkThreadMemory(hkMemoryAllocator * allocator);
    virtual void * blockAlloc(int numBytes);
    virtual void blockFree(void * p, int numBytes);
    virtual void * bufAlloc(int & numElem, int elemSize);
    virtual void bufFree(void * p, int numElem, int elemSize);
    virtual void * bufRealloc(void * p, int oldNumElem, int & numElem, int elemSize);
    virtual void blockAllocBatch(void ** batch, int numBlocks, int blockSize);
    virtual void blockFreeBatch(void ** batch, int numBlocks, int blockSize);
    virtual bool canAllocTotal(int numBytes);
    virtual void getMemoryStatistics(MemoryStatistics & stats);
    virtual int getAllocatedSize(void const * p, int numBytes);
    virtual void releaseCachedMemory();

    unsigned int getCachedSizeUnchecked();
    void setMemory(hkMemoryAllocator * allocator, int maxNumBlocks = 8);
    static int constSizeToRow(int size);
    int rowToSize(int row) const;
    int getRow(int size) const;

protected:
    void initLookupTables();
    void * onRowEmpty(int row);
    void onRowFull(int row, void * p);
    void clearRow(int row);

    hkMemoryAllocator * m_memory;
    int m_maxNumBlocks;
    FreeList m_freeLists[MEMORY_MAX_ALL_ROW];
    int m_rowToSize[MEMORY_MAX_ALL_ROW];
    signed char m_smallSizeToRow[MEMORY_MAX_SIZE_SMALL_BLOCK / 16 + 1];
    int m_largeSizeToRow[MEMORY_MAX_SIZE_LARGE_BLOCK / 1024];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTHREADMEMORY_H__

