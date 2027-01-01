#pragma once
#ifndef __HKMAP_H__
#define __HKMAP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryAllocator.h"

enum hkResult;

template<typename Key>
struct hkMapOperations;

template<typename Key, typename Value, typename Operations>
class hkMapBase
{
public:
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

template<typename Key, typename Value, typename Allocator>
class hkPointerMap
{
public:
    hkPointerMap();
    ~hkPointerMap();
    void clear();

private:
    struct Pair
    {
        Key key;
        Value value;
    };

    Pair * m_elem;
    int m_numElems;
    int m_hashMod;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMAP_H__

