#pragma once
#ifndef __HKARRAYINLINE_H__
#define __HKARRAYINLINE_H__

#include "havok/hkbase/hkArrayUtil.h"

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

template<typename T>
inline T const & hkArrayBase<T>::operator[](int i) const
{
#line 21
    HK_ASSERT(0x264718f3, i >= 0 && i < m_size);
    return m_data[i];
}

#pragma pop_macro("__FILE_HAVOK__")

template<typename T, int N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    explicit hkInplaceArray(int size = 0)
        : hkArray<T, Allocator>(m_storage, size, N)
    {
    }

private:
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

#endif // __HKARRAYINLINE_H__
