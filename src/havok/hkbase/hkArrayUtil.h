#pragma once
#ifndef __HKARRAYUTIL_H__
#define __HKARRAYUTIL_H__

/* ---------- headers */

#include "havok\hkbase\hkBaseTypes.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMemoryAllocator.h"

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

/* ---------- constants */

/* ---------- definitions */

// The Omaha forward declarations use a different hkTraitBool template.
#ifndef __HAVOK_BASE_H__
template<typename T>
struct hkIsPodType<T *> : public hkTraitBool<true>
{
};

template<>
struct hkIsPodType<int> : public hkTraitBool<true>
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

#endif

struct hkContainerTempAllocator
{
    hkMemoryAllocator & get(void * p);
};

struct hkArrayUtil
{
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        FLAG_MASK = 0xC0000000,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    inline T * begin()
    {
        return m_data;
    }

    inline T const * begin() const
    {
        return m_data;
    }

    inline hkBool isEmpty() const { return m_size == 0; }

    inline int getSize() const
    {
        return m_size;
    }

    inline int getCapacity() const
    {
        return (m_capacityAndFlags & CAPACITY_MASK);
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

    T * m_data;
    int m_size;
    int m_capacityAndFlags;
};

#pragma pop_macro("__FILE_HAVOK__")

template<typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    inline hkArray()
    {
    }

    explicit hkArray(int size);

    explicit hkArray(class hkFinishLoadedObjectFlag flag);
    void setSize(int size);
    void setSize(int size, T const & fillValue);
    void pushBack(T const & value);

    inline hkArray(T * buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity)
    {
    }

    inline ~hkArray()
    {
        clearAndDeallocate();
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

