#pragma once
#ifndef __HKSMALLARRAY_H__
#define __HKSMALLARRAY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"

template<typename T>
void hkDeallocateChunk(T * data, int count, int memoryClass);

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
    hkBool isEmpty() const;
    T * begin() { return m_data; }
    T const * begin() const { return m_data; }
    T * end() { return m_data + m_size; }
    T const * end() const { return m_data + m_size; }
    T & operator[](int index);
    T & back();
    void popBack(int numRemove = 1);
    void insertAt(int index, T const & t);
    void insertAt(int index, T const * t, int numtoinsert);
    void reserve(int numElements);
    hkBool isLocked();
    T const & operator[](int index) const;
    void removeAt(int index);
    void removeAtAndCopy(int index);
    void clearAndDeallocate();
    void pushBack(T const & t);

    int indexOf(T const & value) const
    {
        for (int i = 0; i < m_size; ++i)
        {
            if (m_data[i] == value)
            {
                return i;
            }
        }
        return -1;
    }

    hkSmallArray()
        : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG)
    {
    }

    ~hkSmallArray()
    {
        releaseMemory();
    }

    int getCapacity() const
    {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    T * m_data;
    unsigned short m_size;
    unsigned short m_capacityAndFlags;

protected:
    void releaseMemory()
    {
        if (!(m_capacityAndFlags & DONT_DEALLOCATE_FLAG))
        {
            hkDeallocateChunk(m_data, getCapacity(), 24);
        }
    }
};

namespace hkSmallArrayUtil
{
    void _reserve(void * array, int numElem, int sizeElem);
    void _reserveMore(void * array, int sizeElem);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/Array/hkSmallArray.inl"

template<typename T>
inline int hkSmallArray<T>::getSize() const
{
    return m_size;
}


template<typename T>
inline void hkSmallArray<T>::clearAndDeallocate()
{
    releaseMemory();
    m_data = HK_NULL;
    m_size = 0;
    m_capacityAndFlags = hkUint16(DONT_DEALLOCATE_FLAG | (m_capacityAndFlags & LOCKED_FLAG));
}

template<typename T>
inline hkBool hkSmallArray<T>::isEmpty() const
{
    return m_size == 0;
}

template<typename T>
inline T & hkSmallArray<T>::operator[](int i)
{
#line 48
    HK_ASSERT(0x394e9c6c, i >= 0 && i < m_size);
    return m_data[i];
}

template<typename T>
inline T & hkSmallArray<T>::back()
{
#line 78
    HK_ASSERT(0x52595f9b, m_size);
    return m_data[m_size - 1];
}

template<typename T>
inline void hkSmallArray<T>::popBack(int numRemove)
{
#line 262
    HK_ASSERT(0x5b57310e, m_size >= hkUint16(numRemove));
    m_size = hkUint16(m_size - numRemove);
}

template<typename T>
inline hkBool hkSmallArray<T>::isLocked()
{
    return (m_capacityAndFlags & LOCKED_FLAG) != 0;
}

template<typename T>
inline void hkSmallArray<T>::reserve(int numElements)
{
    int capacity = getCapacity();
    if (capacity < numElements)
    {
        if (isLocked())
        {
#line 226
            HK_WARN(0xf3768206, "hkArray::reserve on locked array. Destructor (memory dealloc) will not be called.");
        }
        int cap2 = capacity * 2;
        int newCapacity = numElements < cap2 ? cap2 : numElements;
        hkSmallArrayUtil::_reserve(this, newCapacity, sizeof(T));
    }
}

template<typename T>
inline void hkSmallArray<T>::insertAt(int index, T const * t, int numtoinsert)
{
#line 238
    HK_ASSERT(0x4cbc67c5, index >= 0 && index <= getSize());
    int numElems = numtoinsert + m_size;
    int numMove = m_size - index;
    if (numElems > getCapacity())
    {
        reserve(numElems);
    }
    hkMemUtil::memCpyBackwards(m_data + index + numtoinsert, m_data + index, numMove * sizeof(T));
    hkMemUtil::memCpyBackwards(m_data + index, t, numtoinsert * sizeof(T));
    m_size = hkUint16(numElems);
}

template<typename T>
inline void hkSmallArray<T>::insertAt(int index, T const & t)
{
    insertAt(index, &t, 1);
}

template<typename T>
inline T const & hkSmallArray<T>::operator[](int i) const
{
#line 56
    HK_ASSERT(0x264718f3, i >= 0 && i < m_size);
    return m_data[i];
}

template<typename T>
inline void hkSmallArray<T>::removeAtAndCopy(int index)
{
#line 120
    HK_ASSERT(0x453a6437, index >= 0 && index < m_size);
    --m_size;
    for (int i = index; i < m_size; ++i)
    {
        m_data[i] = m_data[i + 1];
    }
}

template<typename T>
inline void hkSmallArray<T>::removeAt(int i)
{
#line 111
    HK_ASSERT(0x63bab20a, i >= 0 && i < m_size);
    --m_size;
    m_data[i] = m_data[m_size];
}

template<typename T>
inline void hkSmallArray<T>::pushBack(T const & t)
{
    if (m_size == getCapacity())
    {
        if (isLocked())
        {
#line 165
            HK_WARN(0xf3768206, "hkArray::pushBack on locked array. Destructor (memory dealloc) will not be called.");
        }
        hkSmallArrayUtil::_reserveMore(this, sizeof(T));
    }
    m_data[m_size] = t;
    ++m_size;
}

#pragma pop_macro("__FILE_HAVOK__")

#endif // __HKSMALLARRAY_H__

