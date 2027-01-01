#pragma once
#ifndef __HKSMALLARRAY_H__
#define __HKSMALLARRAY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<typename T>
class hkSmallArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fff,
        LOCKED_FLAG = 0x4000,
        DONT_DEALLOCATE_FLAG = 0x8000
    };

    int getCapacity() const
    {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    T * m_data;
    unsigned short m_size;
    unsigned short m_capacityAndFlags;
};

namespace hkSmallArrayUtil
{
    void _reserve(void * array, int numElem, int sizeElem);
    void _reserveMore(void * array, int sizeElem);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSMALLARRAY_H__

