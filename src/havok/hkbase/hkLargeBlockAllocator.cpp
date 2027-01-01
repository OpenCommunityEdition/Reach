#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkbase\hkLargeBlockAllocator.h"

#include "havok\hkbase\hkArrayInline.h"
#include "havok\hkbase\hkColor.h"
#include "havok\hkbase\hkString.h"
#include "havok\hkbase\hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Memory\\Allocator\\FreeList\\hkLargeBlockAllocator.cpp"

hkPseudoRandomGenerator::hkPseudoRandomGenerator(int seed)
    : m_seed(seed)
    , m_current(m_seed)
{
}

unsigned int hkPseudoRandomGenerator::getRand32()
{
    m_current = m_current * 1664525u + 1013904223u;
    return m_current;
}

hkBool hkLargeBlockAllocator::_comparePointers(void * a, void * b)
{
    return a < b;
}

hkBool hkLargeBlockAllocator::checkAllocations(void ** ptrs, int count)
{
    for (int i = 0; i < count; ++i)
    {
        if (!_checkUsedAlloc(ptrs[i]))
            return false;
    }
    return true;
}

void hkLargeBlockAllocator::_addAlloc(void * p, unsigned int, void * context)
{
    hkArray<void *> * ptrs = static_cast<hkArray<void *> *>(context);
    ptrs->pushBack(p);
}

void hkLargeBlockAllocator::allocatorTest(hkLargeBlockAllocator & allocator, int iterations)
{
    int maxAllocs = iterations / 1000;
    if (maxAllocs < 50)
        maxAllocs = 50;
    hkArray<void *> ptrs;
    hkPseudoRandomGenerator random(12345);
    for (int i = 0; i < iterations; ++i)
    {
        int choice = random.getRand32();
        if ((choice & 15) > 4 && ptrs.getSize() < maxAllocs)
        {
            int size = random.getRand32() % 50000;
#line 1361
            HK_ASSERT(0x04234324, allocator.checkAllocations(ptrs.begin(), ptrs.getSize()));
            void * alloc = allocator.alloc(size);
            if (alloc)
            {
                if (!allocator._checkUsedAlloc(alloc))
                {
#line 1368
                    HK_ASSERT(0x00034234, allocator._checkUsedAlloc(alloc));
                }
                ptrs.pushBack(alloc);
                hkString::memSet(alloc, 0, size);
            }
#line 1380
            HK_ASSERT(0x04234324, allocator.checkAllocations(ptrs.begin(),ptrs.getSize()));
        }

        if ((choice & 0x100) && ptrs.getSize() > 0)
        {
            int index = random.getRand32() % ptrs.getSize();
            void * alloc = ptrs[index];
#line 1408
            HK_ASSERT(0x04234324, allocator.checkAllocations(ptrs.begin(),ptrs.getSize()));
            allocator.free(alloc);
            ptrs.removeAt(index);
#line 1413
            HK_ASSERT(0x04234324, allocator.checkAllocations(ptrs.begin(),ptrs.getSize()));
        }

        if (((choice & 0xff00) >> 8) > 253)
        {
            hkArray<void *> foundPtrs;
            allocator.forAllAllocs(_addAlloc, &foundPtrs);
#line 1423
            HK_ASSERT(0x32432423, foundPtrs.getSize() == ptrs.getSize());
            hkAlgorithm::quickSort(ptrs.begin(), ptrs.getSize(), _comparePointers);
            hkAlgorithm::quickSort(foundPtrs.begin(), foundPtrs.getSize(), _comparePointers);
            for (int j = 0; j < ptrs.getSize(); ++j)
            {
#line 1431
                HK_ASSERT(0x34234234, ptrs[j] == foundPtrs[j]);
            }
        }

        choice = random.getRand32() & 0xffff;
        if (choice > 4000 && choice < 4002)
        {
#line 1440
            HK_ASSERT(0x04234324, allocator.checkAllocations(ptrs.begin(),ptrs.getSize()));
            for (int j = 0; j < ptrs.getSize(); ++j)
                allocator.free(ptrs[j]);
            ptrs.clear();
#line 1446
            HK_ASSERT(0x04234324, allocator.checkAllocations(ptrs.begin(),ptrs.getSize()));
        }
    }

    for (int i = 0; i < ptrs.getSize(); ++i)
        allocator.free(ptrs[i]);
}hkLargeBlockAllocator::hkLargeBlockAllocator(hkMemoryBlockServer * server)
    : m_listener(0), m_server(server)
{
    _init();
}

hkLargeBlockAllocator::~hkLargeBlockAllocator()
{
    hkMemPage * page = m_pages.m_next;
    hkMemPage * end = &m_pages;
    while (page != end)
    {
        hkMemPage * next = page->m_next;
        m_server->free(page, page->m_size);
        page = next;
    }
}

void hkLargeBlockAllocator::freeAll()
{
    hkMemPage * page = m_pages.m_next;
    hkMemPage * end = &m_pages;
    while (page != end)
    {
        hkMemPage * next = page->m_next;
        m_server->free(page, page->m_size);
        page = next;
    }
    _init();
}

void hkLargeBlockAllocator::_init()
{
    m_payload = 0;
    m_used = 0;
    m_treeMap = 0;
    m_leastAddr = 0;
    for (int i = 0; i < 32; ++i)
        m_bins[i] = 0;
    m_empty.m_head = hkMemChunk::INUSE_BITS;
    m_empty.m_prevFoot = 0;
    m_top = &m_empty;
    m_topsize = 0;
    m_pages.m_next = 0;
    m_pages.m_prev = 0;
    m_pages.m_next = &m_pages;
    m_pages.m_prev = &m_pages;
}

unsigned int hkLargeBlockAllocator::_padRequest(unsigned int size)
{
    return (size + hkMemChunk::PAYLOAD_OFFSET + hkMemChunk::ALIGN_MASK) & ~hkMemChunk::ALIGN_MASK;
}

void hkLargeBlockAllocator::_markTreeMap(unsigned int index)
{
    m_treeMap |= 1u << index;
}

bool hkLargeBlockAllocator::_isTreeMapMarked(unsigned int index) const
{
    return (m_treeMap & (1u << index)) != 0;
}

void hkLargeBlockAllocator::_clearTreeMap(unsigned int index)
{
    m_treeMap &= ~(1u << index);
}

unsigned int hkLargeBlockAllocator::_computeTreeIndex(unsigned int size)
{
    unsigned int x = size >> TREEBIN_SHIFT;
    if (x == 0)
        return 0;
    if (x > 0xffff)
        return NTREEBINS - 1;
    unsigned int y = x;
    unsigned int n = ((y - 0x100) >> 16) & 8;
    y <<= n;
    unsigned int k = ((y - 0x1000) >> 16) & 4;
    n += k;
    y <<= k;
    k = ((y - 0x4000) >> 16) & 2;
    n += k;
    k = 14 - n + ((y <<= k) >> 15);
    return (k << 1) + ((size >> (k + (TREEBIN_SHIFT - 1))) & 1);
}

int hkLargeBlockAllocator::_leftShiftForTreeIndex(int index)
{
    return index == NTREEBINS - 1 ? 0 : SIZE_T_BITSIZE - 1 - ((index >> 1) + TREEBIN_SHIFT - 2);
}

bool hkLargeBlockAllocator::_isOkAddress(void const * p) const
{
    return p >= m_leastAddr;
}

unsigned int hkLargeBlockAllocator::_bitToIndex(unsigned int bit)
{
    unsigned int y = bit - 1;
    unsigned int k = (y >> 12) & 16;
    unsigned int n = k;
    y >>= k;
    k = (y >> 5) & 8;
    n += k;
    y >>= k;
    k = (y >> 2) & 4;
    n += k;
    y >>= k;
    k = (y >> 1) & 2;
    n += k;
    y >>= k;
    k = (y >> 1) & 1;
    n += k;
    y >>= k;
    return n + y;
}

