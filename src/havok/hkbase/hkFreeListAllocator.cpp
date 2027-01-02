/* ---------- headers */

#include "havok/hkbase/hkSystemMemoryBlockServer.h"
#include "havok/hkbase/hkFreeListAllocator.h"

#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMemoryExceptionTestingUtil.h"
#include "havok/hkbase/hkOstream.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkString.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Memory\\Allocator\\FreeList\\hkFreeListAllocator.cpp"

/* ---------- definitions */

/* ---------- prototypes */

void MEMORY_SCRUB(void * ptr, int value, int numBytes);
void MEMORY_SCRUB_BATCH(void ** ptrs, int numPtrs, int value, int numBytes);

/* ---------- globals */

unsigned int hkFreeListAllocator::s_fillReturnedToUser = 0x7ffa110c;

/* ---------- public code */

hkFreeListAllocator::hkFreeListAllocator(hkMemoryBlockServer * server)
    : m_criticalSection(4000)
    , m_blockServer(server)
    , m_largeAllocator(server)
    , m_numFreeLists(0)
{
    m_incrementalFreeListIndex = 0;
    m_totalAvailable = 0;
    m_peakInUse = 0;
    setMemorySoftLimit(SOFT_LIMIT_MAX);
    m_topFreeList = m_freeListMemory;
    m_lastFreeList = m_topFreeList + NUM_FREELISTS;

    for (int i = 0; i < NUM_FREELISTS; ++i)
    {
        m_sizeToFreeList[i] = HK_NULL;
    }

    unsigned int blockSize = 64 * 1024;
    m_sizeToFreeList[512 >> 4] = _newFreeList(512, 128, blockSize);
    m_sizeToFreeList[256 >> 4] = _newFreeList(256, 32, blockSize);
    m_sizeToFreeList[0 >> 4] = _newFreeList(0, 4, 256);

    hkFreeList * freeList640 = _newFreeList(544, 128, blockSize);
#line 104
    HK_ASSERT(0x23a32a23, freeList640->getElementSize() == 640);

    for (int size = 528; size <= 640; ++size)
    {
        m_sizeToFreeList[size >> 4] = freeList640;
    }

    for (int size = 640; size >= 16; size -= 16)
    {
        if (m_sizeToFreeList[size >> 4])
        {
            continue;
        }
        int align = 16;
        if (size >= 64)
        {
            align = 32;
        }
        m_sizeToFreeList[size >> 4] = _newFreeList(size, align, blockSize);
    }
}

int hkFreeListAllocator::getNumPotentialFreeListExpansions(int minFree)
{
    int count = 0;
    for (int i = 0; i < NUM_FREELISTS; ++i)
    {
        if (m_sizeToFreeList[i]->getTotalNumElements() != 0)
        {
            if (static_cast<int>(m_sizeToFreeList[i]->getNumFreeElements()) - minFree < 0)
            {
                ++count;
            }
        }
    }
    return count;
}

int hkFreeListAllocator::getNumPotentialChunksAvailable(unsigned int size)
{
    return m_largeAllocator.getNumPotentialChunksAvailable(size);
}

void hkFreeListAllocator::init(hkMemoryBlockServer * server)
{
    m_blockServer = server;
    m_largeAllocator.init(server);
}

void hkFreeListAllocator::quit()
{
    for (int i = 0; i < m_numFreeLists; ++i)
    {
        hkFreeList * freeList = m_freeLists[i];
        if (freeList)
        {
            _deleteFreeList(freeList);
            for (int j = i + 1; j < m_numFreeLists; ++j)
            {
                if (m_freeLists[j] == freeList)
                {
                    m_freeLists[j] = HK_NULL;
                }
            }
        }
    }
    m_largeAllocator.freeAll();
}

hkFreeListAllocator::~hkFreeListAllocator()
{
    quit();
}

bool hkFreeListAllocator::canAllocTotal(int numBytes)
{
    bool ret = _hasMemoryAvailable(numBytes);
    return ret;
}

