/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkbase\hkSolverAllocator.h"

#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT

#define __FILE_HAVOK__ ".\\Memory\\Allocator\\Solver\\hkSolverAllocator.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkSolverAllocator::hkSolverAllocator()
    : m_buffer(HK_NULL), m_bufferEnd(HK_NULL), m_top(HK_NULL),
      m_numAllocations(0), m_peakInUse(0), m_freeList(m_elements, 0, 32)
{
}

hkSolverAllocator::~hkSolverAllocator()
{
}

void hkSolverAllocator::operator delete(void *)
{
    // The memory system owns the storage for this allocator.
}

void hkSolverAllocator::setBuffer(void * vbuffer, int size)
{
    hkCriticalSectionLock lock(&m_lock);
    m_freeList._useExternalArray(m_elements, 32);
    if (!m_freeList.isEmpty())
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "m_freeElems.isEmpty()" << "\n";
        ostr << "hkSolverAllocator still has memory allocated";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0321255, buf, __FILE_HAVOK__, 32))
        {
            __debugbreak();
        }
    }
#line 33
    HK_ASSERT2(0xf0321254, 0 == int (hkUlong(vbuffer) & 0x0f), "Your input buffer must be 16 byte aligned");
    char * buffer = static_cast<char *>(vbuffer);
    m_buffer = buffer;
    m_top = buffer;
    m_bufferEnd = buffer + size;
    m_numAllocations = 0;
}

void * hkSolverAllocator::blockAlloc(int)
{
#line 44
    HK_ASSERT2(0xf034dfe4, false, "Can only use hkSolverAllocator for solver memory");
    return HK_NULL;
}

void hkSolverAllocator::blockFree(void *, int)
{
#line 50
    HK_ASSERT2(0xf034dfe5, false, "Can only use hkSolverAllocator for solver memory");
}

void * hkSolverAllocator::bufAlloc(int & reqNumInOut, int sizeElem)
{
#line 55
    HK_ASSERT2(0xf034dfe6, sizeElem == 1, "Can only use hkSolverAllocator for solver memory");
    HK_ASSERT2(0xf034dff6, (reqNumInOut&0xf) == 0, "Your size must be 16 byte aligned");

    hkCriticalSectionLock lock(&m_lock);
    int size = reqNumInOut;
    int bestSize = 0x07ffffff;
    int bestIndex = -1;
    if (m_numAllocations + 1 >= 2 * m_freeList.getCapacity() - m_freeList.getSize())
    {
        return HK_NULL;
    }

    for (int i = m_freeList.getSize() - 1; i >= 0; --i)
    {
        int freeSize = m_freeList[i].m_size;
        if (freeSize < size)
        {
            continue;
        }
        if (freeSize >= bestSize)
        {
            continue;
        }
        bestSize = freeSize;
        bestIndex = i;
    }

    if (bestIndex < 0)
    {
        if (m_bufferEnd - m_buffer < size)
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "m_bufferEnd - m_bufferStart >= size" << "\n";
            ostr << "You requested a solver buffer allocation, which is bigger than the solver buffer size, please run Havok with Memory Limiting enabled or increase your solver buffer size (see hkSolverAllocator)";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf032de54, buf, __FILE_HAVOK__, 93))
            {
                __debugbreak();
            }
        }
        int available = m_bufferEnd - m_top;
        if (available >= size)
        {
            char * p = m_top;
            m_top += size;
            reqNumInOut = size;
            ++m_numAllocations;
            unsigned int inUse = m_top - m_buffer;
            if (inUse > m_peakInUse)
            {
                m_peakInUse = inUse;
            }
            return p;
        }
        return HK_NULL;
    }

    Element & e = m_freeList[bestIndex];
#line 112
    HK_ASSERT(0xf0325dfe, e.m_size >= size);
    char * ptr = e.m_start;
    if (bestSize * 2 > size * 3 && size > 1024)
    {
        reqNumInOut = size;
        e.m_size -= size;
        e.m_start += size;
    }
    else
    {
        reqNumInOut = e.m_size;
        m_freeList.removeAtAndCopy(bestIndex);
    }
    ++m_numAllocations;
    {
        unsigned int inUse = m_top - m_buffer;
        if (inUse > m_peakInUse)
        {
            m_peakInUse = inUse;
        }
    }
    return ptr;
}