int hkLargeBlockAllocator::_leastBit(int value) { return value & -value; }
int hkLargeBlockAllocator::_leftBits(int value) { return (value << 1) | -(value << 1); }
int hkLargeBlockAllocator::_indexToBit(int index) { return 1 << index; }
hkBool hkLargeBlockAllocator::_hasPages() { return m_pages.m_next != &m_pages; }

hkMemChunk * hkMemChunk::chunkPlusOffset(unsigned int offset)
{
    return reinterpret_cast<hkMemChunk *>(reinterpret_cast<char *>(this) + offset);
}

hkMemChunk * hkMemChunk::chunkMinusOffset(unsigned int offset)
{
    return reinterpret_cast<hkMemChunk *>(reinterpret_cast<char *>(this) - offset);
}

hkMemChunk * hkMemChunk::nextChunk()
{
    return reinterpret_cast<hkMemChunk *>(reinterpret_cast<char *>(this) + getChunkSize());
}

hkMemChunk * hkMemChunk::previousChunk()
{
    return reinterpret_cast<hkMemChunk *>(reinterpret_cast<char *>(this) - m_prevFoot);
}

void hkMemChunk::setInuseAndPinuse(unsigned int size)
{
    m_head = size | PINUSE_BIT | CINUSE_BIT;
    hkMemChunk * next = chunkPlusOffset(size);
    next->m_head |= PINUSE_BIT;
}

void hkMemChunk::setSizeAndPinuseOfInuseChunk(unsigned int size)
{
    m_head = size | PINUSE_BIT | CINUSE_BIT;
}

void hkMemChunk::setSizeAndPinuseOfFreeChunk(unsigned int size)
{
    m_head = size | PINUSE_BIT;
    setFoot(size);
}

void hkMemChunk::setFoot(unsigned int size)
{
    reinterpret_cast<hkMemChunk *>(reinterpret_cast<char *>(this) + size)->m_prevFoot = size;
}

void hkMemChunk::setFreeWithPinuse(unsigned int size, hkMemChunk * next)
{
    next->clearPinuse();
    setSizeAndPinuseOfFreeChunk(size);
}

void hkMemChunk::clearPinuse() { m_head &= ~PINUSE_BIT; }
bool hkMemChunk::isPinuse() const { return (m_head & PINUSE_BIT) != 0; }
unsigned int hkMemChunk::getPayloadSize() { return getChunkSize() - PAYLOAD_OFFSET; }

hkMemChunk * hkMemChunk::toChunk(void * mem)
{
    return reinterpret_cast<hkMemChunk *>(static_cast<char *>(mem) - PAYLOAD_OFFSET);
}

bool hkMemChunk::isAligned(void const * mem)
{
    return (reinterpret_cast<unsigned long>(mem) & ALIGN_MASK) == 0;
}

hkMemTreeChunk * hkMemTreeChunk::leftMostChild() const
{
    return m_child[0] ? m_child[0] : m_child[1];
}

hkMemChunk * hkMemPage::getFirstChunk() const { return reinterpret_cast<hkMemChunk *>(m_start); }
hkMemChunk * hkMemPage::getFooter() const { return reinterpret_cast<hkMemChunk *>(m_end - hkMemChunk::ALIGN); }
unsigned int hkMemPage::getMaxChunkSize() const { return m_end - m_start - hkMemChunk::ALIGN; }
char * hkMemPage::getStart() const { return m_start; }
char * hkMemPage::getEnd() { return m_end; }

hkLargeBlockAllocator::Iterator::Iterator(hkMemChunk * chunk, hkMemPage * page, hkMemChunk * end)
    : m_chunk(chunk), m_page(page), m_end(end)
{
}

hkLargeBlockAllocator::Iterator::Iterator() : m_chunk(0)
{
}

void hkLargeBlockAllocator::_insertLargeChunk(hkMemTreeChunk * x, unsigned int size)
{
    unsigned int i = _computeTreeIndex(size);
    hkMemTreeChunk ** h = &m_bins[i];
    x->m_index = i;
    x->m_child[1] = 0;
    x->m_child[0] = 0;
    if (!_isTreeMapMarked(i))
    {
        _markTreeMap(i);
        *h = x;
        x->m_parent = reinterpret_cast<hkMemTreeChunk *>(h);
        x->m_forward = x;
        x->m_back = x;
    }
    else
    {
        hkMemTreeChunk * t = *h;
        unsigned int bits = size << _leftShiftForTreeIndex(i);
        for (;;)
        {
            if (t->getChunkSize() != size)
            {
                hkMemTreeChunk ** c = &t->m_child[(bits >> 31) & 1];
                bits <<= 1;
                if (*c)
                {
                    t = *c;
                }
                else
                {
#line 153
                    HK_ASSERT(0x13423432, _isOkAddress(c));
                    *c = x;
                    x->m_parent = t;
                    x->m_forward = x;
                    x->m_back = x;
                    break;
                }
            }
            else
            {
                hkMemTreeChunk * f = t->m_forward;
#line 167
                HK_ASSERT(0x32332432, _isOkAddress(t)&&_isOkAddress(f));
                f->m_back = x;
                t->m_forward = x;
                x->m_forward = f;
                x->m_back = t;
                x->m_parent = 0;
                break;
            }
        }
    }
}

void hkLargeBlockAllocator::_unlinkLargeChunk(hkMemTreeChunk * x)
{
    hkMemTreeChunk * xp = x->m_parent;
    hkMemTreeChunk * r;
    if (x->m_back != x)
    {
        hkMemTreeChunk * f = x->m_forward;
        r = x->m_back;
#line 205
        HK_ASSERT(0x34534534, _isOkAddress(f));
        f->m_back = r;
        r->m_forward = f;
    }
    else
    {
        hkMemTreeChunk ** rp;
        if ((r = *(rp = &x->m_child[1])) || (r = *(rp = &x->m_child[0])))
        {
            hkMemTreeChunk ** child;
            while (*(child = &r->m_child[1]) || *(child = &r->m_child[0]))
            {
                rp = child;
                r = *rp;
            }
#line 224
            HK_ASSERT(0x34233434, _isOkAddress(rp));
            *rp = 0;
        }
    }
    if (xp)
    {
        hkMemTreeChunk ** root = &m_bins[x->m_index];
        if (x == *root)
        {
            *root = r;
            if (!r)
                _clearTreeMap(x->m_index);
        }
        else
        {
#line 242
            HK_ASSERT(0x00543636, _isOkAddress(xp));
            if (xp->m_child[0] == x)
                xp->m_child[0] = r;
            else
                xp->m_child[1] = r;
        }
        if (r)
        {
#line 255
            HK_ASSERT(0x04534543, _isOkAddress(r));
            r->m_parent = xp;
            hkMemTreeChunk * c0 = x->m_child[0];
            if (c0)
            {
#line 261
                HK_ASSERT(0x03234234, _isOkAddress(c0));
                r->m_child[0] = c0;
                c0->m_parent = r;
            }
            hkMemTreeChunk * c1 = x->m_child[1];
            if (c1)
            {
#line 268
                HK_ASSERT(0x03435435, _isOkAddress(c1));
                r->m_child[1] = c1;
                c1->m_parent = r;
            }
        }
    }
}

