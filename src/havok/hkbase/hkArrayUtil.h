#pragma once
#ifndef __HKARRAYUTIL_H__
#define __HKARRAYUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkMemUtil.h"

#include "havok\hkbase\hkBaseTypes.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMemoryAllocator.h"

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkSmallArray.h"

/* ---------- constants */

/* ---------- definitions */

inline unsigned int hkNextPowerOf2(unsigned int size)
{
    --size;
    size |= size >> 16;
    size |= size >> 8;
    size |= size >> 4;
    size |= size >> 2;
    size |= size >> 1;
    return size + 1;
}

// The Omaha forward declarations use a different hkTraitBool template.
#ifndef __HAVOK_BASE_H__
template<typename T>
struct hkIsPodType<T *> : public hkTraitBool<true>
{
};

#define HK_UINT_IS_POD
template<>
struct hkIsPodType<unsigned int> : public hkTraitBool<true>
{
};

#define HK_USHORT_IS_POD
template<>
struct hkIsPodType<unsigned short> : public hkTraitBool<true>
{
};

template<>
struct hkIsPodType<int> : public hkTraitBool<true>
{
};

template<>
struct hkIsPodType<unsigned long> : public hkTraitBool<true>
{
};

template<>
struct hkIsPodType<signed char> : public hkTraitBool<true>
{
};

template<>
struct hkIsPodType<float> : public hkTraitBool<true>
{
};

template<>
struct hkIsPodType<__int64> : public hkTraitBool<true>
{
};

#endif

struct hkContainerTempAllocator
{
    hkMemoryAllocator & get(void * p);
};

struct hkPlacementNewArg;
void * operator new(unsigned int size, hkPlacementNewArg * address);

struct hkArrayUtil
{
    template<typename T>
    static inline void constructWithArray(T * p, int count, T const * source, hkTraitBool<true>)
    {
        for (int i = 0; i < count; ++i)
        {
            p[i] = source[i];
        }
    }

    template<typename T>
    static inline void constructWithArray(T * p, int count, T const * src, hkTraitBool<false>)
    {
        for (int i = 0; i < count; ++i)
        {
            ::new (reinterpret_cast<hkPlacementNewArg *>(p + i)) T(src[i]);
        }
    }

    template<typename T>
    static inline void constructWithCopy(T * p, int numElem, T const & value, hkTraitBool<false>)
    {
        for (int i = 0; i < numElem; ++i)
        {
            ::new (reinterpret_cast<hkPlacementNewArg *>(p + i)) T(value);
        }
    }

    template<typename T>
    static inline void constructWithCopy(T * p, int numElem, T const & value, hkTraitBool<true>)
    {
        for (int i = 0; i < numElem; ++i)
        {
            p[i] = value;
        }
    }

    template<typename T>
    static inline void construct(T * p, int numElem, hkTraitBool<false>)
    {
        for (int i = 0; i < numElem; ++i)
        {
            ::new (reinterpret_cast<hkPlacementNewArg *>(p + i)) T;
        }
    }

    template<typename T>
    static void construct(T * p, int numElem, hkTraitBool<true>);

    static void _reserve(hkMemoryAllocator & alloc, void * array, int numElem, int sizeElem);
    static void _reserveMore(hkMemoryAllocator & alloc, void * array, int sizeElem);
    static void _reduce(hkMemoryAllocator & alloc, void * array, int sizeElem, char * inplaceMem, int requestedCapacity);

    template<typename T>
    static inline void destruct(T * p, int numElem, hkTraitBool<false>)
    {
        for (int i = 0; i < numElem; ++i)
        {
            p[i].~T();
        }
    }

    template<typename T>
    static inline void destruct(T * p, int numElem, hkTraitBool<true>)
    {
    }
};

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Base/Container/Array/hkArray.inl"
#else
#define __FILE_HAVOK__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Container/Array/hkArray.inl"
#endif

template<typename T>
class hkArrayBase
{
public:
    typedef hkArrayBase<T> ThisType;

    inline static void * operator new(unsigned int n, void * p)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/Array/hkArray.h"
#line 58
        HK_ASSERT(0x77bb90a1, n == sizeof(ThisType));
#pragma pop_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Base/Container/Array/hkArray.inl"
#else
#define __FILE_HAVOK__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Container/Array/hkArray.inl"
#endif
        return p;
    }

    static void * operator new(unsigned int nbytes)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/Array/hkArray.h"
