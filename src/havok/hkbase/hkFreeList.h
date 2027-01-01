#pragma once
#ifndef __HKFREELIST_H__
#define __HKFREELIST_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

class hkMemoryAllocator;

class hkFreeListAllocatorServer
{
public:
    hkFreeListAllocatorServer();
    virtual ~hkFreeListAllocatorServer();
    virtual void * alloc(unsigned int size) = 0;
    virtual void free(void * ptr) = 0;
    virtual hkBool isValidAlloc(void * ptr) = 0;
    virtual unsigned int getAllocatedSize(void const * ptr, unsigned int size) = 0;
    virtual unsigned int getAllocatedSizeWithOverhead(void * ptr, unsigned int size) = 0;
    virtual void * criticalAlloc(unsigned int size) = 0;
    virtual void criticalFree(void * ptr, unsigned int size) = 0;
};

class hkAllocatorFreeListMemoryServer : public hkFreeListAllocatorServer
{
public:
    explicit hkAllocatorFreeListMemoryServer(hkMemoryAllocator * allocator);
    static void operator delete(void * p);
    virtual void * alloc(unsigned int size);
    virtual void free(void * ptr);
    virtual hkBool isValidAlloc(void * ptr);
    virtual unsigned int getAllocatedSize(void const * ptr, unsigned int size);
    virtual unsigned int getAllocatedSizeWithOverhead(void * ptr, unsigned int size);
    virtual void * criticalAlloc(unsigned int size);
    virtual void criticalFree(void * ptr, unsigned int size);

private:
    hkMemoryAllocator * m_allocator;
};

class hkFreeList
{
public:
    hkFreeList(unsigned int elementSize, unsigned int alignment, unsigned int blockSize,
        hkFreeListAllocatorServer * server);
    ~hkFreeList();
    void * alloc();
    void free(void * ptr);
    void freeAll();

protected:
    struct Element;
    struct Block;

    Element * m_free;
    unsigned int m_elementSize;
    Block * m_lastIncrementalBlock;
    Block * m_blocks;
    Block * m_freeBlocks;
    unsigned int m_blockSize;
    unsigned int m_alignment;
    unsigned int m_bestBlockSize;
    char * m_top;
    char * m_end;
    unsigned int m_numFreeElements;
    unsigned int m_totalNumElements;
    hkFreeListAllocatorServer * m_memoryServer;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKFREELIST_H__

