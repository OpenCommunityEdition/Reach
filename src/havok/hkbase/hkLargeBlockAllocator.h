#pragma once
#ifndef __HKLARGEBLOCKALLOCATOR_H__
#define __HKLARGEBLOCKALLOCATOR_H__

/* ---------- headers */

#include "havok\hkbase\hkBaseTypes.h"
#include "havok\hkbase\hkFreeList.h"
#include "havok\hkbase\hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

namespace hkAlgorithm
{
    template<typename T, typename Less>
    void quickSort(T * data, int size, Less less);
}

#ifndef __HKMEMORYBLOCKSERVER_DEFINED__
#define __HKMEMORYBLOCKSERVER_DEFINED__
class hkMemoryBlockServer
{
public:
    virtual ~hkMemoryBlockServer();
    virtual hkBool isSingleBlockServer() = 0;
    virtual unsigned int recommendSize(unsigned int size) = 0;
    virtual void * allocate(unsigned int requested, unsigned int & actual) = 0;
    virtual void free(void * p, unsigned int size) = 0;
    virtual hkBool resize(void * p, unsigned int oldSize, unsigned int newSize, unsigned int & actual) = 0;
};
#endif // __HKMEMORYBLOCKSERVER_DEFINED__

struct hkMemChunk
{
    static const unsigned int PINUSE_BIT = 1;
    static const unsigned int CINUSE_BIT = 2;
    static const unsigned int INUSE_BITS = PINUSE_BIT | CINUSE_BIT;
    static const unsigned int ALIGN = 16;
    static const unsigned int ALIGN_MASK = ALIGN - 1;
    static const unsigned int PAYLOAD_OFFSET = 16;

    unsigned int m_prevFoot;
    unsigned int m_head;

    unsigned int getChunkSize() const;
    void * getPayload();
    bool isInuse() const;
    bool isPinuse() const;
    void clearPinuse();
    hkMemChunk * chunkPlusOffset(unsigned int offset);
    hkMemChunk * chunkMinusOffset(unsigned int offset);
    hkMemChunk * nextChunk();
    hkMemChunk * previousChunk();
    void setInuseAndPinuse(unsigned int size);
    void setSizeAndPinuseOfInuseChunk(unsigned int size);
    void setSizeAndPinuseOfFreeChunk(unsigned int size);
    void setFoot(unsigned int size);
    void setFreeWithPinuse(unsigned int size, hkMemChunk * next);
    unsigned int getPayloadSize();
    static hkMemChunk * toChunk(void * mem);
    static bool isAligned(void const * mem);
};

struct hkMemTreeChunk : public hkMemChunk
{
    hkMemTreeChunk * m_forward;
    hkMemTreeChunk * m_back;
    hkMemTreeChunk * m_child[2];
    hkMemTreeChunk * m_parent;
    unsigned int m_index;

    hkMemTreeChunk * leftMostChild() const;
};

struct hkMemPage
{
    hkMemPage * m_prev;
    hkMemPage * m_next;
    unsigned int m_flags;
    unsigned int m_size;
    char * m_start;
    char * m_end;

    hkMemChunk * getFirstChunk() const;
    hkMemChunk * getFooter() const;
    unsigned int getMaxChunkSize() const;
    char * getStart() const;
    char * getEnd();
};

class hkLargeBlockAllocator : public hkFreeListAllocatorServer
{
public:
    class Iterator
    {
    public:
        Iterator();
        Iterator(hkMemChunk * chunk, hkMemPage * page, hkMemChunk * end);
        hkBool isValid() const;
        unsigned int getSize() const;
        void * getAddress() const;
        hkBool isInuse() const;

        hkMemChunk * m_chunk;
        hkMemPage * m_page;
        hkMemChunk * m_end;
    };

    class LimitedMemoryListener
    {
    public:
        virtual ~LimitedMemoryListener();
        virtual void cannotAllocate(unsigned int size) = 0;
        virtual void allocationFailure(unsigned int size) = 0;
    };