#line 58
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(ThisType));
#pragma pop_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Base/Container/Array/hkArray.inl"
#else
#define __FILE_HAVOK__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Container/Array/hkArray.inl"
#endif
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        FLAG_MASK = 0xC0000000,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    static void operator delete(void * p);

    inline hkArrayBase()
        : m_data(HK_NULL), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG)
    {
    }

    explicit hkArrayBase(hkFinishLoadedObjectFlag)
    {
    }

    inline hkArrayBase(T * buffer, int size, int capacity)
        : m_data(buffer)
        , m_size(size)
        , m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG)
    {
#line 181
        HK_ASSERT2(0x23483be5, size >= 0 && capacity >= 0, "Array size and capacity must be non-negative.");
        HK_ASSERT2(0x4234325a, size <= capacity, "The size must be consistent with the capacity as memory will not be allocated in constructor. Use 'setSize' to allocate memory if inplace capacity too small.");
    }

    inline ~hkArrayBase()
    {
#line 188
        HK_ASSERT2(0x1129f768, m_size==0, "Array elements not destructed");
        HK_ASSERT2(0x1129f769, m_capacityAndFlags&DONT_DEALLOCATE_FLAG, "Array memory not freed");
    }

    T & operator[](int i);
    T const & operator[](int i) const;

    void setSizeUnchecked(int size);

    inline void _setSize(hkMemoryAllocator & alloc, int size, T const & fillValue)
    {
        _reserve(alloc, size);
        hkArrayUtil::destruct(m_data + size, m_size - size, typename hkIsPodType<T>::type());
        hkArrayUtil::constructWithCopy(m_data + m_size, size - m_size, fillValue, typename hkIsPodType<T>::type());
        m_size = size;
    }

    inline void setOwnedData(T * data, int size, int capacity)
    {
#line 479
        HK_ASSERT(0x23483be5, size >= 0);
        HK_ASSERT(0x23483be5, size <= (capacity&~DONT_DEALLOCATE_FLAG));
        m_data = data;
        m_size = size;
        m_capacityAndFlags = capacity;
    }

    inline void _optimizeCapacity(hkMemoryAllocator & alloc, int freeSlots, int exact)
    {
        int capacity = exact ? m_size + freeSlots : hkNextPowerOf2(m_size + freeSlots);
        if (capacity < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), HK_NULL, capacity);
        }
    }

    inline void removeAtAndCopy(int index, int numToRemove)
    {
#line 242
        HK_ASSERT(0x453a6436, numToRemove > 0);
        HK_ASSERT(0x453a6437, index >= 0 && ((index + numToRemove) <= m_size));
        hkArrayUtil::destruct(m_data + index, numToRemove, typename hkIsPodType<T>::type());
        m_size -= numToRemove;
        hkMemUtil::memCpy<__alignof(T)>(m_data + index, m_data + index + numToRemove, (m_size - index) * sizeof(T));
    }

    inline void _setSize(hkMemoryAllocator & alloc, int size)
    {
        _reserve(alloc, size);
        hkArrayUtil::destruct(m_data + size, m_size - size, typename hkIsPodType<T>::type());
        hkArrayUtil::construct(m_data + m_size, size - m_size, typename hkIsPodType<T>::type());
        m_size = size;
    }

    inline void _reserve(hkMemoryAllocator & alloc, int numElements)
    {
        int capacity = getCapacity();
        if (capacity < numElements)
        {
            int doubled = capacity * 2;
            int newCapacity = numElements < doubled ? doubled : numElements;
            hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
        }
    }

    T * _expandAt(hkMemoryAllocator & alloc, int index, int count);
    inline T * _expandBy(hkMemoryAllocator & alloc, int numElements)
    {
        int oldSize = m_size;
        _reserve(alloc, m_size + numElements);
        hkArrayUtil::construct(m_data + m_size, numElements, typename hkIsPodType<T>::type());
        m_size += numElements;
        return m_data + oldSize;
    }

    inline T & back()
    {
#line 28
        HK_ASSERT(0x52595f9b, m_size);
        return m_data[m_size - 1];
    }

    inline T const & back() const
    {
#line 35
        HK_ASSERT(0x6e984e36, m_size);
        return m_data[m_size - 1];
    }

    inline void popBack(int numToRemove = 1)
    {
#line 283
        HK_ASSERT(0x5b57310e, m_size >= numToRemove);
        hkArrayUtil::destruct(m_data + m_size - numToRemove, numToRemove, typename hkIsPodType<T>::type());
        m_size -= numToRemove;
    }

    inline void pushBackUnchecked(T const & value)
    {
#line 303
        HK_ASSERT(0x3a2b4abb, m_size < getCapacity());
        hkArrayUtil::constructWithCopy(m_data + m_size, 1, value, typename hkIsPodType<T>::type());
        ++m_size;
    }

    inline void _append(hkMemoryAllocator & alloc, T const * t, int numToAppend)
    {
        int newSize = m_size + numToAppend;
        if (newSize > getCapacity())
        {
            _reserve(alloc, newSize);
        }
        hkArrayUtil::constructWithArray(m_data + m_size, numToAppend, t, typename hkIsPodType<T>::type());
        m_size = newSize;
    }

    inline void _pushBack(hkMemoryAllocator & alloc, T const & t)
    {
        if (m_size == getCapacity())
        {
#line 293
            HK_ASSERT2(0x76e453e4, ! ( ( &t >= m_data ) && ( &t < (m_data + m_size) ) ), "hkArrayBase::pushBack can't push back element of same array during resize");
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        ++m_size;
    }

    inline T * begin()
    {
        return m_data;
    }

    inline T * end()
    {
        return m_data + m_size;
    }

    inline T const * end() const
    {
        return m_data + m_size;
    }

    inline T const * begin() const
    {
        return m_data;
    }

    inline hkBool isEmpty() const { return m_size == 0; }

    int indexOf(T const & value, int start = 0, int end = -1) const;
    void removeAt(int index);
    void removeAtAndCopy(int index);

    inline void _useExternalArray(T * buffer, int capacity)
    {
#line 116
        HK_ASSERT(0x32f5348d, (m_data==HK_NULL) || (m_capacityAndFlags&DONT_DEALLOCATE_FLAG));
        HK_ASSERT2(0x23483be5, capacity >= 0, "Array capacity must be non-negative.");
        m_data = buffer;
        m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    }

    inline T * expandByUnchecked(int n)
    {
#line 359
        HK_ASSERT(0x5b7a4705, n >= 0);
        int oldSize = m_size;
        m_size = oldSize + n;
        hkArrayUtil::construct(m_data + oldSize, m_size - oldSize, typename hkIsPodType<T>::type());
        return m_data + oldSize;
    }

    inline void _insertAt(hkMemoryAllocator & alloc, int index, T const & value)
    {
        _insertAt(alloc, index, &value, 1);
    }

    inline void _insertAt(hkMemoryAllocator & alloc, int index, T const * values, int count)
    {
        _spliceInto(alloc, index, 0, values, count);
    }

    inline void _spliceInto(hkMemoryAllocator & alloc, int index, int numdel, T const * values, int count)
    {
#line 369
        HK_ASSERT(0x4cbc67c6, index >= 0 && index <= getSize());
        HK_ASSERT(0x4cbc67c7, numdel >= 0 && (index+numdel) <= getSize());
        int numToMove;
        {
            int newArraySize = count + m_size - numdel;
            numToMove = m_size - index - numdel;
            if (newArraySize > getCapacity())
            {
                _reserve(alloc, newArraySize);
            }
            hkArrayUtil::destruct(m_data + index, numdel, typename hkIsPodType<T>::type());
            hkMemUtil::memMove(m_data + index + count, m_data + index + numdel, numToMove * sizeof(T));
            hkArrayUtil::constructWithArray(m_data + index, count, values, typename hkIsPodType<T>::type());
            m_size = newArraySize;
        }
    }


    inline int getSize() const
    {
        return m_size;
    }

    inline int getCapacityAndFlags() const
    {
        return m_capacityAndFlags;
    }

    inline void _reserveExactly(hkMemoryAllocator & allocator, int capacity)
    {
        if (getCapacity() < capacity)
        {
            hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        }
    }

    inline int getCapacity() const
    {
        return (m_capacityAndFlags & CAPACITY_MASK);
    }

    inline T & _expandOne(hkMemoryAllocator & alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1, typename hkIsPodType<T>::type());
        return m_data[m_size++];
    }

    inline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    inline void _clearAndDeallocate(hkMemoryAllocator & alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity(), sizeof(T));
        }
        m_data = HK_NULL;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    static void copy(T * dst, T const * src, int n)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Base/Container/Array/hkArray.inl"
