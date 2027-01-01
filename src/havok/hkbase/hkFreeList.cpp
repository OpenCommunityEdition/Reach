/* ---------- headers */

#include "havok\hkbase\hkFreeList.h"

#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkError.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Memory\\Allocator\\FreeList\\hkFreeList.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkFreeList::hkFreeList(unsigned int elementSize, unsigned int align, unsigned int blockSize, hkFreeListAllocatorServer * memoryServer)
{
    _init(elementSize, align, blockSize, memoryServer);
}

hkFreeList::hkFreeList()
{
    m_free = HK_NULL;
    m_blocks = HK_NULL;
    m_freeBlocks = HK_NULL;
    m_blockSize = 0;
    m_alignment = 0;
    m_top = HK_NULL;
    m_blockEnd = HK_NULL;
    m_numFreeElements = 0;
    m_totalNumElements = 0;
    m_memoryServer = HK_NULL;
    m_elementSize = 0;
    m_bestBlockSize = 0;
}

void hkFreeList::_init(unsigned int elementSize, unsigned int align, unsigned int blockSize, hkFreeListAllocatorServer * memoryServer)
{
    m_free = HK_NULL;
    m_blocks = HK_NULL;
    m_freeBlocks = HK_NULL;
    m_blockSize = blockSize;
    m_alignment = align;
    m_top = HK_NULL;
    m_blockEnd = HK_NULL;
    m_numFreeElements = 0;
    m_totalNumElements = 0;
    m_memoryServer = memoryServer;
#line 59
    HK_ASSERT(0x324ab235, align >= sizeof(Element));
    HK_ASSERT(0x324ac243, memoryServer);
    m_lastIncrementalBlock = HK_NULL;
    if (elementSize < align)
        elementSize = align;
    else
        elementSize = (elementSize + align - 1) & ~(align - 1);
    m_elementSize = elementSize;
    m_bestBlockSize = bestBlockSize(4080, m_alignment);
}

void hkFreeList::init(unsigned int elementSize, unsigned int align, unsigned int blockSize, hkFreeListAllocatorServer * memoryServer)
{
    freeAllMemory();
    _init(elementSize, align, blockSize, memoryServer);
}

hkBool hkFreeList::_checkFreeBlocks()
{
    Element * elem = m_free;
    while (elem)
    {
        char * ptr = reinterpret_cast<char *>(elem);
        if (reinterpret_cast<hkUlong>(ptr) & (m_alignment - 1))
            return false;
        hkBool found = false;
        Block * block = m_blocks;
        while (block)
        {
            if (!m_memoryServer->isValidAlloc(block))
                return false;
            char * start = block->m_start;
            int numElements = block->m_numElements;
            char * end = start + m_elementSize * numElements;
            if (ptr >= start && ptr < end)
            {
                if ((ptr - start) % m_elementSize)
                    return false;
                found = true;
                break;
            }
            block = block->m_next;
        }
        if (!found)
            return false;
        elem = elem->m_next;
    }
    return true;
}

int hkFreeList::_freeBlocks(Block * block)
{
    int count = 0;
    while (block)
    {
        ++count;
        m_totalNumElements -= block->m_numElements;
        m_numFreeElements -= block->m_numElements;
        Block * next = block->m_next;
        m_memoryServer->free(block);
        block = next;
    }
    return count;
}

void hkFreeList::freeAllMemory()
{
    _freeBlocks(m_blocks);
    m_blocks = HK_NULL;
    _freeBlocks(m_freeBlocks);
    m_freeBlocks = HK_NULL;
    m_free = HK_NULL;
    m_blockSize = 0;
    m_numFreeElements = 0;
    m_totalNumElements = 0;
    m_top = HK_NULL;
    m_blockEnd = HK_NULL;
    m_lastIncrementalBlock = HK_NULL;
}

