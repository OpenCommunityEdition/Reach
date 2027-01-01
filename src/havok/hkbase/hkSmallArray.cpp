/* ---------- headers */

#include "havok\hkbase\hkSmallArray.h"

#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <string.h>

#define __FILE_HAVOK__ ".\\Container\\Array\\hkSmallArray.cpp"

void hkSmallArrayUtil::_reserve(void * array, int numElem, int sizeElem)
{
#line 24
    HK_ASSERT2(0x3b67c014, numElem >= 0, "Number of elements must not be negative");
    HK_ASSERT2(0x243bf8d1, sizeElem >= 0, "The size of an element must not be negative");

    char * dest = hkAllocateChunk<char>(numElem * sizeElem, 24);
    hkSmallArray<char> * buffer = static_cast<hkSmallArray<char> *>(array);
    memcpy(dest, buffer->m_data, buffer->m_size * sizeElem);
    if (!(buffer->m_capacityAndFlags & hkSmallArray<char>::DONT_DEALLOCATE_FLAG))
        hkDeallocateChunk(buffer->m_data, buffer->getCapacity() * sizeElem, 24);
    buffer->m_data = dest;
    buffer->m_capacityAndFlags = static_cast<unsigned short>(numElem | (buffer->m_capacityAndFlags & hkSmallArray<char>::LOCKED_FLAG));
}

void hkSmallArrayUtil::_reserveMore(void * array, int sizeElem)
{
#line 48
    HK_ASSERT2(0x5828d5cf, sizeElem >= 0, "The size of an element must not be negative");

    hkSmallArray<char> * buffer = static_cast<hkSmallArray<char> *>(array);
    int capacity = buffer->m_size ? 2 * buffer->m_size : 1;
    char * dest = hkAllocateChunk<char>(capacity * sizeElem, 24);
    memcpy(dest, buffer->m_data, buffer->m_size * sizeElem);
    if (!(buffer->m_capacityAndFlags & hkSmallArray<char>::DONT_DEALLOCATE_FLAG))
        hkDeallocateChunk(buffer->m_data, buffer->getCapacity() * sizeElem, 24);
    buffer->m_data = dest;
    buffer->m_capacityAndFlags = static_cast<unsigned short>(capacity | (buffer->m_capacityAndFlags & hkSmallArray<char>::LOCKED_FLAG));
}

/* ---------- private code */

/* ---------- reverse engineering */

// void hkSmallArrayUtil::_reserve(void *, int, int);
// void hkSmallArrayUtil::_reserveMore(void *, int);
// public: int hkSmallArray<char>::getCapacity(void) const;

//void hkSmallArrayUtil::_reserve(void *, int, int)
//{
//    mangled_ppc("?_reserve@hkSmallArrayUtil@@YAXPAXHH@Z");
//};

//void hkSmallArrayUtil::_reserveMore(void *, int)
//{
//    mangled_ppc("?_reserveMore@hkSmallArrayUtil@@YAXPAXH@Z");
//};

//public: int hkSmallArray<char>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkSmallArray@D@@QBAHXZ");
//};

