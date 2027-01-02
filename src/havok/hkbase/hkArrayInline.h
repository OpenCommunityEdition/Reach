#pragma once
#ifndef __HKARRAYINLINE_H__
#define __HKARRAYINLINE_H__

#include "havok/hkbase/hkArrayUtil.h"

template<typename T>
inline hkArrayBase<T> & hkArrayBase<T>::copyFromArray(hkMemoryAllocator & alloc, hkArrayBase<T> const & other, hkTraitBool<false>)
{
    int count = m_size;
    int copySize = other.getSize();
    int size = copySize > count ? count : copySize;
    _reserve(alloc, copySize);
    hkArrayUtil::destruct(m_data + copySize, count - copySize, typename hkIsPodType<T>::type());
    copy(m_data, other.m_data, size);
    hkArrayUtil::constructWithArray(m_data + size, copySize - size, other.m_data + size, typename hkIsPodType<T>::type());
    m_size = copySize;
    return *this;
}

#include "havok/hkbase/hkMemUtil.h"

template<typename T>
inline int hkArrayBase<T>::indexOf(T const & value, int start, int end) const
{
    if (end < 0)
    {
        end = m_size;
    }
    for (int i = start; i < end; ++i)
    {
        if (m_data[i] == value)
        {
            return i;
        }
    }
    return -1;
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Base/Container/Array/hkArray.inl"
#else
#define __FILE_HAVOK__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Container/Array/hkArray.inl"
#endif

template<typename T>
inline T & hkArrayBase<T>::operator[](int i)
{
#line 14
    HK_ASSERT(0x394e9c6c, i >= 0 && i < m_size);
    return m_data[i];
}

template<typename T, typename Allocator>
inline T * hkArray<T, Allocator>::expandAt(int index, int count)
{
    return hkArrayBase<T>::_expandAt(Allocator().get(this), index, count);
}

template<typename T>
inline T * hkArrayBase<T>::_expandAt(hkMemoryAllocator & alloc, int index, int count)
{
#line 405
    HK_ASSERT(0x2723cc08, index >= 0 && index <= m_size);
    const int newsize = count + m_size;
    const int numtomove = m_size - index;
    if (newsize > getCapacity())
    {
        _reserve(alloc, newsize);
    }
    hkMemUtil::memMove(m_data + index + count, m_data + index, numtomove * sizeof(T));
    hkArrayUtil::construct(m_data + index, count, typename hkIsPodType<T>::type());
    m_size = newsize;
    return m_data + index;
}

template<typename T>
inline void hkArrayBase<T>::removeAt(int index)
{
#line 219
    HK_ASSERT(0x63bab20a, index >= 0 && index < m_size);
    hkArrayUtil::destruct(m_data + index, 1, typename hkIsPodType<T>::type());
    --m_size;
    if (m_size != index)
    {
        hkMemUtil::memCpyOneAligned<sizeof(T), __alignof(T)>(m_data + index, m_data + m_size);
    }
}

template<typename T>
inline T const & hkArrayBase<T>::operator[](int i) const
{
#line 21
    HK_ASSERT(0x264718f3, i >= 0 && i < m_size);
    return m_data[i];
}

template<typename T>
inline void hkArrayBase<T>::removeAtAndCopy(int index)
{
#line 232
    HK_ASSERT(0x453a6437, index >= 0 && index < m_size);
    hkArrayUtil::destruct(&m_data[index], 1, typename hkIsPodType<T>::type());
    --m_size;
    hkMemUtil::memCpy<__alignof(T)>(&m_data[index], &m_data[index] + 1, (m_size - index) * sizeof(T));
}


template<typename T, typename Allocator>
inline hkArray<T, Allocator>::hkArray(int size)
{
    T * storage = size ? static_cast<T *>(Allocator().get(this).bufAlloc(size, sizeof(T))) : HK_NULL;
    {
        int capacity = size ? size : DONT_DEALLOCATE_FLAG;
        setOwnedData(storage, size, capacity);
    }
    hkArrayUtil::construct(m_data, size, typename hkIsPodType<T>::type());
}

template<typename T>
inline void hkArrayBase<T>::setSizeUnchecked(int n)
{
#line 329
    HK_ASSERT(0x39192e68, n <= getCapacity());
    hkArrayUtil::destruct(m_data + n, m_size - n, typename hkIsPodType<T>::type());
    hkArrayUtil::construct(m_data + m_size, n - m_size, typename hkIsPodType<T>::type());
    m_size = n;
}

template<typename T, typename Allocator>
inline void hkArray<T, Allocator>::setSize(int size, T const & fillValue)
{
    hkArrayBase<T>::_setSize(Allocator().get(this), size, fillValue);
}

template<typename T, typename Allocator>
inline void hkArray<T, Allocator>::swap(hkArray & a)
{
#line 544
    HK_ASSERT(0xf032e612, 0==(hkArrayBase<T>::m_capacityAndFlags&hkArrayBase<T>::DONT_DEALLOCATE_FLAG) || hkArrayBase<T>::m_data == HK_NULL);
    HK_ASSERT(0xf032e613, 0==(a.m_capacityAndFlags&hkArrayBase<T>::DONT_DEALLOCATE_FLAG) || a.m_data == HK_NULL);

    T * data = m_data;
    m_data = a.m_data;
    a.m_data = data;
    int n = m_size;
    m_size = a.m_size;
    a.m_size = n;
    int capacityAndFlags = m_capacityAndFlags;
    m_capacityAndFlags = a.m_capacityAndFlags;
    a.m_capacityAndFlags = capacityAndFlags;
}

#pragma pop_macro("__FILE_HAVOK__")

template<typename T>
inline void hkArrayUtil::construct(T *, int, hkTraitBool<true>)
{
    // POD elements require no initialization when growing the array.
}

template<typename T, typename Allocator>
inline void hkArray<T, Allocator>::setSize(int size)
{
    hkArrayBase<T>::_setSize(Allocator().get(this), size);
}

template<typename T, int N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    inline hkArray<T, Allocator> & operator=(hkInplaceArray const & other)
    {
        return hkArray<T, Allocator>::operator=(other);
    }

    void optimizeCapacity(int freeSlots, int exact)
    {
        if (!(this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG))
        {
            int capacity = exact ? this->m_size + freeSlots : hkNextPowerOf2(this->m_size + freeSlots);
            if (capacity < N)
                hkArrayUtil::_reduce(Allocator().get(this), this, sizeof(T), reinterpret_cast<char *>(m_storage), N);
            else if (capacity < this->getCapacity())
                hkArrayUtil::_reduce(Allocator().get(this), this, sizeof(T), HK_NULL, capacity);
        }
    }

    explicit hkInplaceArray(int size = 0)
        : hkArray<T, Allocator>(m_storage, size, N)
    {
    }

private:
    friend class hkpWorldOperationUtil;
    T m_storage[N];
};