int hkFreeList::_calcBlockFree(Block * block)
{
    hkLocalBuffer<Element *> elements(block->m_numElements, HK_NULL);
    int numElements = 0;
    char * begin = block->m_start;
    char * blockEnd = begin + block->m_numElements * m_elementSize;
    Element ** prev = &m_free;
    Element * next = m_free;
    while (next)
    {
        char * address = reinterpret_cast<char *>(next);
        if (address >= begin && address < blockEnd)
        {
            elements[numElements++] = next;
            *prev = next->m_next;
            next = next->m_next;
        }
        else
        {
            prev = &next->m_next;
            next = next->m_next;
        }
    }
    if (m_top >= begin && m_top < blockEnd)
    {
        int remaining = (m_blockEnd - m_top) / m_elementSize;
        if (remaining + numElements == block->m_numElements)
        {
            m_top = HK_NULL;
            m_blockEnd = HK_NULL;
            return 1;
        }
    }
    else if (numElements == block->m_numElements)
        return 1;
    if (numElements > 0)
    {
        if (numElements > 1)
            hkAlgorithm::quickSort(elements.begin(), numElements, _compareElements);
        Element * last = elements[0];
        for (int i = 1; i < numElements; ++i)
        {
            Element * next = elements[i];
            last->m_next = next;
            last = next;
        }
        elements[numElements - 1]->m_next = m_free;
        m_free = elements[0];
    }
    return 0;
}

hkBool hkFreeList::incrementalFindGarbage(int maxBlocks, int & numBlocks)
{
    int count = 0;
    while (count < maxBlocks)
    {
        if (m_lastIncrementalBlock)
        {
            Block * block = m_lastIncrementalBlock->m_next;
            if (!block)
            {
                numBlocks = count;
                m_lastIncrementalBlock = HK_NULL;
                return true;
            }
            if (_calcBlockFree(block))
            {
                m_lastIncrementalBlock->m_next = block->m_next;
                block->m_next = m_freeBlocks;
                m_freeBlocks = block;
            }
            else
                m_lastIncrementalBlock = block;
        }
        else
        {
            if (!m_blocks)
            {
                numBlocks = count;
                m_lastIncrementalBlock = HK_NULL;
                return true;
            }
            Block * block = m_blocks;
            if (_calcBlockFree(block))
            {
                m_blocks = block->m_next;
                block->m_next = m_freeBlocks;
                m_freeBlocks = block;
            }
            else
                m_lastIncrementalBlock = block;
        }
        ++count;
    }
    numBlocks = count;
    return m_lastIncrementalBlock == HK_NULL;
}

unsigned int hkFreeList::_calcNumFreeElements() const
{
    unsigned int count = 0;
    Element * elem = m_free;
    while (elem)
    {
        ++count;
        elem = elem->m_next;
    }
    count += (m_blockEnd - m_top) / m_elementSize;
    Block * block = m_freeBlocks;
    while (block)
    {
        count += block->m_numElements;
        block = block->m_next;
    }
    return count;
}

unsigned int hkFreeList::_calcTotalNumElements(Block * block)
{
    unsigned int count = 0;
    while (block)
    {
        count += block->m_numElements;
        block = block->m_next;
    }
    return count;
}

unsigned int hkFreeList::_calculateBlockAllocatedSize(Block * block)
{
    unsigned int size = 0;
    while (block)
    {
        size += m_memoryServer->getAllocatedSize(block, block->m_size);
        block = block->m_next;
    }
    return size;
}

unsigned int hkFreeList::_calcTotalNumElements() const
{
    return _calcTotalNumElements(m_blocks) + _calcTotalNumElements(m_freeBlocks);
}

int hkFreeList::findGarbage()
{
    if (!m_blocks)
        return 0;
    unsigned int numBlocks = 0;
    {
        Block * block = m_blocks;
        while (block)
        {
            ++numBlocks;
            block = block->m_next;
        }
    }
    Block ** blocks = static_cast<Block **>(m_memoryServer->criticalAlloc(numBlocks * sizeof(Block *)));
    if (!blocks)
        return -1;
    {
        Block * block = m_blocks;
        int i = 0;
        while (block)
        {
            blocks[i] = block;
            ++i;
            block = block->m_next;
        }
    }
    hkAlgorithm::quickSort(blocks, numBlocks, _compareBlocks);

    int numElements = (m_blockEnd - m_top) / m_elementSize;
    {
        Element * freeElem = m_free;
        while (freeElem)
        {
            ++numElements;
            freeElem = freeElem->m_next;
        }
    }
    Element ** elements = static_cast<Element **>(m_memoryServer->criticalAlloc(numElements * sizeof(Element *)));
    if (!elements)
    {
        m_memoryServer->criticalFree(blocks, numBlocks * sizeof(Block *));
        return -1;
    }
    {
        Element * freeElem = m_free;
        int i = 0;
        while (freeElem)
        {
            elements[i] = freeElem;
            ++i;
            freeElem = freeElem->m_next;
        }
        {
            char * ptr = m_top;
            while (ptr < m_blockEnd)
            {
                elements[i] = reinterpret_cast<Element *>(ptr);
                ++i;
                ptr += m_elementSize;
            }
        }
    }
    m_blockEnd = HK_NULL;
    m_top = HK_NULL;
    hkAlgorithm::quickSort(elements, numElements, _compareElements);

    Element ** freeElems = elements;
    Element ** last = elements + numElements;
    int released = 0;
    for (unsigned int i = 0; i < numBlocks && freeElems < last; ++i)
    {
        Block * block = blocks[i];
        int numElems = block->m_numElements;
        char * ptr = block->m_start;
        char * blockEnd = ptr + numElems * m_elementSize;
        while (freeElems < last && ptr == reinterpret_cast<char *>(*freeElems) && ptr < blockEnd)
        {
            ptr += m_elementSize;
            ++freeElems;
        }
        if (ptr == blockEnd)
        {
            ++released;
            block->m_next = m_freeBlocks;
            m_freeBlocks = block;
            blocks[i] = HK_NULL;
            Element ** first = freeElems - numElems;
            while (first < freeElems)
            {
                *first = HK_NULL;
                ++first;
            }
        }
        else
        {
            while (freeElems < last && reinterpret_cast<char *>(*freeElems) < blockEnd)
                ++freeElems;
        }
    }

    {
        Block ** prev = &m_blocks;
        for (unsigned int i = 0; i < numBlocks; ++i)
        {
            Block * block = blocks[i];
            if (block)
            {
                *prev = block;
                prev = &block->m_next;
            }
        }
        *prev = HK_NULL;
    }
    {
        Element ** prev = &m_free;
        for (freeElems = elements; freeElems < last; ++freeElems)
        {
            Element * freeElem = *freeElems;
            if (freeElem)
            {
                *prev = freeElem;
                prev = &freeElem->m_next;
            }
        }
        *prev = HK_NULL;
    }
    m_memoryServer->criticalFree(elements, numElements * sizeof(Element *));
    m_memoryServer->criticalFree(blocks, numBlocks * sizeof(Block *));
    m_lastIncrementalBlock = HK_NULL;
    return released;
}

void hkFreeList::_walkMemoryBlockList(Block * block, MemoryWalkCallback callback, int pool, void * param)
{
    for (; block; block = block->m_next)
    {
        char * ptr = block->m_start;
        char * end = ptr + block->m_numElements * m_elementSize;
        while (ptr < end)
        {
            callback(ptr, m_elementSize, false, pool, param);
            ptr += m_elementSize;
        }
    }
}

void hkFreeList::walkMemory(MemoryWalkCallback callback, int pool, void * param)
{
#line 616
    HK_ASSERT(0x00342434, _calcNumFreeElements() == m_numFreeElements && _calcTotalNumElements() == m_totalNumElements);
    _walkMemoryBlockList(m_freeBlocks, callback, pool, param);
    if (!m_blocks && !m_free)
    {
#line 623
        HK_ASSERT(0x00f23434, m_top == m_blockEnd);
        HK_ASSERT(0x00f23434, m_numFreeElements == m_totalNumElements);
        return;
    }
    unsigned int numBlocks = 0;
    {
        Block * block = m_blocks;
        while (block)
        {
            ++numBlocks;
            block = block->m_next;
        }
    }
    Block ** blocks = static_cast<Block **>(m_memoryServer->criticalAlloc(numBlocks * sizeof(Block *)));
    if (!blocks)
        return;
    {
        Block * block = m_blocks;
        int i = 0;
        while (block)
        {
            blocks[i] = block;
            ++i;
            block = block->m_next;
        }
    }
    hkAlgorithm::quickSort(blocks, numBlocks, _compareBlocks);

    int numElements = (m_blockEnd - m_top) / m_elementSize;
    {
        Element * freeElem = m_free;
        while (freeElem)
        {
            ++numElements;
            freeElem = freeElem->m_next;
        }
    }
    Element ** elements = static_cast<Element **>(m_memoryServer->criticalAlloc(numElements * sizeof(Element *)));
    if (!elements)
    {
        m_memoryServer->free(blocks);
        return;
    }
    {
        Element * freeElem = m_free;
        int i = 0;
        while (freeElem)
        {
            elements[i] = freeElem;
            ++i;
            freeElem = freeElem->m_next;
        }
        {
            char * ptr = m_top;
            while (ptr < m_blockEnd)
            {
                elements[i] = reinterpret_cast<Element *>(ptr);
                ++i;
                ptr += m_elementSize;
            }
        }
    }
    hkAlgorithm::quickSort(elements, numElements, _compareElements);

    Element ** freeElems = elements;
    Element ** last = elements + numElements;
    for (unsigned int i = 0; i < numBlocks && freeElems < last; ++i)
    {
        Block * block = blocks[i];
        int numElems = block->m_numElements;
        char * ptr = block->m_start;
        char * blockEnd = ptr + numElems * m_elementSize;
        while (ptr < blockEnd)
        {
            if (ptr == reinterpret_cast<char *>(*freeElems))
            {
                callback(ptr, m_elementSize, false, pool, param);
                ++freeElems;
            }
            else
                callback(ptr, m_elementSize, true, pool, param);
            ptr += m_elementSize;
        }
    }
    m_memoryServer->criticalFree(elements, numElements * sizeof(Element *));
    m_memoryServer->criticalFree(blocks, numBlocks * sizeof(Block *));
}

int hkFreeList::freeAllFreeBlocks()
{
    int count = _freeBlocks(m_freeBlocks);
    m_freeBlocks = HK_NULL;
    return count;
}

void hkFreeList::freeSmallFreeBlocks(unsigned int size)
{
    Block ** prev = &m_freeBlocks;
    Block * cur = m_freeBlocks;
    while (cur)
    {
        if (cur->m_size <= size)
        {
            Block * next = cur->m_next;
            *prev = next;
            m_totalNumElements -= cur->m_numElements;
            m_numFreeElements -= cur->m_numElements;
            m_memoryServer->free(cur);
            cur = next;
            continue;
        }
        prev = &cur->m_next;
        cur = cur->m_next;
    }
}

void * hkFreeList::addSpace()
{
    if (m_freeBlocks)
    {
        Block * block = m_freeBlocks;
        m_freeBlocks = block->m_next;
        _addBlockElements(block);
        block->m_next = m_blocks;
        m_blocks = block;
        --m_numFreeElements;
        char * result = m_top;
        m_top += m_elementSize;
        return result;
    }
    if (m_blockSize <= 0)
    {
#line 802
        HK_ASSERT2(0x324a2434, m_elementSize > 0, "The freelist probably has not been initialized - either in init or ctor.");
        unsigned int count = 256 / m_elementSize;
        count = count < 1 ? 1 : count;
        m_blockSize = bestBlockSize(count * m_elementSize, m_alignment);
    }
    else if (m_blockSize < m_bestBlockSize)
    {
        unsigned int count = m_blockSize / m_elementSize;
        if (count < 8)
            count = 8;
        else
            count += count >> 1;
        m_blockSize = bestBlockSize(count * m_elementSize, m_alignment);
    }

    Block * block = static_cast<Block *>(m_memoryServer->alloc(m_blockSize));
    if (!block)
        return HK_NULL;
    block->m_size = m_memoryServer->getAllocatedSize(block, m_blockSize);
    block->m_start = reinterpret_cast<char *>((reinterpret_cast<hkUlong>(block + 1) + m_alignment - 1) & ~(m_alignment - 1));
    block->m_numElements = (reinterpret_cast<char *>(block) + block->m_size - block->m_start) / m_elementSize;
    _addBlockElements(block);
    block->m_next = m_blocks;
    m_blocks = block;
    m_totalNumElements += block->m_numElements;
    m_numFreeElements += block->m_numElements - 1;
    char * result = m_top;
    m_top += m_elementSize;
    return result;
}

unsigned int hkFreeList::bestBlockSize(unsigned int size, unsigned int alignment)
{
    if (alignment <= 16)
        return size + sizeof(Block);
    return (alignment - 16) + sizeof(Block) + size;
}

void hkFreeList::freeAll()
{
    m_numFreeElements = m_totalNumElements;
    if (!m_blocks)
        return;
    m_free = HK_NULL;
    Block * last = m_blocks;
    while (last->m_next)
        last = last->m_next;
    last->m_next = m_freeBlocks;
    m_freeBlocks = m_blocks;
    m_blocks = HK_NULL;
    m_top = HK_NULL;
    m_blockEnd = HK_NULL;
    m_lastIncrementalBlock = HK_NULL;
}

void hkFreeList::calculateStatistics(hkMemoryAllocator::MemoryStatistics & stats)
{
    stats.m_allocated = _calculateBlockAllocatedSize(m_blocks) + _calculateBlockAllocatedSize(m_freeBlocks);
    unsigned int numFree = getNumFreeElements();
    unsigned int total = getTotalNumElements();
    stats.m_available = numFree * m_elementSize;
    stats.m_inUse = (total - numFree) * m_elementSize;
    stats.m_largestBlock = m_elementSize;
    stats.m_totalAvailable = stats.m_available;
}

void hkFreeList::getBlocks(void ** blocks, int numBlocks)
{
#line 933
    HK_ASSERT(0x03243242, getTotalNumBlocks() == numBlocks);
    Block * block = m_blocks;
    while (block)
    {
        *blocks = block;
        ++blocks;
        block = block->m_next;
    }
    block = m_freeBlocks;
    while (block)
    {
        *blocks = block;
        ++blocks;
        block = block->m_next;
    }
}

hkBool hkFreeList::_compareElements(Element const * a, Element const * b)
{
    return a < b;
}

hkBool hkFreeList::_compareBlocks(Block const * a, Block const * b)
{
    return a < b;
}

void hkFreeList::_addBlockElements(Block * block)
{
    m_top = block->m_start;
    m_blockEnd = block->m_start + block->m_numElements * m_elementSize;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkFreeList::hkFreeList(unsigned int, unsigned int, unsigned int, class hkFreeListAllocatorServer *);
// public: hkFreeList::hkFreeList(void);
// protected: void hkFreeList::_init(unsigned int, unsigned int, unsigned int, class hkFreeListAllocatorServer *);
// public: void hkFreeList::init(unsigned int, unsigned int, unsigned int, class hkFreeListAllocatorServer *);
// protected: class hkBool hkFreeList::_checkFreeBlocks(void);
// protected: int hkFreeList::_freeBlocks(struct hkFreeList::Block *);
// public: void hkFreeList::freeAllMemory(void);
// protected: int hkFreeList::_calcBlockFree(struct hkFreeList::Block *);
// public: class hkBool hkFreeList::incrementalFindGarbage(int, int &);
// protected: unsigned int hkFreeList::_calcNumFreeElements(void) const;
// protected: static unsigned int hkFreeList::_calcTotalNumElements(struct hkFreeList::Block *);
// protected: unsigned int hkFreeList::_calculateBlockAllocatedSize(struct hkFreeList::Block *);
// protected: unsigned int hkFreeList::_calcTotalNumElements(void) const;
// public: int hkFreeList::findGarbage(void);
// protected: void hkFreeList::_walkMemoryBlockList(struct hkFreeList::Block *, void (*)(void *, unsigned int, class hkBool, int, void *), int, void *);
// public: void hkFreeList::walkMemory(void (*)(void *, unsigned int, class hkBool, int, void *), int, void *);
// public: int hkFreeList::freeAllFreeBlocks(void);
// public: void hkFreeList::freeSmallFreeBlocks(unsigned int);
// protected: void * hkFreeList::addSpace(void);
// public: static unsigned int hkFreeList::bestBlockSize(unsigned int, unsigned int);
// public: void hkFreeList::freeAll(void);
// public: void hkFreeList::calculateStatistics(struct hkMemoryAllocator::MemoryStatistics &);
// public: void hkFreeList::getBlocks(void **, int);
// protected: static class hkBool hkFreeList::_compareElements(struct hkFreeList::Element const *, struct hkFreeList::Element const *);
// protected: static class hkBool hkFreeList::_compareBlocks(struct hkFreeList::Block const *, struct hkFreeList::Block const *);
// protected: void hkFreeList::_addBlockElements(struct hkFreeList::Block *);
// public: struct hkFreeList::Element *& hkFixedArray<struct hkFreeList::Element *>::operator[](int);
// public: struct hkFreeList::Element ** hkFixedArray<struct hkFreeList::Element *>::begin(void);
// public: hkLocalBuffer<struct hkFreeList::Element *>::hkLocalBuffer<struct hkFreeList::Element *>(int, char const *);
// public: hkLocalBuffer<struct hkFreeList::Element *>::~hkLocalBuffer<struct hkFreeList::Element *>(void);
// void hkAlgorithm::quickSort<struct hkFreeList::Element *, class hkBool (*)(struct hkFreeList::Element const *, struct hkFreeList::Element *)>(struct hkFreeList::Element **, int, class hkBool (*)(struct hkFreeList::Element const *, struct hkFreeList::Element const *));
// void hkAlgorithm::quickSort<struct hkFreeList::Block *, class hkBool (*)(struct hkFreeList::Block const *, struct hkFreeList::Block *)>(struct hkFreeList::Block **, int, class hkBool (*)(struct hkFreeList::Block const *, struct hkFreeList::Block const *));
// protected: hkFixedArray<struct hkFreeList::Element *>::hkFixedArray<struct hkFreeList::Element *>(void);
// public: void hkPadSpu<struct hkFreeList::Element **>::operator=(struct hkFreeList::Element **);
// public: struct hkFreeList::Element ** hkPadSpu<struct hkFreeList::Element **>::val(void) const;
// public: struct hkFreeList::Element ** hkPadSpu<struct hkFreeList::Element **>::operator struct hkFreeList::Element **(void) const;
// public: hkPadSpu<struct hkFreeList::Element **>::hkPadSpu<struct hkFreeList::Element **>(void);
// struct hkFreeList::Element ** hkAllocateStack<struct hkFreeList::Element *>(int, char const *);
// void hkDeallocateStack<struct hkFreeList::Element *>(struct hkFreeList::Element **);
// void hkAlgorithm::quickSortRecursive<struct hkFreeList::Element *, class hkBool (*)(struct hkFreeList::Element const *, struct hkFreeList::Element *)>(struct hkFreeList::Element **, int, int, class hkBool (*)(struct hkFreeList::Element const *, struct hkFreeList::Element const *));
// void hkAlgorithm::quickSortRecursive<struct hkFreeList::Block *, class hkBool (*)(struct hkFreeList::Block const *, struct hkFreeList::Block *)>(struct hkFreeList::Block **, int, int, class hkBool (*)(struct hkFreeList::Block const *, struct hkFreeList::Block const *));

//public: hkFreeList::hkFreeList(unsigned int, unsigned int, unsigned int, class hkFreeListAllocatorServer *)
//{
//    mangled_ppc("??0hkFreeList@@QAA@IIIPAVhkFreeListAllocatorServer@@@Z");
//};

//public: hkFreeList::hkFreeList(void)
//{
//    mangled_ppc("??0hkFreeList@@QAA@XZ");
//};

//protected: void hkFreeList::_init(unsigned int, unsigned int, unsigned int, class hkFreeListAllocatorServer *)
//{
//    mangled_ppc("?_init@hkFreeList@@IAAXIIIPAVhkFreeListAllocatorServer@@@Z");
//};

//public: void hkFreeList::init(unsigned int, unsigned int, unsigned int, class hkFreeListAllocatorServer *)
//{
//    mangled_ppc("?init@hkFreeList@@QAAXIIIPAVhkFreeListAllocatorServer@@@Z");
//};

//protected: class hkBool hkFreeList::_checkFreeBlocks(void)
//{
//    mangled_ppc("?_checkFreeBlocks@hkFreeList@@IAA?AVhkBool@@XZ");
//};

//protected: int hkFreeList::_freeBlocks(struct hkFreeList::Block *)
//{
//    mangled_ppc("?_freeBlocks@hkFreeList@@IAAHPAUBlock@1@@Z");
//};

//public: void hkFreeList::freeAllMemory(void)
//{
//    mangled_ppc("?freeAllMemory@hkFreeList@@QAAXXZ");
//};

//protected: int hkFreeList::_calcBlockFree(struct hkFreeList::Block *)
//{
//    mangled_ppc("?_calcBlockFree@hkFreeList@@IAAHPAUBlock@1@@Z");
//};

//public: class hkBool hkFreeList::incrementalFindGarbage(int, int &)
//{
//    mangled_ppc("?incrementalFindGarbage@hkFreeList@@QAA?AVhkBool@@HAAH@Z");
//};

//protected: unsigned int hkFreeList::_calcNumFreeElements(void) const
//{
//    mangled_ppc("?_calcNumFreeElements@hkFreeList@@IBAIXZ");
//};

//protected: static unsigned int hkFreeList::_calcTotalNumElements(struct hkFreeList::Block *)
//{
//    mangled_ppc("?_calcTotalNumElements@hkFreeList@@KAIPAUBlock@1@@Z");
//};

//protected: unsigned int hkFreeList::_calculateBlockAllocatedSize(struct hkFreeList::Block *)
//{
//    mangled_ppc("?_calculateBlockAllocatedSize@hkFreeList@@IAAIPAUBlock@1@@Z");
//};

//protected: unsigned int hkFreeList::_calcTotalNumElements(void) const
//{
//    mangled_ppc("?_calcTotalNumElements@hkFreeList@@IBAIXZ");
//};

//public: int hkFreeList::findGarbage(void)
//{
//    mangled_ppc("?findGarbage@hkFreeList@@QAAHXZ");
//};

//protected: void hkFreeList::_walkMemoryBlockList(struct hkFreeList::Block *, void (*)(void *, unsigned int, class hkBool, int, void *), int, void *)
//{
//    mangled_ppc("?_walkMemoryBlockList@hkFreeList@@IAAXPAUBlock@1@P6AXPAXIVhkBool@@H1@ZH1@Z");
//};

//public: void hkFreeList::walkMemory(void (*)(void *, unsigned int, class hkBool, int, void *), int, void *)
//{
//    mangled_ppc("?walkMemory@hkFreeList@@QAAXP6AXPAXIVhkBool@@H0@ZH0@Z");
//};

//public: int hkFreeList::freeAllFreeBlocks(void)
//{
//    mangled_ppc("?freeAllFreeBlocks@hkFreeList@@QAAHXZ");
//};

//public: void hkFreeList::freeSmallFreeBlocks(unsigned int)
//{
//    mangled_ppc("?freeSmallFreeBlocks@hkFreeList@@QAAXI@Z");
//};

//protected: void * hkFreeList::addSpace(void)
//{
//    mangled_ppc("?addSpace@hkFreeList@@IAAPAXXZ");
//};

//public: static unsigned int hkFreeList::bestBlockSize(unsigned int, unsigned int)
//{
//    mangled_ppc("?bestBlockSize@hkFreeList@@SAIII@Z");
//};

//public: void hkFreeList::freeAll(void)
//{
//    mangled_ppc("?freeAll@hkFreeList@@QAAXXZ");
//};

//public: void hkFreeList::calculateStatistics(struct hkMemoryAllocator::MemoryStatistics &)
//{
//    mangled_ppc("?calculateStatistics@hkFreeList@@QAAXAAUMemoryStatistics@hkMemoryAllocator@@@Z");
//};

//public: void hkFreeList::getBlocks(void **, int)
//{
//    mangled_ppc("?getBlocks@hkFreeList@@QAAXPAPAXH@Z");
//};

//protected: static class hkBool hkFreeList::_compareElements(struct hkFreeList::Element const *, struct hkFreeList::Element const *)
//{
//    mangled_ppc("?_compareElements@hkFreeList@@KA?AVhkBool@@PBUElement@1@0@Z");
//};

//protected: static class hkBool hkFreeList::_compareBlocks(struct hkFreeList::Block const *, struct hkFreeList::Block const *)
//{
//    mangled_ppc("?_compareBlocks@hkFreeList@@KA?AVhkBool@@PBUBlock@1@0@Z");
//};

//protected: void hkFreeList::_addBlockElements(struct hkFreeList::Block *)
//{
//    mangled_ppc("?_addBlockElements@hkFreeList@@IAAXPAUBlock@1@@Z");
//};

//public: struct hkFreeList::Element *& hkFixedArray<struct hkFreeList::Element *>::operator[](int)
//{
//    mangled_ppc("??A?$hkFixedArray@PAUElement@hkFreeList@@@@QAAAAPAUElement@hkFreeList@@H@Z");
//};

//public: struct hkFreeList::Element ** hkFixedArray<struct hkFreeList::Element *>::begin(void)
//{
//    mangled_ppc("?begin@?$hkFixedArray@PAUElement@hkFreeList@@@@QAAPAPAUElement@hkFreeList@@XZ");
//};

//public: hkLocalBuffer<struct hkFreeList::Element *>::hkLocalBuffer<struct hkFreeList::Element *>(int, char const *)
//{
//    mangled_ppc("??0?$hkLocalBuffer@PAUElement@hkFreeList@@@@QAA@HPBD@Z");
//};

//public: hkLocalBuffer<struct hkFreeList::Element *>::~hkLocalBuffer<struct hkFreeList::Element *>(void)
//{
//    mangled_ppc("??1?$hkLocalBuffer@PAUElement@hkFreeList@@@@QAA@XZ");
//};

//void hkAlgorithm::quickSort<struct hkFreeList::Element *, class hkBool (*)(struct hkFreeList::Element const *, struct hkFreeList::Element *)>(struct hkFreeList::Element **, int, class hkBool (*)(struct hkFreeList::Element const *, struct hkFreeList::Element const *))
//{
//    mangled_ppc("??$quickSort@PAUElement@hkFreeList@@P6A?AVhkBool@@PBU12@0@Z@hkAlgorithm@@YAXPAPAUElement@hkFreeList@@HP6A?AVhkBool@@PBU12@1@Z@Z");
//};

//void hkAlgorithm::quickSort<struct hkFreeList::Block *, class hkBool (*)(struct hkFreeList::Block const *, struct hkFreeList::Block *)>(struct hkFreeList::Block **, int, class hkBool (*)(struct hkFreeList::Block const *, struct hkFreeList::Block const *))
//{
//    mangled_ppc("??$quickSort@PAUBlock@hkFreeList@@P6A?AVhkBool@@PBU12@0@Z@hkAlgorithm@@YAXPAPAUBlock@hkFreeList@@HP6A?AVhkBool@@PBU12@1@Z@Z");
//};

//protected: hkFixedArray<struct hkFreeList::Element *>::hkFixedArray<struct hkFreeList::Element *>(void)
//{
//    mangled_ppc("??0?$hkFixedArray@PAUElement@hkFreeList@@@@IAA@XZ");
//};

//public: void hkPadSpu<struct hkFreeList::Element **>::operator=(struct hkFreeList::Element **)
//{
//    mangled_ppc("??4?$hkPadSpu@PAPAUElement@hkFreeList@@@@QAAXPAPAUElement@hkFreeList@@@Z");
//};

//public: struct hkFreeList::Element ** hkPadSpu<struct hkFreeList::Element **>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PAPAUElement@hkFreeList@@@@QBAPAPAUElement@hkFreeList@@XZ");
//};

//public: struct hkFreeList::Element ** hkPadSpu<struct hkFreeList::Element **>::operator struct hkFreeList::Element **(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PAPAUElement@hkFreeList@@@@QBAPAPAUElement@hkFreeList@@XZ");
//};

//public: hkPadSpu<struct hkFreeList::Element **>::hkPadSpu<struct hkFreeList::Element **>(void)
//{
//    mangled_ppc("??0?$hkPadSpu@PAPAUElement@hkFreeList@@@@QAA@XZ");
//};

//struct hkFreeList::Element ** hkAllocateStack<struct hkFreeList::Element *>(int, char const *)
//{
//    mangled_ppc("??$hkAllocateStack@PAUElement@hkFreeList@@@@YAPAPAUElement@hkFreeList@@HPBD@Z");
//};

//void hkDeallocateStack<struct hkFreeList::Element *>(struct hkFreeList::Element **)
//{
//    mangled_ppc("??$hkDeallocateStack@PAUElement@hkFreeList@@@@YAXPAPAUElement@hkFreeList@@@Z");
//};

//void hkAlgorithm::quickSortRecursive<struct hkFreeList::Element *, class hkBool (*)(struct hkFreeList::Element const *, struct hkFreeList::Element *)>(struct hkFreeList::Element **, int, int, class hkBool (*)(struct hkFreeList::Element const *, struct hkFreeList::Element const *))
//{
//    mangled_ppc("??$quickSortRecursive@PAUElement@hkFreeList@@P6A?AVhkBool@@PBU12@0@Z@hkAlgorithm@@YAXPAPAUElement@hkFreeList@@HHP6A?AVhkBool@@PBU12@1@Z@Z");
//};

//void hkAlgorithm::quickSortRecursive<struct hkFreeList::Block *, class hkBool (*)(struct hkFreeList::Block const *, struct hkFreeList::Block *)>(struct hkFreeList::Block **, int, int, class hkBool (*)(struct hkFreeList::Block const *, struct hkFreeList::Block const *))
//{
//    mangled_ppc("??$quickSortRecursive@PAUBlock@hkFreeList@@P6A?AVhkBool@@PBU12@0@Z@hkAlgorithm@@YAXPAPAUBlock@hkFreeList@@HHP6A?AVhkBool@@PBU12@1@Z@Z");
//};