void hkSolverAllocator::bufFree(void * p, int size, int sizeElem)
{
#line 137
    HK_ASSERT2(0xf034dfe7, sizeElem == 1, "Can only use hkSolverAllocator for solver memory");
    hkCriticalSectionLock lock(&m_lock);
    --m_numAllocations;
    char * start = static_cast<char *>(p);
    char * end = start + size;
    if (!(end <= m_bufferEnd && start >= m_buffer && size > 0) &&
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0dfed34,
            "end <= m_bufferEnd && start >= m_bufferStart && size > 0", __FILE_HAVOK__, 143))
    {
        __debugbreak();
    }

    if (end == m_top)
    {
        m_top -= size;
        while (m_freeList.getSize() && m_freeList.back().getEnd() == start)
        {
            m_top = m_freeList.back().m_start;
            m_freeList.popBack();
        }
        return;
    }
    if (!m_freeList.getSize())
    {
        Element * e = m_freeList.expandByUnchecked(1);
        e->m_start = start;
        e->m_size = size;
        return;
    }

    int i;
    for (i = m_freeList.getSize() - 1; i >= 0; --i)
    {
        Element & e = m_freeList[i];
        if (e.m_start < start)
        {
            break;
        }
    }
    if (i >= 0)
    {
        Element & prev = m_freeList[i];
        if (prev.getEnd() == start)
        {
            prev.m_size += size;
            if (i < m_freeList.getSize() - 1 && end == m_freeList[i + 1].m_start)
            {
                prev.m_size += m_freeList[i + 1].m_size;
                m_freeList.removeAtAndCopy(i + 1);
            }
            return;
        }
    }
    if (i < m_freeList.getSize() - 1)
    {
        Element & next = m_freeList[i + 1];
        if (next.m_start == end)
        {
            next.m_size += size;
            next.m_start = start;
            return;
        }
    }
    {
        Element e;
        e.m_start = start;
        e.m_size = size;
        // The fixed free list never grows. The original XDK call passes no allocator.
        // Binding a null reference here is undefined in standard C++ and specific to this target.
        m_freeList._insertAt(*static_cast<hkMemoryAllocator *>(HK_NULL), i + 1, e);
    }
}

bool hkSolverAllocator::canAllocSingleBlock(int numBytes)
{
    return numBytes <= m_bufferEnd - m_buffer;
}

void hkSolverAllocator::getMemoryStatistics(MemoryStatistics & stats)
{
    stats.m_allocated = hkGetByteOffset(m_buffer, m_bufferEnd);
    stats.m_available = m_bufferEnd - m_top;
    stats.m_inUse = m_top - m_buffer;
    stats.m_peakInUse = m_peakInUse;
}

void hkSolverAllocator::resetPeakMemoryStatistics()
{
    m_peakInUse = m_top - m_buffer;
}

