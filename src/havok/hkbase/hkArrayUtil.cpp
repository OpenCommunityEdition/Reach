/* ---------- headers */

#include "havok\hkbase\hkArrayUtil.h"
#include <string.h>

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Container\\Array\\hkArrayUtil.cpp"

/* ---------- definitions */

typedef hkArrayBase<char> hkAnyArray;

/* ---------- public code */

void hkArrayUtil::_reserve(hkMemoryAllocator & alloc, void * array, int numElem, int sizeElem)
{
#line 20
    HK_ASSERT2(0x3b67c014, numElem >= 0, "Number of elements must not be negative");
    HK_ASSERT2(0x243bf8d1, sizeElem >= 0, "The size of an element must not be negative");

    hkAnyArray * self = static_cast<hkAnyArray *>(array);
    if (!(numElem >= self->getCapacity()))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x673429dd, "numElem >= self->getCapacity()", __FILE_HAVOK__, 25))
            __debugbreak();
    }
    if ((self->m_capacityAndFlags & hkAnyArray::DONT_DEALLOCATE_FLAG) == 0)
    {
        self->m_data = static_cast<char *>(alloc.bufRealloc(self->m_data, self->getCapacity(), numElem, sizeElem));
    }
    else
    {
        char * newData = static_cast<char *>(alloc.bufAlloc(numElem, sizeElem));
        memcpy(newData, self->m_data, self->m_size * sizeElem);
        self->m_data = newData;
    }
    self->m_capacityAndFlags = numElem;
}

void hkArrayUtil::_reserveMore(hkMemoryAllocator & alloc, void * array, int sizeElem)
{
#line 46
    HK_ASSERT2(0x5828d5cf, sizeElem >= 0, "The size of an element must not be negative");

    hkAnyArray * self = static_cast<hkAnyArray *>(array);
    int numElem = self->m_size ? self->m_size * 2 : 1;
    if ((self->m_capacityAndFlags & hkAnyArray::DONT_DEALLOCATE_FLAG) == 0)
    {
        self->m_data = static_cast<char *>(alloc.bufRealloc(self->m_data, self->getCapacity(), numElem, sizeElem));
    }
    else
    {
        char * newData = static_cast<char *>(alloc.bufAlloc(numElem, sizeElem));
        memcpy(newData, self->m_data, self->m_size * sizeElem);
        self->m_data = newData;
    }
    self->m_capacityAndFlags = numElem;
}

void hkArrayUtil::_reduce(hkMemoryAllocator & alloc, void * array, int sizeElem, char * inplaceMem, int requestedCapacity)
{
    hkAnyArray * self = static_cast<hkAnyArray *>(array);
#line 76
    HK_ASSERT2(0x5828d5f0, sizeElem >= 0, "The size of an element must not be negative");
    HK_ASSERT2(0x5828d5f1, (self->m_capacityAndFlags & hkAnyArray::DONT_DEALLOCATE_FLAG) == 0, "Don't call _reduce if the array is already optimal or preallocated.");

    if (inplaceMem && self->m_size < requestedCapacity)
    {
        memcpy(inplaceMem, self->m_data, self->m_size * sizeElem);
        alloc.bufFree(self->m_data, self->getCapacity(), sizeElem);
        self->m_data = inplaceMem;
        self->m_capacityAndFlags = requestedCapacity | hkAnyArray::DONT_DEALLOCATE_FLAG;
    }
    else
    {
#line 89
        HK_ASSERT2(0x5828d5f1, requestedCapacity >= self->m_size, "Can't reduce array");
        self->m_data = static_cast<char *>(alloc.bufRealloc(self->m_data, self->m_capacityAndFlags, requestedCapacity, sizeElem));
        self->m_capacityAndFlags = requestedCapacity;
    }
}
