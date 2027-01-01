#pragma once
#ifndef __HKFREELIST_H__
#define __HKFREELIST_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryAllocator.h"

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
    typedef void (*MemoryWalkCallback)(void * address, unsigned int size, hkBool allocated, int pool, void * param);

    hkFreeList();
    void init(unsigned int elementSize, unsigned int align, unsigned int blockSize, hkFreeListAllocatorServer * memoryServer);
    void freeAllMemory();
    hkBool incrementalFindGarbage(int maxBlocks, int & numBlocks);
    int findGarbage();
    void walkMemory(MemoryWalkCallback callback, int pool, void * param);
    int freeAllFreeBlocks();
    void freeSmallFreeBlocks(unsigned int size);
    static unsigned int bestBlockSize(unsigned int size, unsigned int alignment);
    void calculateStatistics(hkMemoryAllocator::MemoryStatistics & stats);
    void getBlocks(void ** blocks, int numBlocks);
    unsigned int getNumFreeElements() const;
    unsigned int getTotalNumElements() const;
    int getTotalNumBlocks() const;

    hkFreeList(unsigned int elementSize, unsigned int alignment, unsigned int blockSize,
        hkFreeListAllocatorServer * server);
    ~hkFreeList();
    void * alloc();
    void free(void * ptr);
    void freeAll();

protected:
    struct Element;
    struct Block;

    struct Element
    {
        Element * m_next;
    };

    struct Block
    {
        Block * m_next;
        unsigned int m_size;
        char * m_start;
        int m_numElements;
    };

    void _init(unsigned int elementSize, unsigned int align, unsigned int blockSize, hkFreeListAllocatorServer * memoryServer);
    hkBool _checkFreeBlocks();
    int _freeBlocks(Block * block);
    int _calcBlockFree(Block * block);
    unsigned int _calcNumFreeElements() const;
    static unsigned int _calcTotalNumElements(Block * block);
    unsigned int _calcTotalNumElements() const;
    unsigned int _calculateBlockAllocatedSize(Block * block);
    void _walkMemoryBlockList(Block * block, MemoryWalkCallback callback, int pool, void * param);
    void * addSpace();
    static hkBool _compareElements(Element const * a, Element const * b);
    static hkBool _compareBlocks(Block const * a, Block const * b);
    void _addBlockElements(Block * block);

    Element * m_free;
    unsigned int m_elementSize;
    Block * m_lastIncrementalBlock;
    Block * m_blocks;
    Block * m_freeBlocks;
    unsigned int m_blockSize;
    unsigned int m_alignment;
    unsigned int m_bestBlockSize;
    char * m_top;
    char * m_blockEnd;
    unsigned int m_numFreeElements;
    unsigned int m_totalNumElements;
    hkFreeListAllocatorServer * m_memoryServer;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKFREELIST_H__

