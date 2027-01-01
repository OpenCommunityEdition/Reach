#pragma once

#include "havok/hkbase/hkMap.h"

template<typename Key, typename Value, typename Allocator>
inline hkPointerMap<Key, Value, Allocator>::hkPointerMap()
{
}

template<typename Key, typename Value, typename Allocator>
inline hkPointerMap<Key, Value, Allocator>::~hkPointerMap()
{
}

template<typename Key, typename Value, typename Allocator>
inline void hkPointerMap<Key, Value, Allocator>::clear()
{
    m_map.clear();
}

template<typename Key, typename Value, typename Allocator>
inline int hkPointerMap<Key, Value, Allocator>::insert(Key key, Value value)
{
    return m_map.insert((unsigned long)key, (unsigned long)value);
}

template<typename Key, typename Value, typename Allocator>
inline hkResult hkPointerMap<Key, Value, Allocator>::get(Key key, Value * value) const
{
    unsigned long result;
    if (m_map.get((unsigned long)key, &result) == HK_SUCCESS)
    {
        *value = (Value)result;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
