/* ---------- headers */

#include "havok\hkbase\hkThreadMemory.h"

#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMath.h"
#include "havok\hkbase\hkMemUtil.h"
#include "havok\hkbase\hkWin32CriticalSection.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkCriticalSection s_debugLock;

void * hkThreadMemory::bufAlloc(int & numElem, int elemSize)
{
    return blockAlloc(numElem * elemSize);
}

void hkThreadMemory::bufFree(void * p, int numElem, int elemSize)
{
    blockFree(p, numElem * elemSize);
}

void * hkThreadMemory::bufRealloc(void * p, int oldNumElem, int & numElem, int elemSize)
{
    void * result = blockAlloc(numElem * elemSize);
    hkMemUtil::memCpy(result, p, hkMath::min2(numElem, oldNumElem) * elemSize);
    blockFree(p, oldNumElem * elemSize);
    return result;
}

void hkThreadMemory::blockAllocBatch(void ** batch, int numBlocks, int blockSize)
{
    if (blockSize <= MEMORY_MAX_SIZE_LARGE_BLOCK)
    {
        for (int i = 0; i < numBlocks; ++i)
            batch[i] = blockAlloc(blockSize);
    }
    else
    {
        m_memory->blockAllocBatch(batch, numBlocks, blockSize);
    }
}

void hkThreadMemory::blockFreeBatch(void ** batch, int numBlocks, int blockSize)
{
    if (blockSize <= MEMORY_MAX_SIZE_LARGE_BLOCK)
    {
        for (int i = 0; i < numBlocks; ++i)
            blockFree(batch[i], blockSize);
    }
    else
    {
        m_memory->blockFreeBatch(batch, numBlocks, blockSize);
    }
}

hkThreadMemory::hkThreadMemory()
{
    initLookupTables();
    setMemory(0);
}

hkThreadMemory::hkThreadMemory(hkMemoryAllocator * allocator)
{
    initLookupTables();
    setMemory(allocator);
}

void hkThreadMemory::getMemoryStatistics(MemoryStatistics & stats)
{
    m_memory->getMemoryStatistics(stats);
}

void hkThreadMemory::initLookupTables()
{
    int i;
    for (i = 0; i <= MEMORY_MAX_SIZE_SMALL_BLOCK / 16; ++i)
    {
        int size = i * 16;
        int row = constSizeToRow(size);
        m_smallSizeToRow[i] = static_cast<signed char>(row);
        m_rowToSize[row] = size;
    }
    for (i = 0; i < MEMORY_MAX_SIZE_LARGE_BLOCK / 1024; ++i)
    {
        int size = (i + 1) * 1024;
        int row = constSizeToRow(size);
        m_largeSizeToRow[i] = row;
        m_rowToSize[row] = size;
    }
}

unsigned int hkThreadMemory::getCachedSizeUnchecked()
{
    unsigned int total = 0;
    for (int i = 0; i < MEMORY_MAX_ALL_ROW; ++i)
    {
        int size = rowToSize(i);
        int count = m_freeLists[i].m_numBlocks;
        total += size * count;
    }
    return total;
}

void hkThreadMemory::setMemory(hkMemoryAllocator * allocator, int maxNumBlocks)
{
    if (allocator)
    {
        m_memory = allocator;
        m_maxNumBlocks = maxNumBlocks;
    }
    else
    {
        m_memory = 0;
    }
}

void hkThreadMemory::releaseCachedMemory()
{
    for (int i = MEMORY_MAX_ALL_ROW - 1; i >= 0; --i)
    {
        if (m_freeLists[i].m_numBlocks)
            clearRow(i);
    }
}

void * hkThreadMemory::onRowEmpty(int row)
{
    __declspec(align(16)) void * batch[BATCH_SIZE];
    if (m_maxNumBlocks == 0)
    {
        return m_memory->blockAlloc(m_rowToSize[row]);
    }
    else
    {
        int count = m_maxNumBlocks < BATCH_SIZE ? m_maxNumBlocks : BATCH_SIZE;
        m_memory->blockAllocBatch(batch, count, m_rowToSize[row]);
        FreeList & freeList = m_freeLists[row];
        for (int i = 1; i < count; ++i)
            freeList.put(batch[i]);
        return batch[0];
    }
}