int hkSolverAllocator::getAllocatedSize(void const *, int numBytes)
{
    return numBytes;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkSolverAllocator::`RTTI Complete Object Locator'; // "??_R4hkSolverAllocator@@6B@"
// hkSolverAllocator::`RTTI Class Hierarchy Descriptor'; // "??_R3hkSolverAllocator@@8"
// hkSolverAllocator::`RTTI Base Class Array'; // "??_R2hkSolverAllocator@@8"
// hkSolverAllocator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkSolverAllocator@@8"
// class hkSolverAllocator::`RTTI Type Descriptor'; // "??_R0?AVhkSolverAllocator@@@8"

// public: hkSolverAllocator::hkSolverAllocator(void);
// public: virtual hkSolverAllocator::~hkSolverAllocator(void);
// public: void hkSolverAllocator::setBuffer(void *, int);
// public: virtual void * hkSolverAllocator::blockAlloc(int);
// public: virtual void hkSolverAllocator::blockFree(void *, int);
// public: virtual void * hkSolverAllocator::bufAlloc(int &, int);
// public: virtual void hkSolverAllocator::bufFree(void *, int, int);
// public: virtual bool hkSolverAllocator::canAllocSingleBlock(int);
// public: virtual void hkSolverAllocator::getMemoryStatistics(struct hkMemoryAllocator::MemoryStatistics &);
// public: virtual void hkSolverAllocator::resetPeakMemoryStatistics(void);
// public: virtual int hkSolverAllocator::getAllocatedSize(void const *, int);
// merged_83EC4A50;
// public: static void hkSolverAllocator::operator delete(void *);
// public: char * hkSolverAllocator::Element::getEnd(void);
// public: hkArrayBase<struct hkSolverAllocator::Element>::hkArrayBase<struct hkSolverAllocator::Element>(struct hkSolverAllocator::Element *, int, int);
// public: void hkArrayBase<struct hkSolverAllocator::Element>::_useExternalArray(struct hkSolverAllocator::Element *, int);
// public: hkArrayBase<struct hkSolverAllocator::Element>::~hkArrayBase<struct hkSolverAllocator::Element>(void);
// public: struct hkSolverAllocator::Element & hkArrayBase<struct hkSolverAllocator::Element>::operator[](int);
// public: struct hkSolverAllocator::Element & hkArrayBase<struct hkSolverAllocator::Element>::back(void);
// public: int hkArrayBase<struct hkSolverAllocator::Element>::getSize(void) const;
// public: int hkArrayBase<struct hkSolverAllocator::Element>::getCapacity(void) const;
// public: class hkBool hkArrayBase<struct hkSolverAllocator::Element>::isEmpty(void) const;
// public: void hkArrayBase<struct hkSolverAllocator::Element>::removeAtAndCopy(int);
// public: void hkArrayBase<struct hkSolverAllocator::Element>::popBack(int);
// public: struct hkSolverAllocator::Element * hkArrayBase<struct hkSolverAllocator::Element>::expandByUnchecked(int);
// public: void hkArrayBase<struct hkSolverAllocator::Element>::_insertAt(class hkMemoryAllocator &, int, struct hkSolverAllocator::Element const &);
// public: void hkArrayBase<struct hkSolverAllocator::Element>::_insertAt(class hkMemoryAllocator &, int, struct hkSolverAllocator::Element const *, int);
// public: static void hkArrayUtil::destruct<struct hkSolverAllocator::Element>(struct hkSolverAllocator::Element *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkSolverAllocator::Element>(struct hkSolverAllocator::Element *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<struct hkSolverAllocator::Element>::_spliceInto(class hkMemoryAllocator &, int, int, struct hkSolverAllocator::Element const *, int);
// public: void hkArrayBase<struct hkSolverAllocator::Element>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::constructWithArray<struct hkSolverAllocator::Element>(struct hkSolverAllocator::Element *, int, struct hkSolverAllocator::Element const *, struct hkTraitBool<0>);

//public: hkSolverAllocator::hkSolverAllocator(void)
//{
//    mangled_ppc("??0hkSolverAllocator@@QAA@XZ");
//};

//public: virtual hkSolverAllocator::~hkSolverAllocator(void)
//{
//    mangled_ppc("??1hkSolverAllocator@@UAA@XZ");
//};

//public: void hkSolverAllocator::setBuffer(void *, int)
//{
//    mangled_ppc("?setBuffer@hkSolverAllocator@@QAAXPAXH@Z");
//};

//public: virtual void * hkSolverAllocator::blockAlloc(int)
//{
//    mangled_ppc("?blockAlloc@hkSolverAllocator@@UAAPAXH@Z");
//};

//public: virtual void hkSolverAllocator::blockFree(void *, int)
//{
//    mangled_ppc("?blockFree@hkSolverAllocator@@UAAXPAXH@Z");
//};

//public: virtual void * hkSolverAllocator::bufAlloc(int &, int)
//{
//    mangled_ppc("?bufAlloc@hkSolverAllocator@@UAAPAXAAHH@Z");
//};

//public: virtual void hkSolverAllocator::bufFree(void *, int, int)
//{
//    mangled_ppc("?bufFree@hkSolverAllocator@@UAAXPAXHH@Z");
//};

//public: virtual bool hkSolverAllocator::canAllocSingleBlock(int)
//{
//    mangled_ppc("?canAllocSingleBlock@hkSolverAllocator@@UAA_NH@Z");
//};

//public: virtual void hkSolverAllocator::getMemoryStatistics(struct hkMemoryAllocator::MemoryStatistics &)
//{
//    mangled_ppc("?getMemoryStatistics@hkSolverAllocator@@UAAXAAUMemoryStatistics@hkMemoryAllocator@@@Z");
//};

//public: virtual void hkSolverAllocator::resetPeakMemoryStatistics(void)
//{
//    mangled_ppc("?resetPeakMemoryStatistics@hkSolverAllocator@@UAAXXZ");
//};

//public: virtual int hkSolverAllocator::getAllocatedSize(void const *, int)
//{
//    mangled_ppc("?getAllocatedSize@hkSolverAllocator@@UAAHPBXH@Z");
//};

//merged_83EC4A50
//{
//    mangled_ppc("merged_83EC4A50");
//};

//public: static void hkSolverAllocator::operator delete(void *)
//{
//    mangled_ppc("??3hkSolverAllocator@@SAXPAX@Z");
//};

//public: char * hkSolverAllocator::Element::getEnd(void)
//{
//    mangled_ppc("?getEnd@Element@hkSolverAllocator@@QAAPADXZ");
//};

//public: hkArrayBase<struct hkSolverAllocator::Element>::hkArrayBase<struct hkSolverAllocator::Element>(struct hkSolverAllocator::Element *, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@UElement@hkSolverAllocator@@@@QAA@PAUElement@hkSolverAllocator@@HH@Z");
//};

//public: void hkArrayBase<struct hkSolverAllocator::Element>::_useExternalArray(struct hkSolverAllocator::Element *, int)
//{
//    mangled_ppc("?_useExternalArray@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAXPAUElement@hkSolverAllocator@@H@Z");
//};

//public: hkArrayBase<struct hkSolverAllocator::Element>::~hkArrayBase<struct hkSolverAllocator::Element>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UElement@hkSolverAllocator@@@@QAA@XZ");
//};

//public: struct hkSolverAllocator::Element & hkArrayBase<struct hkSolverAllocator::Element>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAAAUElement@hkSolverAllocator@@H@Z");
//};

//public: struct hkSolverAllocator::Element & hkArrayBase<struct hkSolverAllocator::Element>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAAAUElement@hkSolverAllocator@@XZ");
//};

//public: int hkArrayBase<struct hkSolverAllocator::Element>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UElement@hkSolverAllocator@@@@QBAHXZ");
//};

//public: int hkArrayBase<struct hkSolverAllocator::Element>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UElement@hkSolverAllocator@@@@QBAHXZ");
//};

//public: class hkBool hkArrayBase<struct hkSolverAllocator::Element>::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@UElement@hkSolverAllocator@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct hkSolverAllocator::Element>::removeAtAndCopy(int)
//{
//    mangled_ppc("?removeAtAndCopy@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkSolverAllocator::Element>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAXH@Z");
//};

//public: struct hkSolverAllocator::Element * hkArrayBase<struct hkSolverAllocator::Element>::expandByUnchecked(int)
//{
//    mangled_ppc("?expandByUnchecked@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAPAUElement@hkSolverAllocator@@H@Z");
//};

//public: void hkArrayBase<struct hkSolverAllocator::Element>::_insertAt(class hkMemoryAllocator &, int, struct hkSolverAllocator::Element const &)
//{
//    mangled_ppc("?_insertAt@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAXAAVhkMemoryAllocator@@HABUElement@hkSolverAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkSolverAllocator::Element>::_insertAt(class hkMemoryAllocator &, int, struct hkSolverAllocator::Element const *, int)
//{
//    mangled_ppc("?_insertAt@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAXAAVhkMemoryAllocator@@HPBUElement@hkSolverAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkSolverAllocator::Element>(struct hkSolverAllocator::Element *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UElement@hkSolverAllocator@@@hkArrayUtil@@SAXPAUElement@hkSolverAllocator@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkSolverAllocator::Element>(struct hkSolverAllocator::Element *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UElement@hkSolverAllocator@@@hkArrayUtil@@SAXPAUElement@hkSolverAllocator@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<struct hkSolverAllocator::Element>::_spliceInto(class hkMemoryAllocator &, int, int, struct hkSolverAllocator::Element const *, int)
//{
//    mangled_ppc("?_spliceInto@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAXAAVhkMemoryAllocator@@HHPBUElement@hkSolverAllocator@@H@Z");
//};

//public: void hkArrayBase<struct hkSolverAllocator::Element>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UElement@hkSolverAllocator@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::constructWithArray<struct hkSolverAllocator::Element>(struct hkSolverAllocator::Element *, int, struct hkSolverAllocator::Element const *, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithArray@UElement@hkSolverAllocator@@@hkArrayUtil@@SAXPAUElement@hkSolverAllocator@@HPBU12@U?$hkTraitBool@$0A@@@@Z");
//};

