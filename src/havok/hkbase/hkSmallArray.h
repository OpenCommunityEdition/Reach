#pragma once
#ifndef __HKSMALLARRAY_H__
#define __HKSMALLARRAY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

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
    T & operator[](int index);
    T const & operator[](int index) const;
    void removeAtAndCopy(int index);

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
inline T & hkSmallArray<T>::operator[](int i)
{
#line 48
    HK_ASSERT(0x394e9c6c, i >= 0 && i < m_size);
    return m_data[i];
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

#pragma pop_macro("__FILE_HAVOK__")

#endif // __HKSMALLARRAY_H__