#else
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/Array/hkArray.inl"
#endif
#line 96
        HK_ASSERT(0x4543e433, (dst <= src) || (src+n <= dst));
#pragma pop_macro("__FILE_HAVOK__")
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

protected:
    hkArrayBase<T> & copyFromArray(hkMemoryAllocator & alloc, hkArrayBase<T> const & other, hkTraitBool<false>);

    hkArrayBase<T> & copyFromArray(hkMemoryAllocator & alloc, hkArrayBase<T> const & other, hkTraitBool<true>)
    {
        if (getCapacity() < other.getSize())
        {
            if (!(m_capacityAndFlags & DONT_DEALLOCATE_FLAG))
            {
                alloc.bufFree(m_data, getCapacity(), sizeof(T));
            }
            int capacity = other.getSize();
            m_data = static_cast<T *>(alloc.bufAlloc(capacity, sizeof(T)));
            m_capacityAndFlags = capacity;
        }
        m_size = other.getSize();
        copy(m_data, other.m_data, m_size);
        return *this;
    }

public:
    T * m_data;
    int m_size;
    int m_capacityAndFlags;
};

#pragma pop_macro("__FILE_HAVOK__")

template<typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
    friend struct hkArrayUtil;

protected:
    inline hkArray(hkArray const & arr)
    {
        int n = arr.getSize();
        T * p = n ? static_cast<T *>(Allocator().get(this).bufAlloc(n, sizeof(T))) : HK_NULL;
        int cap = n ? n : hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        hkArrayBase<T>::setOwnedData(p, n, cap);
        hkArrayUtil::constructWithArray(this->m_data, this->m_size, arr.m_data, typename hkIsPodType<T>::type());
    }