void hkThreadMemory::onRowFull(int row, void * p)
{
    int size = m_rowToSize[row];
    if (m_maxNumBlocks == 0)
    {
        m_memory->blockFree(p, size);
    }
    else
    {
        FreeList & freeList = m_freeLists[row];
        int count = freeList.m_numBlocks;
        const int numBlocks = m_maxNumBlocks / 2;
        __declspec(align(16)) void * batch[BATCH_SIZE];
        while (count > numBlocks)
        {
            int i;
            int batchSize = count - numBlocks > BATCH_SIZE ? BATCH_SIZE : count - numBlocks;
            for (i = 0; i < batchSize; ++i)
                batch[i] = freeList.get();
            count -= batchSize;
            m_memory->blockFreeBatch(batch, batchSize, size);
        }
        m_freeLists[row].put(p);
    }
}

void hkThreadMemory::clearRow(int row)
{
    int size = m_rowToSize[row];
    FreeList & freeList = m_freeLists[row];
    int count = freeList.m_numBlocks;
    __declspec(align(16)) void * batch[BATCH_SIZE];
    while (count > 0)
    {
        int i;
        int batchSize = count > BATCH_SIZE ? BATCH_SIZE : count;
        for (i = 0; i < batchSize; ++i)
            batch[i] = freeList.get();
        count -= batchSize;
        m_memory->blockFreeBatch(batch, batchSize, size);
    }
}

void * hkThreadMemory::blockAlloc(int numBytes)
{
    if (numBytes <= MEMORY_MAX_SIZE_LARGE_BLOCK)
    {
        int row = getRow(numBytes);
        void * block = m_freeLists[row].get();
        if (block)
            return block;
        return onRowEmpty(row);
    }
    else
    {
        return m_memory->blockAlloc(numBytes);
    }
}

void hkThreadMemory::blockFree(void * p, int numBytes)
{
    if (p)
    {
        if (numBytes <= MEMORY_MAX_SIZE_LARGE_BLOCK)
        {
            int row = getRow(numBytes);
            if (m_freeLists[row].m_numBlocks >= m_maxNumBlocks)
                onRowFull(row, p);
            else
                m_freeLists[row].put(p);
        }
        else
        {
            m_memory->blockFree(p, numBytes);
        }
    }
}

bool hkThreadMemory::canAllocTotal(int numBytes)
{
    return m_memory->canAllocTotal(numBytes);
}

int hkThreadMemory::getAllocatedSize(void const * p, int numBytes)
{
    if (numBytes <= MEMORY_MAX_SIZE_LARGE_BLOCK)
    {
        int row = getRow(numBytes);
        numBytes = m_rowToSize[row];
    }
    return m_memory->getAllocatedSize(p, numBytes);
}

hkThreadMemory::FreeList::FreeList()
    : m_first(0)
    , m_numBlocks(0)
{
}

int hkThreadMemory::constSizeToRow(int size)
{
    if (!(size <= hkThreadMemory::MEMORY_MAX_SIZE_LARGE_BLOCK))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x2a4ab5b6,
            "size <= hkThreadMemory::MEMORY_MAX_SIZE_LARGE_BLOCK",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Memory/Allocator/Thread/hkThreadMemory.inl", 23))
            __debugbreak();
    }
    if (!(hkThreadMemory::MEMORY_MAX_ALL_ROW == 17))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x5dee00b2,
            "hkThreadMemory::MEMORY_MAX_ALL_ROW == 17",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Memory/Allocator/Thread/hkThreadMemory.inl", 24))
            __debugbreak();
    }

    if (size <= 16) return 1;
    else if (size <= 32) return 2;
    else if (size <= 48) return 3;
    else if (size <= 64) return 4;
    else if (size <= 96) return 5;
    else if (size <= 128) return 6;
    else if (size <= 160) return 7;
    else if (size <= 192) return 8;
    else if (size <= 256) return 9;
    else if (size <= 320) return 10;
    else if (size <= 512) return 11;
    else if (size <= 640) return 12;
    else if (size <= 1024) return 13;
    else if (size <= 2048) return 14;
    else if (size <= 4096) return 15;
    else if (size <= 8192) return 16;
    else
    {
        __debugbreak();
        return -1;
    }
}