void * hkLargeBlockAllocator::_allocLarge(unsigned int nb)
{
    hkMemChunk * v = 0;
    unsigned int rsize = -nb;
    unsigned int index = _computeTreeIndex(nb);
    hkMemTreeChunk * t = m_bins[index];
    if (t)
    {
        unsigned int sizebits = nb << _leftShiftForTreeIndex(index);
        hkMemTreeChunk * rst = 0;
        for (;;)
        {
            unsigned int remainder = t->getChunkSize() - nb;
            if (remainder < rsize)
            {
                v = t;
                rsize = remainder;
                if (!rsize)
                    break;
            }
            hkMemTreeChunk * child = t->m_child[1];
            t = t->m_child[(sizebits >> 31) & 1];
            if (child && child != t)
                rst = child;
            if (!t)
            {
                t = rst;
                break;
            }
            sizebits += sizebits;
        }
    }

    if (!t && !v)
    {
        unsigned int map = _leftBits(_indexToBit(index)) & m_treeMap;
        if (map)
        {
            unsigned int bit = _leastBit(map);
            unsigned int i = _bitToIndex(bit);
            t = m_bins[i];
        }
    }
    while (t)
    {
        unsigned int remainder = t->getChunkSize() - nb;
        if (remainder < rsize)
        {
            rsize = remainder;
            v = t;
        }
        t = t->leftMostChild();
    }

    if (!v)
        return 0;
#line 368
    HK_ASSERT(0x04243244, _isOkAddress(v));
    {
        hkMemChunk * r = v->chunkPlusOffset(nb);
#line 372
        HK_ASSERT(0x03434344, v->getChunkSize() == rsize + nb);
        HK_ASSERT(0x03434342, _okNext(v,r));
        _unlinkLargeChunk(static_cast<hkMemTreeChunk *>(v));
        if (rsize < MIN_LARGE_SIZE)
        {
            v->setInuseAndPinuse(rsize + nb);
            m_used += rsize + nb;
            m_payload += rsize + nb - hkMemChunk::PAYLOAD_OFFSET;
        }
        else
        {
            v->setSizeAndPinuseOfInuseChunk(nb);
            m_used += nb;
            m_payload += nb - hkMemChunk::PAYLOAD_OFFSET;
            r->setSizeAndPinuseOfFreeChunk(rsize);
            _insertLargeChunk(static_cast<hkMemTreeChunk *>(r), rsize);
        }
        return v->getPayload();
    }
}

unsigned int hkLargeBlockAllocator::_findLargestTreeBlockSize(hkMemTreeChunk * t, unsigned int size)
{
    while (t)
    {
        unsigned int current = t->getChunkSize();
        if (current > size)
            size = current;
        if (t->m_child[1])
        {
            t = t->m_child[1];
            continue;
        }
        t = t->m_child[0];
    }
    return size;
}

unsigned int hkLargeBlockAllocator::findLargestBlockSize()
{
    unsigned int size = m_topsize;
    for (int minIndex = _computeTreeIndex(size), i = NTREEBINS - 1; i >= minIndex; --i)
    {
        hkMemTreeChunk * t = m_bins[i];
        if (t)
            return _findLargestTreeBlockSize(t, size);
    }
    return size;
}

void hkLargeBlockAllocator::_makeTopValid() const
{
    m_top->m_head = m_topsize | hkMemChunk::PINUSE_BIT;
    hkMemChunk * end = m_top->chunkPlusOffset(m_topsize);
    end->m_prevFoot = m_topsize;
}

void * hkLargeBlockAllocator::_allocFromTop(unsigned int nb)
{
    m_used += nb;
    m_payload += nb - hkMemChunk::PAYLOAD_OFFSET;
    m_topsize -= nb;
    unsigned int size = m_topsize;
    hkMemChunk * p = m_top;
    m_top = p->chunkPlusOffset(nb);
    {
        hkMemChunk * next = m_top;
        next->m_head = size | hkMemChunk::PINUSE_BIT;
        next->m_prevFoot = nb;
        p->setSizeAndPinuseOfInuseChunk(nb);
        void * result = p->getPayload();
        return result;
    }
}

hkBool hkLargeBlockAllocator::_resizeSingleBlockServerPage(unsigned int size)
{
#line 488
    HK_ASSERT(0x34234324, _hasPages() && m_server->isSingleBlockServer());
    hkMemPage * page = m_pages.m_next;
    unsigned int resizedBytes;
    if (!m_server->resize(page, page->m_size, size, resizedBytes))
        return false;
    unsigned int footerBytes = m_top->chunkPlusOffset(m_topsize)->getChunkSize();
    unsigned int extra = resizedBytes - page->m_size;
    extra &= ~hkMemChunk::ALIGN_MASK;
    m_topsize += extra;
    page->m_size = resizedBytes;
    page->m_end += extra;
    hkMemChunk * newFooter = m_top->chunkPlusOffset(m_topsize);
    newFooter->m_head = (footerBytes - extra) | hkMemChunk::CINUSE_BIT;
    return true;
}

void * hkLargeBlockAllocator::_alloc(unsigned int nb)
{
    if (m_treeMap)
    {
        void * result = _allocLarge(nb);
        if (result)
            return result;
    }
    if (nb + MIN_LARGE_SIZE < m_topsize)
    {
        void * result = _allocFromTop(nb);
        return result;
    }
    return 0;
}

void * hkLargeBlockAllocator::alloc(unsigned int size)
{
    unsigned int nb = _padRequest(size);
    if (nb < MIN_LARGE_SIZE)
        nb = MIN_LARGE_SIZE;
    void * p = _alloc(nb);
    if (p)
        return p;

    if (m_server->isSingleBlockServer() && _hasPages())
    {
        hkMemPage * page = m_pages.m_next;
        if (_resizeSingleBlockServerPage(page->m_size + nb))
            return _allocFromTop(nb);
        if (m_listener)
        {
            m_listener->cannotAllocate(nb);
            p = _alloc(nb);
            if (p)
                return p;
            if (_resizeSingleBlockServerPage(page->m_size + nb))
                return _allocFromTop(nb);
            m_listener->allocationFailure(nb);
        }
        return 0;
    }

    unsigned int requestSize = nb + sizeof(hkMemPage) + MIN_LARGE_SIZE + 2 * hkMemChunk::ALIGN;
    unsigned int allocatedSize = m_server->recommendSize(requestSize);
    hkMemPage * page = static_cast<hkMemPage *>(m_server->allocate(allocatedSize, allocatedSize));
    if (!page)
    {
        if (!m_listener)
            return 0;
        m_listener->cannotAllocate(nb);
        p = _alloc(nb);
        if (p)
            return p;
        allocatedSize = m_server->recommendSize(requestSize);
        page = static_cast<hkMemPage *>(m_server->allocate(allocatedSize, allocatedSize));
        if (!page)
        {
            m_listener->allocationFailure(nb);
            return 0;
        }
    }

    page->m_flags = 0;
    page->m_size = allocatedSize;
    page->m_start = reinterpret_cast<char *>(page + 1);
    page->m_end = reinterpret_cast<char *>(page) + allocatedSize;
    page->m_start = reinterpret_cast<char *>((reinterpret_cast<unsigned long>(page->m_start) + 15) & ~15);
    page->m_end = reinterpret_cast<char *>(reinterpret_cast<unsigned long>(page->m_end) & ~15);

    hkMemPage * cur = m_pages.m_next;
    while (cur != &m_pages && cur < page)
        cur = cur->m_next;
    page->m_next = cur;
    page->m_prev = cur->m_prev;
    page->m_prev->m_next = page;
    cur->m_prev = page;

    if (m_top != &m_empty)
    {
        _makeTopValid();
        _insertLargeChunk(static_cast<hkMemTreeChunk *>(m_top), m_top->getChunkSize());
    }
    m_topsize = page->getMaxChunkSize();
    m_top = page->getFirstChunk();
    _makeTopValid();

    {
        hkMemChunk * footerChunk = page->getFooter();
#line 668
        HK_ASSERT(0x32423432, footerChunk == m_top->chunkPlusOffset(m_topsize));
        footerChunk->m_head = hkMemChunk::CINUSE_BIT;
        if (page->m_next != &m_pages)
        {
            hkMemChunk * nextChunk = page->m_next->getFirstChunk();
#line 675
            HK_ASSERT(0x32423432, nextChunk->isPinuse());
            unsigned int footerSize = reinterpret_cast<char *>(nextChunk) - reinterpret_cast<char *>(footerChunk);
            HK_ASSERT(0x00034234, (footerSize&hkMemChunk::INUSE_BITS)==0);
            footerChunk->m_head = footerSize | hkMemChunk::CINUSE_BIT;
        }
        if (page->m_prev != &m_pages)
        {
            hkMemChunk * prevFooter = page->m_prev->getFooter();
            unsigned int chunkSize = reinterpret_cast<char *>(m_top) - reinterpret_cast<char *>(prevFooter);
#line 687
            HK_ASSERT(0x00034234, (chunkSize&hkMemChunk::INUSE_BITS)==0);
            unsigned int flags = prevFooter->m_head & hkMemChunk::INUSE_BITS;
            prevFooter->m_head = flags | chunkSize;
            HK_ASSERT(0x34233423, prevFooter->isInuse() &&m_top->isInuse()==false&&m_top->isPinuse());
        }
    }
    return _allocFromTop(nb);
}