public:
    inline hkArray()
    {
    }

    hkArray & operator=(hkArray const & other)
    {
        this->copyFromArray(Allocator().get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }

    hkArray & operator=(hkArrayBase<T> const & other)
    {
        this->copyFromArray(Allocator().get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }

    explicit hkArray(int size);

    hkArray(int size, T const & fillValue)
    {
        T * dst = size ? static_cast<T *>(Allocator().get(this).bufAlloc(size, sizeof(T))) : HK_NULL;
        int len = size ? size : hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        hkArrayBase<T>::setOwnedData(dst, size, len);
        hkArrayUtil::constructWithCopy(m_data, m_size, fillValue, typename hkIsPodType<T>::type());
    }

    inline void optimizeCapacity(int freeSlots, int exact)
    {
        hkArrayBase<T>::_optimizeCapacity(Allocator().get(this), freeSlots, exact);
    }

    explicit hkArray(class hkFinishLoadedObjectFlag flag);
    T * expandAt(int index, int count);
    void setSize(int size);
    void setSize(int size, T const & fillValue);
    inline T & expandOne()
    {
        return hkArrayBase<T>::_expandOne(Allocator().get(this));
    }

    void swap(hkArray & a);
    void pushBack(T const & value);

    void reserve(int numElements);

    inline void insertAt(int index, T const * values, int count)
    {
        hkArrayBase<T>::_insertAt(Allocator().get(this), index, values, count);
    }

    inline void insertAt(int index, T const & value)
    {
        hkArrayBase<T>::_insertAt(Allocator().get(this), index, value);
    }

    inline T * expandBy(int numElements)
    {
        return hkArrayBase<T>::_expandBy(Allocator().get(this), numElements);
    }

    inline hkArray(T * buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity)
    {
    }

    inline ~hkArray()
    {
        clearAndDeallocate();
    }

    inline void reserveExactly(int capacity)
    {
        hkArrayBase<T>::_reserveExactly(Allocator().get(this), capacity);
    }

    inline void clearAndDeallocate()
    {
        hkArrayBase<T>::_clearAndDeallocate(Allocator().get(this));
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKARRAYUTIL_H__