void hkFreeListAllocator::getMemoryStatistics(MemoryStatistics & stats)
{
    m_criticalSection.enter();
    m_largeAllocator.calculateStatistics(stats);

    MemoryStatistics total;
    total.m_allocated = 0;
    total.m_inUse = 0;
    total.m_available = 0;

    for (int i = 0; i < m_numFreeLists; ++i)
    {
        MemoryStatistics freeListStats;
        hkFreeList * freeList = m_freeLists[i];
        freeList->calculateStatistics(freeListStats);
        if (freeList->isFreeElementAvailable() && freeList->getElementSize() > stats.m_largestBlock)
        {
            stats.m_largestBlock = freeList->getElementSize();
        }
        total.m_available += freeListStats.m_available;
        total.m_inUse += freeListStats.m_inUse;
        total.m_allocated += freeListStats.m_allocated;
    }

    stats.m_available += total.m_available;
    stats.m_inUse = stats.m_inUse - total.m_allocated + total.m_inUse;
    stats.m_peakInUse = m_peakInUse;

    unsigned int serverAvailable = m_blockServer->getTotalAvailableMemory();
    if (serverAvailable == static_cast<unsigned int>(-1))
    {
        stats.m_totalAvailable = static_cast<unsigned int>(-1);
    }
    else
    {
        stats.m_totalAvailable = serverAvailable + stats.m_available;
    }
    m_criticalSection.leave();
}

void hkFreeListAllocator::resetPeakMemoryStatistics()
{
    MemoryStatistics stats;
    getMemoryStatistics(stats);
    m_peakInUse = stats.m_inUse;
}

hkBool hkFreeListAllocator::isOk() const
{
    const_cast<hkCriticalSection &>(m_criticalSection).enter();
    hkBool ok = true;
    for (int i = 0; i < m_numFreeLists; ++i)
    {
        if (!m_freeLists[i]->isOk())
        {
            ok = false;
            break;
        }
    }
    const_cast<hkCriticalSection &>(m_criticalSection).leave();
    return ok;
}

hkFreeList * hkFreeListAllocator::_newFreeList(unsigned int elementSize, unsigned int alignment, unsigned int blockSize)
{
    if (m_topFreeList >= m_lastFreeList)
    {
#line 278
        HK_ASSERT(0x32432423, "Too many freelists have been allocated -> MAX_UNIQUE_FREELISTS isn't big enough to cope");
        __debugbreak();
    }
    hkFreeList * freeList = m_topFreeList;
    m_topFreeList = m_topFreeList + 1;
    new (freeList) hkFreeList(elementSize, alignment, blockSize, &m_largeAllocator);
    for (int i = 0; i < m_numFreeLists; ++i)
    {
        if (m_freeLists[i]->getElementSize() == freeList->getElementSize())
        {
            _deleteFreeList(freeList);
            return m_freeLists[i];
        }
    }
    m_freeLists[m_numFreeLists] = freeList;
    m_numFreeLists = m_numFreeLists + 1;
    return freeList;
}

void hkFreeListAllocator::_deleteFreeList(hkFreeList * freeList)
{
    freeList->~hkFreeList();
    if (freeList + 1 == m_topFreeList)
    {
        m_topFreeList = m_topFreeList - 1;
    }
}

int hkFreeListAllocator::getAllocatedSize(void const * p, int numBytes)
{
    if (numBytes <= 640)
    {
        if (numBytes == 0)
        {
            return 0;
        }
        hkFreeList * freeList = m_sizeToFreeList[(numBytes + 16 - 1) >> 4];
        if (freeList)
        {
            return freeList->getElementSize();
        }
    }
    return m_largeAllocator.getAllocatedSize(p, numBytes);
}

void hkFreeListAllocator::printStatistics(hkOstream * c)
{
#line 329
    HK_ASSERT(0x675bd4a3, c != HK_NULL);
    c->printf("printStatistics is not supported on hkFreeListAllocator - use hkDebugMemory or hkPoolMemory\n");
}

void * hkFreeListAllocator::bufAlloc(int & reqNumElemInOut, int elemSize)
{
    int numBytes = reqNumElemInOut * elemSize;
    void * ptr;
    m_criticalSection.enter();
    if (numBytes <= 640)
    {
        hkFreeList * fl = m_sizeToFreeList[(numBytes + 16 - 1) >> 4];
        unsigned int oldNumFree = fl->m_numFreeElements;
        ptr = fl->alloc();
        unsigned int newNumFree = fl->m_numFreeElements;
        m_totalAvailable += (newNumFree - oldNumFree) * fl->getElementSize();
        reqNumElemInOut = static_cast<int>(fl->getElementSize()) / elemSize;
    }
    else
    {
        ptr = m_largeAllocator.alloc(numBytes);
    }
    if (!_hasMemoryAvailable(0))
    {
        hkSetOutOfMemoryState(hkMemoryAllocator::MEMORY_STATE_OUT_OF_MEMORY);
    }
    MEMORY_SCRUB(ptr, s_fillReturnedToUser, reqNumElemInOut * elemSize);
    m_criticalSection.leave();
    return ptr;
}

