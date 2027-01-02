#pragma once
#ifndef __HKMAP_H__
#define __HKMAP_H__

/* ---------- headers */

#include "havok/hkbase/hkResult.h"

#include "havok/hkbase/hkNew.h"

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
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/PointerMap/hkMap.h"
#line 55
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMapBase)
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

    typedef Operations OPS;
    hkMapBase() : m_elem(HK_NULL), m_numElems(0), m_hashMod(-1) {}
    hkMapBase(void * mem, int sizeInBytes);
    ~hkMapBase();

    typedef Dummy * Iterator;
    Iterator findKey(Key key) const;
    void setValue(Iterator iterator, Value value);
    int insert(hkMemoryAllocator & alloc, Key key, Value value);
    Iterator findOrInsertKey(hkMemoryAllocator & alloc, Key key, Value value);
    int getCapacity() const { return (m_hashMod + 1) & NUM_ELEMS_MASK; }
    void * getMemStart() const { return m_elem; }
    hkBool wasReallocated() const { return (m_numElems & DONT_DEALLOCATE_FLAG) == 0; }
    void clearAndDeallocate(hkMemoryAllocator & alloc);
    void reserve(hkMemoryAllocator & alloc, int numElements);
    hkBool isOk() const;
    int getMemSize() const;
    static int getSizeInBytesFor(int numElements);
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
    enum { NUM_ELEMS_MASK = 0x7fffffff, DONT_DEALLOCATE_FLAG = 0x80000000, s_minimumCapacity = 8 };
    static int isPower2(unsigned int x) { return (x & (x - 1)) == 0; }
    void resizeTable(hkMemoryAllocator & alloc, int newcap);
    struct Pair;
    Pair * m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename Key, typename Value, typename Operations = hkMapOperations<Key>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<Key, Value, Operations>
{
public:
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/PointerMap/hkMap.h"
#line 181
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMap)
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

    typedef hkMapBase<Key, Value, Operations> Base;
    hkMap(void * mem, int sizeInBytes);
    typename Base::Iterator findOrInsertKey(Key key, Value value);
    void reserve(int numElements);
    void swap(hkMap & other);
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
    Iterator findOrInsertKey(Key key, Value value);
    hkBool isValid(Iterator it) const;
    Value getValue(Iterator it) const;
    void remove(Iterator it);

    Key getKey(Iterator iterator) const
    {
        return reinterpret_cast<Key>(m_map.getKey(iterator));
    }

    hkBool hasKey(Key key) const
    {
        return m_map.hasKey((unsigned long)key);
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

    int getMemSize() const { return m_map.getMemSize(); }
    void * getMemStart() const { return m_map.getMemStart(); }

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