template<typename T, typename Allocator>
inline hkArray<T, Allocator>::hkArray(hkFinishLoadedObjectFlag flag)
    : hkArrayBase<T>(flag)
{
}

template<typename T, typename Allocator>
inline void hkArray<T, Allocator>::pushBack(T const & value)
{
    hkArrayBase<T>::_pushBack(Allocator().get(this), value);
}

template<typename T, int N>
class hkInplaceArrayAligned16 : public hkArray<T>
{
public:
    explicit hkInplaceArrayAligned16(int size = 0)
        : hkArray<T>(reinterpret_cast<T *>(m_storage), size, N)
    {
    }

private:
    __declspec(align(16)) hkUint8 m_storage[N * sizeof(T)];
};

template<typename T>
class __declspec(align(16)) hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int numElements);
    ~hkLocalArray();
    hkBool wasReallocated() const;

private:
    T * m_localMemory;
};

template<typename T, typename Allocator>
inline void hkArray<T, Allocator>::reserve(int numElements)
{
    hkArrayBase<T>::_reserve(Allocator().get(this), numElements);
}

#include "havok/hkbase/hkMemoryRouter.h"

template<typename T>
inline hkLocalArray<T>::hkLocalArray(int numElements)
{
    this->m_data = hkAllocateStack<T>(numElements, HK_NULL);
    this->m_capacityAndFlags = numElements | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
}

template<typename T>
inline hkLocalArray<T>::~hkLocalArray()
{
    if (!wasReallocated())
    {
        this->clear();
    }
    hkDeallocateStack(m_localMemory);
}

template<typename T>
inline hkBool hkLocalArray<T>::wasReallocated() const
{
    return m_localMemory != this->m_data;
}

#endif // __HKARRAYINLINE_H__