void MEMORY_SCRUB(void * ptr, int value, int numBytes)
{
    if (ptr)
    {
        hkString::memSet4(ptr, value, numBytes / 4);
    }
}

void * hkFreeListAllocator::blockAlloc(int numBytes)
{
    return bufAlloc(numBytes, 1);
}

void hkFreeListAllocator::blockAllocBatch(void ** blocks, int numBlocks, int blockSize)
{
    m_criticalSection.enter();
    if (blockSize <= 640)
    {
        hkFreeList * fl = m_sizeToFreeList[(blockSize + 16 - 1) >> 4];
        unsigned int oldNumFree = fl->m_numFreeElements;
        fl->allocBatch(blocks, numBlocks);
        unsigned int newNumFree = fl->m_numFreeElements;
        m_totalAvailable += (newNumFree - oldNumFree) * fl->getElementSize();
        MEMORY_SCRUB_BATCH(blocks, numBlocks, s_fillReturnedToUser, blockSize);
    }
    else
    {
        for (int i = 0; i < numBlocks; ++i)
        {
            void * ptr = m_largeAllocator.alloc(blockSize);
            MEMORY_SCRUB(ptr, s_fillReturnedToUser, blockSize);
            blocks[i] = ptr;
        }
    }
    if (!_hasMemoryAvailable(0))
    {
        hkError::Message msg = hkError::MESSAGE_REPORT;
        if (hkGetOutOfMemoryState() != hkMemoryAllocator::MEMORY_STATE_OUT_OF_MEMORY)
        {
            msg = hkError::MESSAGE_ASSERT;
        }
        hkSetOutOfMemoryState(hkMemoryAllocator::MEMORY_STATE_OUT_OF_MEMORY);
    }
    m_criticalSection.leave();
}

void MEMORY_SCRUB_BATCH(void ** ptrs, int numPtrs, int value, int numBytes)
{
    for (int i = 0; i < numPtrs; ++i)
    {
        void * ptr = ptrs[i];
        if (ptr)
        {
            hkString::memSet4(ptr, value, numBytes / 4);
        }
    }
}

void hkFreeListAllocator::blockFree(void * p, int numBytes)
{
    if (p)
    {
        m_criticalSection.enter();
        if (numBytes <= 640)
        {
            hkFreeList * fl = m_sizeToFreeList[(numBytes + 16 - 1) >> 4];
            unsigned int oldNumFree = fl->m_numFreeElements;
            fl->free(p);
            unsigned int newNumFree = fl->m_numFreeElements;
            m_totalAvailable += (newNumFree - oldNumFree) * fl->getElementSize();
        }
        else
        {
            m_largeAllocator.free(p);
        }
        m_criticalSection.leave();
    }
}

void hkFreeListAllocator::blockFreeBatch(void ** blocks, int numBlocks, int blockSize)
{
    m_criticalSection.enter();
    if (blockSize <= 640)
    {
        hkFreeList * fl = m_sizeToFreeList[(blockSize + 16 - 1) >> 4];
        unsigned int oldNumFree = fl->m_numFreeElements;
        fl->freeBatch(blocks, numBlocks);
        unsigned int newNumFree = fl->m_numFreeElements;
        m_totalAvailable += (newNumFree - oldNumFree) * fl->getElementSize();
    }
    else
    {
        for (int i = 0; i < numBlocks; ++i)
        {
            void * ptr = blocks[i];
            if (ptr)
            {
                m_largeAllocator.free(ptr);
            }
        }
    }
    m_criticalSection.leave();
}