int hkThreadMemory::rowToSize(int row) const
{
    return m_rowToSize[row];
}

void hkThreadMemory::FreeList::put(void * p)
{
    ++m_numBlocks;
    Block * block = static_cast<Block *>(p);
    block->m_next = m_first;
    m_first = block;
}

void * hkThreadMemory::FreeList::get()
{
    Block * block = m_first;
    if (block)
    {
        --m_numBlocks;
        m_first = m_first->m_next;
        return block;
    }
    return 0;
}

int hkThreadMemory::getRow(int size) const
{
    return size <= MEMORY_MAX_SIZE_SMALL_BLOCK
        ? m_smallSizeToRow[(size + 15) >> 4]
        : m_largeSizeToRow[(size - 1) >> 10];
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkThreadMemory::`RTTI Complete Object Locator'; // "??_R4hkThreadMemory@@6B@"
// hkThreadMemory::`RTTI Class Hierarchy Descriptor'; // "??_R3hkThreadMemory@@8"
// hkThreadMemory::`RTTI Base Class Array'; // "??_R2hkThreadMemory@@8"
// hkThreadMemory::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkThreadMemory@@8"
// class hkThreadMemory::`RTTI Type Descriptor'; // "??_R0?AVhkThreadMemory@@@8"
// class hkCriticalSection s_debugLock; // "?s_debugLock@@3VhkCriticalSection@@A"

// public: virtual void * hkThreadMemory::bufAlloc(int &, int);
// public: virtual void hkThreadMemory::bufFree(void *, int, int);
// public: virtual void * hkThreadMemory::bufRealloc(void *, int, int &, int);
// public: virtual void hkThreadMemory::blockAllocBatch(void **, int, int);
// public: virtual void hkThreadMemory::blockFreeBatch(void **, int, int);
// public: hkThreadMemory::hkThreadMemory(void);
// public: hkThreadMemory::hkThreadMemory(class hkMemoryAllocator *);
// public: virtual void hkThreadMemory::getMemoryStatistics(struct hkMemoryAllocator::MemoryStatistics &);
// protected: void hkThreadMemory::initLookupTables(void);
// public: unsigned int hkThreadMemory::getCachedSizeUnchecked(void);
// public: void hkThreadMemory::setMemory(class hkMemoryAllocator *, int);
// public: virtual void hkThreadMemory::releaseCachedMemory(void);
// protected: void * hkThreadMemory::onRowEmpty(int);
// protected: void hkThreadMemory::onRowFull(int, void *);
// protected: void hkThreadMemory::clearRow(int);
// public: virtual void * hkThreadMemory::blockAlloc(int);
// public: virtual void hkThreadMemory::blockFree(void *, int);
// public: virtual bool hkThreadMemory::canAllocTotal(int);
// public: virtual int hkThreadMemory::getAllocatedSize(void const *, int);
// public: hkThreadMemory::FreeList::FreeList(void);
// public: static int hkThreadMemory::constSizeToRow(int);
// public: int hkThreadMemory::rowToSize(int) const;
// public: void hkThreadMemory::FreeList::put(void *);
// public: void * hkThreadMemory::FreeList::get(void);
// public: int hkThreadMemory::getRow(int) const;
// void s_debugLock::`dynamic atexit destructor'(void);

//public: virtual void * hkThreadMemory::bufAlloc(int &, int)
//{
//    mangled_ppc("?bufAlloc@hkThreadMemory@@UAAPAXAAHH@Z");
//};

//public: virtual void hkThreadMemory::bufFree(void *, int, int)
//{
//    mangled_ppc("?bufFree@hkThreadMemory@@UAAXPAXHH@Z");
//};

//public: virtual void * hkThreadMemory::bufRealloc(void *, int, int &, int)
//{
//    mangled_ppc("?bufRealloc@hkThreadMemory@@UAAPAXPAXHAAHH@Z");
//};

//public: virtual void hkThreadMemory::blockAllocBatch(void **, int, int)
//{
//    mangled_ppc("?blockAllocBatch@hkThreadMemory@@UAAXPAPAXHH@Z");
//};

//public: virtual void hkThreadMemory::blockFreeBatch(void **, int, int)
//{
//    mangled_ppc("?blockFreeBatch@hkThreadMemory@@UAAXPAPAXHH@Z");
//};

//public: hkThreadMemory::hkThreadMemory(void)
//{
//    mangled_ppc("??0hkThreadMemory@@QAA@XZ");
//};

//public: hkThreadMemory::hkThreadMemory(class hkMemoryAllocator *)
//{
//    mangled_ppc("??0hkThreadMemory@@QAA@PAVhkMemoryAllocator@@@Z");
//};

//public: virtual void hkThreadMemory::getMemoryStatistics(struct hkMemoryAllocator::MemoryStatistics &)
//{
//    mangled_ppc("?getMemoryStatistics@hkThreadMemory@@UAAXAAUMemoryStatistics@hkMemoryAllocator@@@Z");
//};

//protected: void hkThreadMemory::initLookupTables(void)
//{
//    mangled_ppc("?initLookupTables@hkThreadMemory@@IAAXXZ");
//};

//public: unsigned int hkThreadMemory::getCachedSizeUnchecked(void)
//{
//    mangled_ppc("?getCachedSizeUnchecked@hkThreadMemory@@QAAIXZ");
//};

//public: void hkThreadMemory::setMemory(class hkMemoryAllocator *, int)
//{
//    mangled_ppc("?setMemory@hkThreadMemory@@QAAXPAVhkMemoryAllocator@@H@Z");
//};

//public: virtual void hkThreadMemory::releaseCachedMemory(void)
//{
//    mangled_ppc("?releaseCachedMemory@hkThreadMemory@@UAAXXZ");
//};

//protected: void * hkThreadMemory::onRowEmpty(int)
//{
//    mangled_ppc("?onRowEmpty@hkThreadMemory@@IAAPAXH@Z");
//};

//protected: void hkThreadMemory::onRowFull(int, void *)
//{
//    mangled_ppc("?onRowFull@hkThreadMemory@@IAAXHPAX@Z");
//};

//protected: void hkThreadMemory::clearRow(int)
//{
//    mangled_ppc("?clearRow@hkThreadMemory@@IAAXH@Z");
//};

//public: virtual void * hkThreadMemory::blockAlloc(int)
//{
//    mangled_ppc("?blockAlloc@hkThreadMemory@@UAAPAXH@Z");
//};

//public: virtual void hkThreadMemory::blockFree(void *, int)
//{
//    mangled_ppc("?blockFree@hkThreadMemory@@UAAXPAXH@Z");
//};

//public: virtual bool hkThreadMemory::canAllocTotal(int)
//{
//    mangled_ppc("?canAllocTotal@hkThreadMemory@@UAA_NH@Z");
//};

//public: virtual int hkThreadMemory::getAllocatedSize(void const *, int)
//{
//    mangled_ppc("?getAllocatedSize@hkThreadMemory@@UAAHPBXH@Z");
//};

//public: hkThreadMemory::FreeList::FreeList(void)
//{
//    mangled_ppc("??0FreeList@hkThreadMemory@@QAA@XZ");
//};

//public: static int hkThreadMemory::constSizeToRow(int)
//{
//    mangled_ppc("?constSizeToRow@hkThreadMemory@@SAHH@Z");
//};

//public: int hkThreadMemory::rowToSize(int) const
//{
//    mangled_ppc("?rowToSize@hkThreadMemory@@QBAHH@Z");
//};

//public: void hkThreadMemory::FreeList::put(void *)
//{
//    mangled_ppc("?put@FreeList@hkThreadMemory@@QAAXPAX@Z");
//};

//public: void * hkThreadMemory::FreeList::get(void)
//{
//    mangled_ppc("?get@FreeList@hkThreadMemory@@QAAPAXXZ");
//};

//public: int hkThreadMemory::getRow(int) const
//{
//    mangled_ppc("?getRow@hkThreadMemory@@QBAHH@Z");
//};

//void s_debugLock::`dynamic atexit destructor'(void)
//{
//    mangled_ppc("??__Fs_debugLock@@YAXXZ");
//};

