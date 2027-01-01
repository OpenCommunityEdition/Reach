#pragma once

#include "havok/hkbase/hkMap.h"

template<typename Key, typename Value, typename Allocator>
inline typename hkPointerMap<Key, Value, Allocator>::Iterator hkPointerMap<Key, Value, Allocator>::getIterator() const
{
    return m_map.getIterator();
}

template<typename Key, typename Value, typename Allocator>
inline typename hkPointerMap<Key, Value, Allocator>::Iterator hkPointerMap<Key, Value, Allocator>::getNext(Iterator it) const
{
    return m_map.getNext(it);
}

template<typename Key, typename Value, typename Allocator>
inline hkBool hkPointerMap<Key, Value, Allocator>::isValid(Iterator it) const
{
    return m_map.isValid(it);
}

template<typename Key, typename Value, typename Allocator>
inline Value hkPointerMap<Key, Value, Allocator>::getValue(Iterator it) const
{
    return (Value)m_map.getValue(it);
}

template<typename Key, typename Value, typename Allocator>
inline void hkPointerMap<Key, Value, Allocator>::remove(Iterator it)
{
    m_map.remove(it);
}

template<typename Key, typename Value, typename Allocator>
inline int hkPointerMap<Key, Value, Allocator>::getSize() const
{
    return m_map.getSize();
}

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

template<typename Key, typename Value, typename Allocator>
inline Value hkPointerMap<Key, Value, Allocator>::getWithDefault(Key key, Value fallback) const
{
    return (Value)m_map.getWithDefault((unsigned long)key, (unsigned long)fallback);
}

template<typename Key, typename Value, typename Allocator>
inline typename hkPointerMap<Key, Value, Allocator>::Iterator hkPointerMap<Key, Value, Allocator>::findOrInsertKey(Key key, Value value)
{
    return m_map.findOrInsertKey((unsigned long)key, (unsigned long)value);
}

template<typename Key, typename Value, typename Allocator>
inline typename hkPointerMap<Key, Value, Allocator>::Iterator hkPointerMap<Key, Value, Allocator>::findKey(Key key) const
{
    return m_map.findKey((unsigned long)key);
}

template<typename Key, typename Value, typename Allocator>
inline void hkPointerMap<Key, Value, Allocator>::setValue(Iterator it, Value value)
{
    m_map.setValue(it, (unsigned long)value);
}