hkResult hkFreeListAllocator::walkMemory(void (*callback)(void *, unsigned int, hkBool, int, void *), void * userData)
{
    int numBlocks = 0;
    for (int i = 0; i < m_numFreeLists; ++i)
    {
        numBlocks += m_freeLists[i]->getTotalNumBlocks();
    }
    void ** blocks = static_cast<void **>(m_blockServer->criticalAlloc(numBlocks * sizeof(void *)));
    if (!blocks)
    {
        return HK_FAILURE;
    }
    void ** cur = blocks;
    for (int i = 0; i < m_numFreeLists; ++i)
    {
        hkFreeList * freeList = m_freeLists[i];
        int n = freeList->getTotalNumBlocks();
        freeList->getBlocks(cur, n);
        cur += n;
    }
    hkAlgorithm::quickSort(blocks, numBlocks, _comparePointers);
    cur = blocks;
    hkLargeBlockAllocator::Iterator iter = m_largeAllocator.getIterator();
    for (; iter.isValid(); m_largeAllocator.nextBlock(iter))
    {
        void * address = iter.getAddress();
        if (address == *cur)
        {
            ++cur;
        }
        else
        {
            callback(address, iter.getSize(), iter.isInuse(), 0, userData);
        }
    }
    m_blockServer->criticalFree(blocks, numBlocks * sizeof(void *));
    for (int i = 0; i < m_numFreeLists; ++i)
    {
        hkFreeList * freeList = m_freeLists[i];
        freeList->walkMemory(callback, i + 1, userData);
    }
    return HK_SUCCESS;
}

void hkFreeListAllocator::reservePagesFromSystemMemory(int)
{
}

void hkFreeListAllocator::garbageCollect()
{
    m_criticalSection.enter();
    hkBool allDone = false;
    hkBool outOfMemory = false;
    int num = 0;
    do
    {
        allDone = false;
        for (int i = 0; i < m_numFreeLists; ++i)
        {
            hkFreeList * fl = m_freeLists[i];
            unsigned int oldNumFree = fl->m_numFreeElements;
            if (fl->findGarbage() < 0)
            {
                outOfMemory = true;
            }
            if (fl->hasFreeBlocks())
            {
                allDone = true;
            }
            num += fl->freeAllFreeBlocks();
            unsigned int newNumFree = fl->m_numFreeElements;
            m_totalAvailable += (newNumFree - oldNumFree) * fl->getElementSize();
        }
    } while (allDone && outOfMemory);
    if (!m_blockServer->isSingleBlockServer())
    {
        m_largeAllocator.garbageCollect();
    }
    m_criticalSection.leave();
}

void hkFreeListAllocator::incrementalGarbageCollect(int maxBlocks)
{
    m_criticalSection.enter();
    maxBlocks = hkMath::max2(1, maxBlocks);
    int startIndex = m_incrementalFreeListIndex;
    int index = startIndex;
    do
    {
        int count;
        hkFreeList * fl = m_freeLists[index];
        unsigned int oldNumFree = fl->m_numFreeElements;
        if (fl->incrementalFindGarbage(maxBlocks, count))
        {
            index++;
            if (index >= m_numFreeLists)
            {
                index = 0;
            }
        }
        fl->freeAllFreeBlocks();
        maxBlocks -= count;
        unsigned int newNumFree = fl->m_numFreeElements;
        m_totalAvailable += (newNumFree - oldNumFree) * fl->getElementSize();
    } while (maxBlocks > 0 && index != startIndex);
    m_incrementalFreeListIndex = index;
    m_criticalSection.leave();
}

void hkFreeListAllocator::setMemorySoftLimit(unsigned int maxMemory)
{
    hkCriticalSectionLock lock(&m_criticalSection);
    m_softLimit = maxMemory;
}

unsigned int hkFreeListAllocator::getMemorySoftLimit()
{
    return m_softLimit;
}

void hkFreeListAllocator::optimize()
{
    m_criticalSection.enter();
    for (int i = 0; i < m_numFreeLists; ++i)
    {
        hkFreeList * fl = m_freeLists[i];
        unsigned int oldNumFree = fl->m_numFreeElements;
        int found = fl->findGarbage();
        if (found > 0)
        {
            unsigned int blockSize = fl->getBlockSize();
            fl->freeSmallFreeBlocks(blockSize - blockSize / 10);
        }
        unsigned int newNumFree = fl->m_numFreeElements;
        m_totalAvailable += (newNumFree - oldNumFree) * fl->getElementSize();
    }
    m_criticalSection.leave();
}

void hkFreeListAllocator::releaseUnusedPagesToSystemMemory()
{
    garbageCollect();
}

bool hkFreeListAllocator::_hasMemoryAvailable(unsigned int size)
{
    unsigned int allocated = m_largeAllocator.getSumAllocatedSize();
    unsigned int totalAvailable = m_totalAvailable;
    unsigned int numUsed = allocated - totalAvailable;
    m_peakInUse = hkMath::max2(numUsed, m_peakInUse);
    bool ret = numUsed < m_softLimit - size;
    return ret;
}

hkBool hkFreeListAllocator::_comparePointers(void * a, void * b)
{
    return a < b;
}

/* ---------- private code */

/* ---------- reverse engineering */