void * hkLargeBlockAllocator::criticalAlloc(unsigned int size)
{
    void * mem = hkAllocateStack<char>(size, 0);
    if (mem)
        return mem;
    return 0;
}

void hkLargeBlockAllocator::criticalFree(void * mem, unsigned int)
{
    hkDeallocateStack(mem);
}

void hkLargeBlockAllocator::garbageCollect()
{
    _makeTopValid();
    hkMemPage * page = m_pages.m_next;
    while (page != &m_pages)
    {
        hkMemChunk * first = page->getFirstChunk();
        if (!first->isInuse() && first->nextChunk() == page->getFooter())
        {
            hkMemPage * next = page->m_next;
            page->m_prev->m_next = page->m_next;
            page->m_next->m_prev = page->m_prev;
            if (first == m_top)
            {
                m_top = &m_empty;
                m_topsize = 0;
            }
            else
                _unlinkLargeChunk(static_cast<hkMemTreeChunk *>(first));
            m_server->free(page, page->m_size);
            page = next;
        }
        else
            page = page->m_next;
    }

    if (!_hasPages())
    {
        m_top = &m_empty;
        m_topsize = 0;
        return;
    }
    if (m_server->isSingleBlockServer())
    {
        hkMemPage * page = m_pages.m_next;
        if (m_topsize < 32768)
            return;
        unsigned int newSize = reinterpret_cast<char *>(m_top) + MIN_LARGE_SIZE + 2 * hkMemChunk::ALIGN - page->getStart();
        _resizeSingleBlockServerPage(newSize);
        return;
    }
    if (m_top != &m_empty)
    {
        _insertLargeChunk(static_cast<hkMemTreeChunk *>(m_top), m_topsize);
        m_top = &m_empty;
        m_topsize = 0;
    }

    {
        hkMemChunk * largest = 0;
        hkMemPage * cur = m_pages.m_next;
        while (cur != &m_pages)
        {
            hkMemChunk * end = cur->getFooter();
            if (!end->isPinuse())
            {
                hkMemChunk * chunk = end->previousChunk();
                if (!largest || chunk->getChunkSize() > largest->getChunkSize())
                    largest = chunk;
            }
            cur = cur->m_next;
        }
        if (largest)
        {
            _unlinkLargeChunk(static_cast<hkMemTreeChunk *>(largest));
            m_top = largest;
            m_topsize = largest->getChunkSize();
        }
        else
        {
            m_top = &m_empty;
            m_topsize = 0;
        }
    }
}

hkBool hkLargeBlockAllocator::isValidAlloc(void * mem)
{
    if (!hkMemChunk::isAligned(mem))
        return false;
    hkMemChunk * p = hkMemChunk::toChunk(mem);
    if (!p->isInuse())
        return false;
    char * address = static_cast<char *>(mem);
    hkMemPage * page = m_pages.m_next;
    while (page != &m_pages)
    {
        char * start = page->getStart();
        char * end = page->getEnd();
        if (address >= start && address < end)
        {
            hkMemChunk * cur = reinterpret_cast<hkMemChunk *>(start);
            hkMemChunk * footer = reinterpret_cast<hkMemChunk *>(end - hkMemChunk::ALIGN);
            while (cur != footer)
            {
                unsigned int size = cur->getChunkSize();
                if (cur == p)
                    return true;
                cur = cur->chunkPlusOffset(size);
            }
            return false;
        }
        page = page->m_next;
    }
    return false;
}

void hkLargeBlockAllocator::free(void * mem)
{
#line 915
    HK_ASSERT(0x03423432, hkMemChunk::isAligned(mem));
    if (!mem)
        return;
    hkMemChunk * p = hkMemChunk::toChunk(mem);
#line 930
    HK_ASSERT(0x03434343, _isOkAddress(p));
    HK_ASSERT(0x03443434, p->isInuse());
    unsigned int size = p->getChunkSize();
    m_used -= size;
    m_payload -= p->getPayloadSize();
    hkMemChunk * next = p->chunkPlusOffset(size);
    if (!p->isPinuse())
    {
        unsigned int prevsize = p->m_prevFoot;
        hkMemChunk * prev = p->chunkMinusOffset(prevsize);
#line 947
        HK_ASSERT(0x54325443, _isOkAddress(prev));
        _unlinkLargeChunk(static_cast<hkMemTreeChunk *>(prev));
        size += prevsize;
        p = prev;
    }
#line 957
    HK_ASSERT(0x00342432, _okNext(p, next) && next->isPinuse());
    if (!next->isInuse())
    {
        if (next == m_top)
        {
            m_topsize += size;
            unsigned int topSize = m_topsize;
            m_top = p;
            p->m_head = topSize | hkMemChunk::PINUSE_BIT;
#line 969
            HK_ASSERT(0x03425425, !p->isInuse());
            return;
        }
        else
        {
            unsigned int nextSize = next->getChunkSize();
            size += nextSize;
            _unlinkLargeChunk(static_cast<hkMemTreeChunk *>(next));
            p->setSizeAndPinuseOfFreeChunk(size);
        }
    }
    else
    {
        p->setFreeWithPinuse(size, next);
    }
    _insertLargeChunk(static_cast<hkMemTreeChunk *>(p), size);
}

unsigned int hkLargeBlockAllocator::getAllocatedSize(void const * mem, unsigned int)
{
    hkMemChunk * chunk = hkMemChunk::toChunk(const_cast<void *>(mem));
#line 1001
    HK_ASSERT(0x34243401, _checkUsedAlloc(mem));
    return chunk->getPayloadSize();
}

unsigned int hkLargeBlockAllocator::getAllocatedSizeWithOverhead(void * mem, unsigned int)
{
    hkMemChunk * chunk = hkMemChunk::toChunk(mem);
#line 1008
    HK_ASSERT(0x34243402, _checkUsedAlloc(mem));
    return chunk->getChunkSize();
}