    explicit hkLargeBlockAllocator(hkMemoryBlockServer * server);
    void init(hkMemoryBlockServer * server);
    unsigned int getSumAllocatedSize() const;
    static void operator delete(void *) {}
    int getNumPotentialChunksAvailable(unsigned int size);
    void freeAll();
    void garbageCollect();
    unsigned int findLargestBlockSize();
    Iterator getIterator();
    hkBool nextBlock(Iterator & it);
    void calculateStatistics(hkMemoryAllocator::MemoryStatistics & stats);
    unsigned int calculateMemoryUsedByThisAllocator() const;
    static void selfTest();
    virtual ~hkLargeBlockAllocator();
    virtual void * alloc(unsigned int size);
    virtual void free(void * p);
    virtual hkBool isValidAlloc(void * p);
    virtual unsigned int getAllocatedSize(void const * p, unsigned int size);
    virtual unsigned int getAllocatedSizeWithOverhead(void * p, unsigned int size);
    virtual void * criticalAlloc(unsigned int size);
    virtual void criticalFree(void * p, unsigned int size);
    void forAllAllocs(void (*callback)(void *, unsigned int, void *), void * context);
    hkBool checkAllocations(void ** ptrs, int count);
    static void allocatorTest(hkLargeBlockAllocator & allocator, int iterations);

protected:
    bool _checkUsedAlloc(void const * p);
    static void _addAlloc(void * p, unsigned int size, void * context);
    static hkBool _comparePointers(void * a, void * b);
    static const unsigned int NTREEBINS = 32;
    static const unsigned int TREEBIN_SHIFT = 8;
    static const unsigned int MIN_LARGE_SIZE = 1 << TREEBIN_SHIFT;
    static const unsigned int SIZE_T_BITSIZE = 32;

    void _init();
    void _insertLargeChunk(hkMemTreeChunk * x, unsigned int size);
    void _unlinkLargeChunk(hkMemTreeChunk * x);
    void * _allocLarge(unsigned int nb);
    unsigned int _findLargestTreeBlockSize(hkMemTreeChunk * t, unsigned int size);
    void _makeTopValid() const;
    void * _allocFromTop(unsigned int nb);
    hkBool _resizeSingleBlockServerPage(unsigned int size);
    void * _alloc(unsigned int nb);
    unsigned int _calculateUsed() const;
    hkBool _checkFreeChunk(hkMemChunk * p);
    static unsigned int _padRequest(unsigned int size);
    void _markTreeMap(unsigned int index);
    bool _isTreeMapMarked(unsigned int index) const;
    void _clearTreeMap(unsigned int index);
    static unsigned int _computeTreeIndex(unsigned int size);
    static int _leftShiftForTreeIndex(int index);
    bool _isOkAddress(void const * p) const;
    static unsigned int _bitToIndex(unsigned int bit);
    static int _leastBit(int value);
    static int _leftBits(int value);
    static int _indexToBit(int index);
    hkBool _hasPages();

    template<typename T, typename U>
    static bool _okNext(T const * p, U const * next) { return p < next; }

    LimitedMemoryListener * m_listener;
    unsigned int m_treeMap;
    void const * m_leastAddr;
    hkMemChunk * m_top;
    unsigned int m_topsize;
    hkMemTreeChunk * m_bins[NTREEBINS];
    hkMemoryBlockServer * m_server;
    hkMemChunk m_empty;
    hkMemPage m_pages;
    unsigned int m_used;
    unsigned int m_payload;
};

inline unsigned int hkMemChunk::getChunkSize() const
{
    return m_head & ~INUSE_BITS;
}

inline void * hkMemChunk::getPayload()
{
    return reinterpret_cast<char *>(this) + PAYLOAD_OFFSET;
}

inline bool hkMemChunk::isInuse() const
{
    return (m_head & CINUSE_BIT) != 0;
}

inline hkBool hkLargeBlockAllocator::Iterator::isValid() const
{
    return m_chunk != HK_NULL;
}

inline unsigned int hkLargeBlockAllocator::Iterator::getSize() const
{
    return m_chunk->getChunkSize();
}

inline void * hkLargeBlockAllocator::Iterator::getAddress() const
{
    return m_chunk->getPayload();
}

inline hkBool hkLargeBlockAllocator::Iterator::isInuse() const
{
    return m_chunk->isInuse();
}

inline void hkLargeBlockAllocator::init(hkMemoryBlockServer * server)
{
    m_server = server;
}

inline unsigned int hkLargeBlockAllocator::getSumAllocatedSize() const
{
    return m_payload;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKLARGEBLOCKALLOCATOR_H__

