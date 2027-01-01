#pragma once
#ifndef __HKFREELIST_H__
#define __HKFREELIST_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkMemoryAllocator;

class hkFreeListAllocatorServer
{
public:
    hkFreeListAllocatorServer();
    virtual ~hkFreeListAllocatorServer();
};

class hkAllocatorFreeListMemoryServer : public hkFreeListAllocatorServer
{
public:
    explicit hkAllocatorFreeListMemoryServer(hkMemoryAllocator * allocator);
    virtual ~hkAllocatorFreeListMemoryServer();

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