void hkLargeBlockAllocator::forAllAllocs(void (*callback)(void *, unsigned int, void *), void * context)
{
    m_top->m_head = m_topsize | hkMemChunk::PINUSE_BIT;
    hkMemPage * page = m_pages.m_next;
    while (page != &m_pages)
    {
        hkMemChunk * cur = reinterpret_cast<hkMemChunk *>(page->getStart());
        hkMemChunk * footer = reinterpret_cast<hkMemChunk *>(page->getEnd() - hkMemChunk::ALIGN);
        while (cur != footer)
        {
            unsigned int size = cur->getChunkSize();
            if (cur->isInuse())
                callback(cur->getPayload(), cur->getPayloadSize(), context);
            cur = cur->chunkPlusOffset(size);
        }
        page = page->m_next;
    }
}

hkLargeBlockAllocator::Iterator hkLargeBlockAllocator::getIterator()
{
    m_top->m_head = m_topsize | hkMemChunk::PINUSE_BIT;
    if (m_pages.m_next == &m_pages)
        return Iterator();
    hkMemPage * p = m_pages.m_next;
    hkMemChunk * cur = reinterpret_cast<hkMemChunk *>(p->getStart());
    hkMemChunk * footer = reinterpret_cast<hkMemChunk *>(p->getEnd() - hkMemChunk::ALIGN);
    return Iterator(cur, p, footer);
}

hkBool hkLargeBlockAllocator::nextBlock(Iterator & it)
{
    if (!it.m_chunk)
        return false;
    it.m_chunk = it.m_chunk->nextChunk();
    if (it.m_chunk == it.m_end)
    {
        hkMemPage * next = it.m_page->m_next;
        if (next == &m_pages)
        {
            it.m_chunk = 0;
            return false;
        }
        it.m_page = next;
        it.m_chunk = reinterpret_cast<hkMemChunk *>(next->getStart());
        it.m_end = reinterpret_cast<hkMemChunk *>(next->getEnd() - hkMemChunk::ALIGN);
    }
    return true;
}

int hkLargeBlockAllocator::getNumPotentialChunksAvailable(unsigned int size)
{
    int count = 0;
    unsigned int nb = _padRequest(size);
    if (nb < MIN_LARGE_SIZE)
        nb = MIN_LARGE_SIZE;
    Iterator it = getIterator();
    for (; it.isValid(); nextBlock(it))
    {
        if (it.getSize() >= nb && it.isInuse() == false)
        {
            int chunks = it.getSize() / nb;
            count += chunks;
        }
    }
    return count;
}

unsigned int hkLargeBlockAllocator::_calculateUsed() const
{
    unsigned int used = 0;
    _makeTopValid();
    hkMemPage * page = m_pages.m_next;
    while (page != &m_pages)
    {
        hkMemChunk * cur = page->getFirstChunk();
        hkMemChunk * footer = page->getFooter();
        while (cur != footer)
        {
            if (cur->isInuse())
                used += cur->getChunkSize();
            cur = cur->nextChunk();
        }
        page = page->m_next;
    }
    return used;
}

void hkLargeBlockAllocator::calculateStatistics(hkMemoryAllocator::MemoryStatistics & stats)
{
    stats.m_allocated = calculateMemoryUsedByThisAllocator();
    stats.m_inUse = m_payload;
    stats.m_available = stats.m_allocated - m_payload;
    stats.m_largestBlock = findLargestBlockSize();
    stats.m_totalAvailable = 0;
}

unsigned int hkLargeBlockAllocator::calculateMemoryUsedByThisAllocator() const
{
    unsigned int count = 0;
    hkMemPage * page = m_pages.m_next;
    while (page != &m_pages)
    {
        count += page->m_size;
        page = page->m_next;
    }
    return count;
}

bool hkLargeBlockAllocator::_checkUsedAlloc(void const * mem)
{
    hkMemChunk * p = hkMemChunk::toChunk(const_cast<void *>(mem));
    if (!hkMemChunk::isAligned(mem))
        return false;
    if (!_isOkAddress(p))
        return false;
    if (!p->isInuse())
        return false;
    unsigned int minimum = _padRequest(0);
    unsigned int size = p->getChunkSize();
    if (size < minimum)
        return false;
    hkMemChunk * next = p->chunkPlusOffset(size);
    if (!next->isPinuse())
        return false;
    if (!p->isPinuse())
    {
        hkMemChunk * prev = p->chunkMinusOffset(p->m_prevFoot);
        if (prev->isInuse())
            return false;
        if (prev->getChunkSize() != p->m_prevFoot)
            return false;
    }
    return true;
}

hkBool hkLargeBlockAllocator::_checkFreeChunk(hkMemChunk * p)
{
    if (!hkMemChunk::isAligned(p))
        return false;
    if (p->isInuse())
        return false;
    if (!_isOkAddress(p))
        return false;
    unsigned int size = p->getChunkSize();
    hkMemChunk * next = p->chunkPlusOffset(size);
    if (next->isPinuse())
        return false;
    if (!next->isInuse())
        return false;
    if (!p->isPinuse())
        return false;
    return true;
}

