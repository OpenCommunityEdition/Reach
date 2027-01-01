#pragma once
#ifndef __HKMAP_H__
#define __HKMAP_H__

/* ---------- headers */

#include "havok/hkbase/hkResult.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryAllocator.h"

enum hkResult;
class Dummy;

template<typename Key>
struct hkMapOperations;

template<typename Key, typename Value, typename Operations>
class hkMapBase
{
public:
    typedef Dummy * Iterator;
    Key getKey(Iterator iterator) const;
    Value getValue(Iterator it) const;
    Iterator getIterator() const;
    Iterator getNext(Iterator it) const;
    hkBool isValid(Iterator it) const;
    void remove(Iterator it);
    int getSize() const;
    hkResult get(Key key, Value * value) const;
    hkBool hasKey(Key key) const;
    Value getWithDefault(Key key, Value fallback) const;
    hkResult remove(Key key);
    void clear();

protected:
    struct Pair;
    Pair * m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename Key, typename Value, typename Operations = hkMapOperations<Key>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<Key, Value, Operations>
{
public:
    explicit hkMap(int initialCapacity = 0);
    ~hkMap();
    int insert(Key key, Value value);
};

template<typename Key, typename Value, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap;

template<typename Key, typename Value, typename Allocator>
class hkPointerMap
{
public:
    typedef Dummy * Iterator;

    int insert(Key key, Value value);
    hkResult get(Key key, Value * value) const;

    Value getWithDefault(Key key, Value fallback) const;
    Iterator getIterator() const;
    Iterator getNext(Iterator iterator) const;
    Iterator findKey(Key key) const;
    hkBool isValid(Iterator it) const;
    Value getValue(Iterator it) const;
    void remove(Iterator it);

    Key getKey(Iterator iterator) const
    {
        return reinterpret_cast<Key>(m_map.getKey(iterator));
    }

    hkBool hasKey(Key key) const
    {
        return m_map.hasKey(reinterpret_cast<unsigned long>(key));
    }

    hkResult remove(Key key)
    {
        return m_map.remove((unsigned long)key);
    }

    hkPointerMap();
    ~hkPointerMap();
    void setValue(Iterator it, Value value);
    int getSize() const;
    void clear();

private:
    struct Pair
    {
        Key key;
        Value value;
    };

    hkMap<unsigned long, unsigned long, hkMapOperations<unsigned long>, Allocator> m_map;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMAP_H__

