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

    int getSize() const;
    T & operator[](int index);
    void removeAtAndCopy(int index);

    hkSmallArray()
        : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG)
    {
    }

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