void hkLargeBlockAllocator::selfTest()
{
    // The explicit allocatorTest entry point runs the stress test.
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkLargeBlockAllocator::`RTTI Complete Object Locator'; // "??_R4hkLargeBlockAllocator@@6B@"
// hkLargeBlockAllocator::`RTTI Class Hierarchy Descriptor'; // "??_R3hkLargeBlockAllocator@@8"
// hkLargeBlockAllocator::`RTTI Base Class Array'; // "??_R2hkLargeBlockAllocator@@8"
// hkLargeBlockAllocator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkLargeBlockAllocator@@8"
// class hkLargeBlockAllocator::`RTTI Type Descriptor'; // "??_R0?AVhkLargeBlockAllocator@@@8"

// public: hkLargeBlockAllocator::hkLargeBlockAllocator(class hkMemoryBlockServer *);
// public: virtual hkLargeBlockAllocator::~hkLargeBlockAllocator(void);
// public: int hkLargeBlockAllocator::getNumPotentialChunksAvailable(unsigned int);
// protected: void hkLargeBlockAllocator::_init(void);
// public: void hkLargeBlockAllocator::freeAll(void);
// protected: void hkLargeBlockAllocator::_insertLargeChunk(struct hkMemTreeChunk *, unsigned int);
// protected: void hkLargeBlockAllocator::_unlinkLargeChunk(struct hkMemTreeChunk *);
// protected: void * hkLargeBlockAllocator::_allocLarge(unsigned int);
// protected: unsigned int hkLargeBlockAllocator::_findLargestTreeBlockSize(struct hkMemTreeChunk *, unsigned int);
// public: unsigned int hkLargeBlockAllocator::findLargestBlockSize(void);
// protected: void hkLargeBlockAllocator::_makeTopValid(void) const;
// protected: void * hkLargeBlockAllocator::_allocFromTop(unsigned int);
// protected: class hkBool hkLargeBlockAllocator::_resizeSingleBlockServerPage(unsigned int);
// protected: void * hkLargeBlockAllocator::_alloc(unsigned int);
// public: virtual void * hkLargeBlockAllocator::alloc(unsigned int);
// public: virtual void * hkLargeBlockAllocator::criticalAlloc(unsigned int);
// public: virtual void hkLargeBlockAllocator::criticalFree(void *, unsigned int);
// public: void hkLargeBlockAllocator::garbageCollect(void);
// public: virtual class hkBool hkLargeBlockAllocator::isValidAlloc(void *);
// public: virtual void hkLargeBlockAllocator::free(void *);
// public: virtual unsigned int hkLargeBlockAllocator::getAllocatedSize(void const *, unsigned int);
// public: virtual unsigned int hkLargeBlockAllocator::getAllocatedSizeWithOverhead(void *, unsigned int);
// public: void hkLargeBlockAllocator::forAllAllocs(void (*)(void *, unsigned int, void *), void *);
// public: class hkLargeBlockAllocator::Iterator hkLargeBlockAllocator::getIterator(void);
// public: class hkBool hkLargeBlockAllocator::nextBlock(class hkLargeBlockAllocator::Iterator &);
// protected: unsigned int hkLargeBlockAllocator::_calculateUsed(void) const;
// public: void hkLargeBlockAllocator::calculateStatistics(struct hkMemoryAllocator::MemoryStatistics &);
// public: unsigned int hkLargeBlockAllocator::calculateMemoryUsedByThisAllocator(void) const;
// protected: bool hkLargeBlockAllocator::_checkUsedAlloc(void const *);
// protected: class hkBool hkLargeBlockAllocator::_checkFreeChunk(struct hkMemChunk *);
// public: class hkBool hkLargeBlockAllocator::checkAllocations(void **, int);
// protected: static void hkLargeBlockAllocator::_addAlloc(void *, unsigned int, void *);
// public: static void hkLargeBlockAllocator::allocatorTest(class hkLargeBlockAllocator &, int);
// public: static void hkLargeBlockAllocator::selfTest(void);
// merged_83EF5F40;
// public: static void hkLargeBlockAllocator::operator delete(void *);
// protected: static unsigned int hkLargeBlockAllocator::_padRequest(unsigned int);
// protected: void hkLargeBlockAllocator::_markTreeMap(unsigned int);
// protected: bool hkLargeBlockAllocator::_isTreeMapMarked(unsigned int) const;
// protected: static unsigned int hkLargeBlockAllocator::_computeTreeIndex(unsigned int);
// protected: static int hkLargeBlockAllocator::_leftShiftForTreeIndex(int);
// protected: bool hkLargeBlockAllocator::_isOkAddress(void const *) const;
// protected: void hkLargeBlockAllocator::_clearTreeMap(unsigned int);
// public: struct hkMemChunk * hkMemChunk::chunkPlusOffset(unsigned int);
// public: void hkMemChunk::setInuseAndPinuse(unsigned int);
// public: void hkMemChunk::setSizeAndPinuseOfInuseChunk(unsigned int);
// public: void hkMemChunk::setSizeAndPinuseOfFreeChunk(unsigned int);
// public: void hkMemChunk::setFoot(unsigned int);
// public: struct hkMemTreeChunk * hkMemTreeChunk::leftMostChild(void) const;
// protected: static unsigned int hkLargeBlockAllocator::_bitToIndex(unsigned int);
// protected: static int hkLargeBlockAllocator::_leastBit(int);
// protected: static int hkLargeBlockAllocator::_leftBits(int);
// protected: static int hkLargeBlockAllocator::_indexToBit(int);
// protected: class hkBool hkLargeBlockAllocator::_hasPages(void);
// public: bool hkMemChunk::isPinuse(void) const;
// public: struct hkMemChunk * hkMemPage::getFirstChunk(void) const;
// public: struct hkMemChunk * hkMemPage::getFooter(void) const;
// public: unsigned int hkMemPage::getMaxChunkSize(void) const;
// public: struct hkMemChunk * hkMemChunk::nextChunk(void);
// public: struct hkMemChunk * hkMemChunk::previousChunk(void);
// public: char * hkMemPage::getStart(void) const;
// public: static struct hkMemChunk * hkMemChunk::toChunk(void *);
// public: static bool hkMemChunk::isAligned(void const *);
// public: char * hkMemPage::getEnd(void);
// public: struct hkMemChunk * hkMemChunk::chunkMinusOffset(unsigned int);
// public: unsigned int hkMemChunk::getPayloadSize(void);
// public: void hkMemChunk::setFreeWithPinuse(unsigned int, struct hkMemChunk *);
// public: void hkMemChunk::clearPinuse(void);
// public: hkLargeBlockAllocator::Iterator::Iterator(struct hkMemChunk *, struct hkMemPage *, struct hkMemChunk *);
// public: hkLargeBlockAllocator::Iterator::Iterator(void);
// public: hkPseudoRandomGenerator::hkPseudoRandomGenerator(int);
// public: unsigned int hkPseudoRandomGenerator::getRand32(void);
// protected: static class hkBool hkLargeBlockAllocator::_comparePointers(void *, void *);
// public: hkArray<void *, struct hkContainerHeapAllocator>::hkArray<void *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<void *, struct hkContainerHeapAllocator>::pushBack(void *const &);
// protected: static bool hkLargeBlockAllocator::_okNext<struct hkMemChunk, struct hkMemChunk>(struct hkMemChunk const *, struct hkMemChunk const *);
// char * hkAllocateStack<char>(int, char const *);
// void hkDeallocateStack<void>(void *);
// public: hkArrayBase<void *>::hkArrayBase<void *>(void);
// public: void *& hkArrayBase<void *>::operator[](int);
// public: int hkArrayBase<void *>::getSize(void) const;
// public: void hkArrayBase<void *>::clear(void);
// public: void hkArrayBase<void *>::removeAt(int);
// public: void hkArrayBase<void *>::_pushBack(class hkMemoryAllocator &, void *const &);
// public: void ** hkArrayBase<void *>::begin(void);
// public: hkArray<void *, struct hkContainerHeapAllocator>::~hkArray<void *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<void *>::~hkArrayBase<void *>(void);
// public: void hkArray<void *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<void *>::getCapacity(void) const;
// public: void hkArrayBase<void *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<void *>(void **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<void *>(void **, int, void *const &, struct hkTraitBool<1>);

//public: hkLargeBlockAllocator::hkLargeBlockAllocator(class hkMemoryBlockServer *)
//{
//    mangled_ppc("??0hkLargeBlockAllocator@@QAA@PAVhkMemoryBlockServer@@@Z");
//};

//public: virtual hkLargeBlockAllocator::~hkLargeBlockAllocator(void)
//{
//    mangled_ppc("??1hkLargeBlockAllocator@@UAA@XZ");
//};

//public: int hkLargeBlockAllocator::getNumPotentialChunksAvailable(unsigned int)
//{
//    mangled_ppc("?getNumPotentialChunksAvailable@hkLargeBlockAllocator@@QAAHI@Z");
//};

//protected: void hkLargeBlockAllocator::_init(void)
//{
//    mangled_ppc("?_init@hkLargeBlockAllocator@@IAAXXZ");
//};

//public: void hkLargeBlockAllocator::freeAll(void)
//{
//    mangled_ppc("?freeAll@hkLargeBlockAllocator@@QAAXXZ");
//};

//protected: void hkLargeBlockAllocator::_insertLargeChunk(struct hkMemTreeChunk *, unsigned int)
//{
//    mangled_ppc("?_insertLargeChunk@hkLargeBlockAllocator@@IAAXPAUhkMemTreeChunk@@I@Z");
//};

//protected: void hkLargeBlockAllocator::_unlinkLargeChunk(struct hkMemTreeChunk *)
//{
//    mangled_ppc("?_unlinkLargeChunk@hkLargeBlockAllocator@@IAAXPAUhkMemTreeChunk@@@Z");
//};

//protected: void * hkLargeBlockAllocator::_allocLarge(unsigned int)
//{
//    mangled_ppc("?_allocLarge@hkLargeBlockAllocator@@IAAPAXI@Z");
//};

//protected: unsigned int hkLargeBlockAllocator::_findLargestTreeBlockSize(struct hkMemTreeChunk *, unsigned int)
//{
//    mangled_ppc("?_findLargestTreeBlockSize@hkLargeBlockAllocator@@IAAIPAUhkMemTreeChunk@@I@Z");
//};

//public: unsigned int hkLargeBlockAllocator::findLargestBlockSize(void)
//{
//    mangled_ppc("?findLargestBlockSize@hkLargeBlockAllocator@@QAAIXZ");
//};

//protected: void hkLargeBlockAllocator::_makeTopValid(void) const
//{
//    mangled_ppc("?_makeTopValid@hkLargeBlockAllocator@@IBAXXZ");
//};

//protected: void * hkLargeBlockAllocator::_allocFromTop(unsigned int)
//{
//    mangled_ppc("?_allocFromTop@hkLargeBlockAllocator@@IAAPAXI@Z");
//};

//protected: class hkBool hkLargeBlockAllocator::_resizeSingleBlockServerPage(unsigned int)
//{
//    mangled_ppc("?_resizeSingleBlockServerPage@hkLargeBlockAllocator@@IAA?AVhkBool@@I@Z");
//};

//protected: void * hkLargeBlockAllocator::_alloc(unsigned int)
//{
//    mangled_ppc("?_alloc@hkLargeBlockAllocator@@IAAPAXI@Z");
//};

//public: virtual void * hkLargeBlockAllocator::alloc(unsigned int)
//{
//    mangled_ppc("?alloc@hkLargeBlockAllocator@@UAAPAXI@Z");
//};

//public: virtual void * hkLargeBlockAllocator::criticalAlloc(unsigned int)
//{
//    mangled_ppc("?criticalAlloc@hkLargeBlockAllocator@@UAAPAXI@Z");
//};

//public: virtual void hkLargeBlockAllocator::criticalFree(void *, unsigned int)
//{
//    mangled_ppc("?criticalFree@hkLargeBlockAllocator@@UAAXPAXI@Z");
//};

//public: void hkLargeBlockAllocator::garbageCollect(void)
//{
//    mangled_ppc("?garbageCollect@hkLargeBlockAllocator@@QAAXXZ");
//};

//public: virtual class hkBool hkLargeBlockAllocator::isValidAlloc(void *)
//{
//    mangled_ppc("?isValidAlloc@hkLargeBlockAllocator@@UAA?AVhkBool@@PAX@Z");
//};

//public: virtual void hkLargeBlockAllocator::free(void *)
//{
//    mangled_ppc("?free@hkLargeBlockAllocator@@UAAXPAX@Z");
//};

//public: virtual unsigned int hkLargeBlockAllocator::getAllocatedSize(void const *, unsigned int)
//{
//    mangled_ppc("?getAllocatedSize@hkLargeBlockAllocator@@UAAIPBXI@Z");
//};

//public: virtual unsigned int hkLargeBlockAllocator::getAllocatedSizeWithOverhead(void *, unsigned int)
//{
//    mangled_ppc("?getAllocatedSizeWithOverhead@hkLargeBlockAllocator@@UAAIPAXI@Z");
//};

//public: void hkLargeBlockAllocator::forAllAllocs(void (*)(void *, unsigned int, void *), void *)
//{
//    mangled_ppc("?forAllAllocs@hkLargeBlockAllocator@@QAAXP6AXPAXI0@Z0@Z");
//};

//public: class hkLargeBlockAllocator::Iterator hkLargeBlockAllocator::getIterator(void)
//{
//    mangled_ppc("?getIterator@hkLargeBlockAllocator@@QAA?AVIterator@1@XZ");
//};

//public: class hkBool hkLargeBlockAllocator::nextBlock(class hkLargeBlockAllocator::Iterator &)
//{
//    mangled_ppc("?nextBlock@hkLargeBlockAllocator@@QAA?AVhkBool@@AAVIterator@1@@Z");
//};

//protected: unsigned int hkLargeBlockAllocator::_calculateUsed(void) const
//{
//    mangled_ppc("?_calculateUsed@hkLargeBlockAllocator@@IBAIXZ");
//};

//public: void hkLargeBlockAllocator::calculateStatistics(struct hkMemoryAllocator::MemoryStatistics &)
//{
//    mangled_ppc("?calculateStatistics@hkLargeBlockAllocator@@QAAXAAUMemoryStatistics@hkMemoryAllocator@@@Z");
//};

//public: unsigned int hkLargeBlockAllocator::calculateMemoryUsedByThisAllocator(void) const
//{
//    mangled_ppc("?calculateMemoryUsedByThisAllocator@hkLargeBlockAllocator@@QBAIXZ");
//};

//protected: bool hkLargeBlockAllocator::_checkUsedAlloc(void const *)
//{
//    mangled_ppc("?_checkUsedAlloc@hkLargeBlockAllocator@@IAA_NPBX@Z");
//};

//protected: class hkBool hkLargeBlockAllocator::_checkFreeChunk(struct hkMemChunk *)
//{
//    mangled_ppc("?_checkFreeChunk@hkLargeBlockAllocator@@IAA?AVhkBool@@PAUhkMemChunk@@@Z");
//};

//public: class hkBool hkLargeBlockAllocator::checkAllocations(void **, int)
//{
//    mangled_ppc("?checkAllocations@hkLargeBlockAllocator@@QAA?AVhkBool@@PAPAXH@Z");
//};

//protected: static void hkLargeBlockAllocator::_addAlloc(void *, unsigned int, void *)
//{
//    mangled_ppc("?_addAlloc@hkLargeBlockAllocator@@KAXPAXI0@Z");
//};

//public: static void hkLargeBlockAllocator::allocatorTest(class hkLargeBlockAllocator &, int)
//{
//    mangled_ppc("?allocatorTest@hkLargeBlockAllocator@@SAXAAV1@H@Z");
//};

//public: static void hkLargeBlockAllocator::selfTest(void)
//{
//    mangled_ppc("?selfTest@hkLargeBlockAllocator@@SAXXZ");
//};

//merged_83EF5F40
//{
//    mangled_ppc("merged_83EF5F40");
//};

//public: static void hkLargeBlockAllocator::operator delete(void *)
//{
//    mangled_ppc("??3hkLargeBlockAllocator@@SAXPAX@Z");
//};

//protected: static unsigned int hkLargeBlockAllocator::_padRequest(unsigned int)
//{
//    mangled_ppc("?_padRequest@hkLargeBlockAllocator@@KAII@Z");
//};

//protected: void hkLargeBlockAllocator::_markTreeMap(unsigned int)
//{
//    mangled_ppc("?_markTreeMap@hkLargeBlockAllocator@@IAAXI@Z");
//};

//protected: bool hkLargeBlockAllocator::_isTreeMapMarked(unsigned int) const
//{
//    mangled_ppc("?_isTreeMapMarked@hkLargeBlockAllocator@@IBA_NI@Z");
//};

//protected: static unsigned int hkLargeBlockAllocator::_computeTreeIndex(unsigned int)
//{
//    mangled_ppc("?_computeTreeIndex@hkLargeBlockAllocator@@KAII@Z");
//};

//protected: static int hkLargeBlockAllocator::_leftShiftForTreeIndex(int)
//{
//    mangled_ppc("?_leftShiftForTreeIndex@hkLargeBlockAllocator@@KAHH@Z");
//};

//protected: bool hkLargeBlockAllocator::_isOkAddress(void const *) const
//{
//    mangled_ppc("?_isOkAddress@hkLargeBlockAllocator@@IBA_NPBX@Z");
//};

//protected: void hkLargeBlockAllocator::_clearTreeMap(unsigned int)
//{
//    mangled_ppc("?_clearTreeMap@hkLargeBlockAllocator@@IAAXI@Z");
//};

//public: struct hkMemChunk * hkMemChunk::chunkPlusOffset(unsigned int)
//{
//    mangled_ppc("?chunkPlusOffset@hkMemChunk@@QAAPAU1@I@Z");
//};

//public: void hkMemChunk::setInuseAndPinuse(unsigned int)
//{
//    mangled_ppc("?setInuseAndPinuse@hkMemChunk@@QAAXI@Z");
//};

//public: void hkMemChunk::setSizeAndPinuseOfInuseChunk(unsigned int)
//{
//    mangled_ppc("?setSizeAndPinuseOfInuseChunk@hkMemChunk@@QAAXI@Z");
//};

//public: void hkMemChunk::setSizeAndPinuseOfFreeChunk(unsigned int)
//{
//    mangled_ppc("?setSizeAndPinuseOfFreeChunk@hkMemChunk@@QAAXI@Z");
//};

//public: void hkMemChunk::setFoot(unsigned int)
//{
//    mangled_ppc("?setFoot@hkMemChunk@@QAAXI@Z");
//};

//public: struct hkMemTreeChunk * hkMemTreeChunk::leftMostChild(void) const
//{
//    mangled_ppc("?leftMostChild@hkMemTreeChunk@@QBAPAU1@XZ");
//};

//protected: static unsigned int hkLargeBlockAllocator::_bitToIndex(unsigned int)
//{
//    mangled_ppc("?_bitToIndex@hkLargeBlockAllocator@@KAII@Z");
//};

//protected: static int hkLargeBlockAllocator::_leastBit(int)
//{
//    mangled_ppc("?_leastBit@hkLargeBlockAllocator@@KAHH@Z");
//};

//protected: static int hkLargeBlockAllocator::_leftBits(int)
//{
//    mangled_ppc("?_leftBits@hkLargeBlockAllocator@@KAHH@Z");
//};

//protected: static int hkLargeBlockAllocator::_indexToBit(int)
//{
//    mangled_ppc("?_indexToBit@hkLargeBlockAllocator@@KAHH@Z");
//};

//protected: class hkBool hkLargeBlockAllocator::_hasPages(void)
//{
//    mangled_ppc("?_hasPages@hkLargeBlockAllocator@@IAA?AVhkBool@@XZ");
//};

//public: bool hkMemChunk::isPinuse(void) const
//{
//    mangled_ppc("?isPinuse@hkMemChunk@@QBA_NXZ");
//};

//public: struct hkMemChunk * hkMemPage::getFirstChunk(void) const
//{
//    mangled_ppc("?getFirstChunk@hkMemPage@@QBAPAUhkMemChunk@@XZ");
//};

//public: struct hkMemChunk * hkMemPage::getFooter(void) const
//{
//    mangled_ppc("?getFooter@hkMemPage@@QBAPAUhkMemChunk@@XZ");
//};

//public: unsigned int hkMemPage::getMaxChunkSize(void) const
//{
//    mangled_ppc("?getMaxChunkSize@hkMemPage@@QBAIXZ");
//};

//public: struct hkMemChunk * hkMemChunk::nextChunk(void)
//{
//    mangled_ppc("?nextChunk@hkMemChunk@@QAAPAU1@XZ");
//};

//public: struct hkMemChunk * hkMemChunk::previousChunk(void)
//{
//    mangled_ppc("?previousChunk@hkMemChunk@@QAAPAU1@XZ");
//};

//public: char * hkMemPage::getStart(void) const
//{
//    mangled_ppc("?getStart@hkMemPage@@QBAPADXZ");
//};

//public: static struct hkMemChunk * hkMemChunk::toChunk(void *)
//{
//    mangled_ppc("?toChunk@hkMemChunk@@SAPAU1@PAX@Z");
//};

//public: static bool hkMemChunk::isAligned(void const *)
//{
//    mangled_ppc("?isAligned@hkMemChunk@@SA_NPBX@Z");
//};

//public: char * hkMemPage::getEnd(void)
//{
//    mangled_ppc("?getEnd@hkMemPage@@QAAPADXZ");
//};

//public: struct hkMemChunk * hkMemChunk::chunkMinusOffset(unsigned int)
//{
//    mangled_ppc("?chunkMinusOffset@hkMemChunk@@QAAPAU1@I@Z");
//};

//public: unsigned int hkMemChunk::getPayloadSize(void)
//{
//    mangled_ppc("?getPayloadSize@hkMemChunk@@QAAIXZ");
//};

//public: void hkMemChunk::setFreeWithPinuse(unsigned int, struct hkMemChunk *)
//{
//    mangled_ppc("?setFreeWithPinuse@hkMemChunk@@QAAXIPAU1@@Z");
//};

//public: void hkMemChunk::clearPinuse(void)
//{
//    mangled_ppc("?clearPinuse@hkMemChunk@@QAAXXZ");
//};

//public: hkLargeBlockAllocator::Iterator::Iterator(struct hkMemChunk *, struct hkMemPage *, struct hkMemChunk *)
//{
//    mangled_ppc("??0Iterator@hkLargeBlockAllocator@@QAA@PAUhkMemChunk@@PAUhkMemPage@@0@Z");
//};

//public: hkLargeBlockAllocator::Iterator::Iterator(void)
//{
//    mangled_ppc("??0Iterator@hkLargeBlockAllocator@@QAA@XZ");
//};

//public: hkPseudoRandomGenerator::hkPseudoRandomGenerator(int)
//{
//    mangled_ppc("??0hkPseudoRandomGenerator@@QAA@H@Z");
//};

//public: unsigned int hkPseudoRandomGenerator::getRand32(void)
//{
//    mangled_ppc("?getRand32@hkPseudoRandomGenerator@@QAAIXZ");
//};

//protected: static class hkBool hkLargeBlockAllocator::_comparePointers(void *, void *)
//{
//    mangled_ppc("?_comparePointers@hkLargeBlockAllocator@@KA?AVhkBool@@PAX0@Z");
//};

//public: hkArray<void *, struct hkContainerHeapAllocator>::hkArray<void *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAXUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<void *, struct hkContainerHeapAllocator>::pushBack(void *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAXUhkContainerHeapAllocator@@@@QAAXABQAX@Z");
//};

//protected: static bool hkLargeBlockAllocator::_okNext<struct hkMemChunk, struct hkMemChunk>(struct hkMemChunk const *, struct hkMemChunk const *)
//{
//    mangled_ppc("??$_okNext@UhkMemChunk@@U1@@hkLargeBlockAllocator@@KA_NPBUhkMemChunk@@0@Z");
//};

//char * hkAllocateStack<char>(int, char const *)
//{
//    mangled_ppc("??$hkAllocateStack@D@@YAPADHPBD@Z");
//};

//void hkDeallocateStack<void>(void *)
//{
//    mangled_ppc("??$hkDeallocateStack@X@@YAXPAX@Z");
//};

//public: hkArrayBase<void *>::hkArrayBase<void *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAX@@QAA@XZ");
//};

//public: void *& hkArrayBase<void *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAX@@QAAAAPAXH@Z");
//};

//public: int hkArrayBase<void *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAX@@QBAHXZ");
//};

//public: void hkArrayBase<void *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAX@@QAAXXZ");
//};

//public: void hkArrayBase<void *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAX@@QAAXH@Z");
//};

//public: void hkArrayBase<void *>::_pushBack(class hkMemoryAllocator &, void *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAX@@QAAXAAVhkMemoryAllocator@@ABQAX@Z");
//};

//public: void ** hkArrayBase<void *>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@PAX@@QAAPAPAXXZ");
//};

//public: hkArray<void *, struct hkContainerHeapAllocator>::~hkArray<void *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAXUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<void *>::~hkArrayBase<void *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAX@@QAA@XZ");
//};

//public: void hkArray<void *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAXUhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<void *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAX@@QBAHXZ");
//};

//public: void hkArrayBase<void *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAX@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<void *>(void **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAX@hkArrayUtil@@SAXPAPAXHU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<void *>(void **, int, void *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAX@hkArrayUtil@@SAXPAPAXHABQAXU?$hkTraitBool@$00@@@Z");
//};

