#pragma once
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkMath.h"

template<typename Key>
struct hkMapOperations
{
    static unsigned int hash(Key key, unsigned int mod) { return ((static_cast<unsigned int>(key) >> 4) * 0x9e3779b1) & mod; }
    static int isValid(Key key) { return key != Key(-1); }
    static void invalidate(Key & key) { key = Key(-1); }
    static int equal(Key a, Key b) { return a == b; }
};

template<>
struct hkMapOperations<int>
{
    static unsigned int hash(int key, unsigned int mod) { return (static_cast<unsigned int>(key) * 0x9e3779b1u) & mod; }
    static int isValid(int key) { return key != -1; }
    static void invalidate(int & key) { key = -1; }
    static int equal(int a, int b) { return a == b; }
};

template<typename T>
struct hkMapOperations<T *>
{
    static unsigned int hash(T * key, unsigned int mask)
    {
        return ((reinterpret_cast<hkUlong>(key) >> 4) * 0x9e3779b1u) & mask;
    }

    static void invalidate(T * & key)
    {
        key = reinterpret_cast<T *>(-1);
    }

    static int isValid(T * key)
    {
        return key != reinterpret_cast<T *>(-1);
    }

    static int equal(T * a, T * b)
    {
        return a == b;
    }
};

template<typename Key, typename Value, typename Operations>
struct hkMapBase<Key, Value, Operations>::Pair
{
    Key key;
    Value val;
};

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/PointerMap/hkMap.h"

template<typename Key, typename Value, typename Operations>
inline int hkMapBase<Key, Value, Operations>::getSize() const
{
    return m_numElems & NUM_ELEMS_MASK;
}

template<typename Key, typename Value, typename Operations>
inline hkBool hkMapBase<Key, Value, Operations>::hasKey(Key key) const
{
    return isValid(findKey(key));
}

template<typename Key, typename Value, typename Operations>
inline typename hkMapBase<Key, Value, Operations>::Iterator hkMapBase<Key, Value, Operations>::getIterator() const
{
    int i;
    for (i = 0; i <= m_hashMod; ++i)
    {
        if (OPS::isValid(m_elem[i].key))
            break;
    }
    return reinterpret_cast<Iterator>(i);
}

template<typename Key, typename Value, typename Operations>
inline Key hkMapBase<Key, Value, Operations>::getKey(Iterator iterator) const
{
    int i = reinterpret_cast<int>(iterator);
#line 233
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
    return m_elem[i].key;
}

template<typename Key, typename Value, typename Operations>
inline Value hkMapBase<Key, Value, Operations>::getValue(Iterator iterator) const
{
    int i = reinterpret_cast<int>(iterator);
#line 241
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
    return m_elem[i].val;
}

template<typename Key, typename Value, typename Operations>
inline void hkMapBase<Key, Value, Operations>::setValue(Iterator iterator, Value value)
{
    int i = reinterpret_cast<int>(iterator);
#line 249
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
    m_elem[i].val = value;
}

template<typename Key, typename Value, typename Operations>
inline typename hkMapBase<Key, Value, Operations>::Iterator hkMapBase<Key, Value, Operations>::getNext(Iterator iterator) const
{
    int i = reinterpret_cast<int>(iterator);
#line 257
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
    for (++i; i <= m_hashMod; ++i)
    {
        if (OPS::isValid(m_elem[i].key))
            break;
    }
    return reinterpret_cast<Iterator>(i);
}

template<typename Key, typename Value, typename Operations>
inline hkBool hkMapBase<Key, Value, Operations>::isValid(Iterator iterator) const
{
    int i = reinterpret_cast<int>(iterator);
#line 275
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod+1);
    return i <= m_hashMod;
}

template<typename Key, typename Value, typename Operations, typename Allocator>
inline hkMap<Key, Value, Operations, Allocator>::hkMap(int initialCapacity)
{
    reserve(initialCapacity);
}

template<typename Key, typename Value, typename Operations, typename Allocator>
inline hkMap<Key, Value, Operations, Allocator>::hkMap(void * mem, int sizeInBytes) : Base(mem, sizeInBytes)
{
}

template<typename Key, typename Value, typename Operations, typename Allocator>
inline hkMap<Key, Value, Operations, Allocator>::~hkMap()
{
    Base::clearAndDeallocate(Allocator().get(this));
}

template<typename Key, typename Value, typename Operations, typename Allocator>
inline int hkMap<Key, Value, Operations, Allocator>::insert(Key key, Value value)
{
    return Base::insert(Allocator().get(this), key, value);
}

template<typename Key, typename Value, typename Operations, typename Allocator>
inline typename hkMapBase<Key, Value, Operations>::Iterator hkMap<Key, Value, Operations, Allocator>::findOrInsertKey(Key key, Value value)
{
    return Base::findOrInsertKey(Allocator().get(this), key, value);
}

template<typename Key, typename Value, typename Operations, typename Allocator>
inline void hkMap<Key, Value, Operations, Allocator>::reserve(int numElements)
{
    Base::reserve(Allocator().get(this), numElements);
}

template<typename Key, typename Value, typename Operations, typename Allocator>
inline void hkMap<Key, Value, Operations, Allocator>::swap(hkMap & other)
{
    typename Base::Pair * elem = this->m_elem;
    int count = this->m_numElems;
    int mask = this->m_hashMod;
    this->m_elem = other.m_elem;
    this->m_numElems = other.m_numElems;
    this->m_hashMod = other.m_hashMod;
    other.m_elem = elem;
    other.m_numElems = count;
    other.m_hashMod = mask;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/PointerMap/hkMap.cxx"
#define hkSizeOf(T) static_cast<int>(sizeof(T))
#define HK_NEXT_MULTIPLE_OF(n,x) (((x) + ((n)-1)) & ~((n)-1))

template<typename Key, typename Value, typename Operations>
inline hkMapBase<Key, Value, Operations>::hkMapBase(void * mem, int sizeInBytes)
{
    int maxKeys = sizeInBytes / sizeof(Pair);
#line 35
    HK_ASSERT(0x6129a7bc, maxKeys >= s_minimumCapacity);
    HK_ASSERT(0x549309be, isPower2(maxKeys));
    m_elem = static_cast<Pair *>(mem);
    m_numElems = DONT_DEALLOCATE_FLAG;
    m_hashMod = maxKeys - 1;
    HK_ASSERT(0x549309bf, (maxKeys*hkSizeOf(Pair)) == sizeInBytes);
    for (int i = 0; i < maxKeys; ++i)
        OPS::invalidate(m_elem[i].key);
}

template<typename Key, typename Value, typename Operations>
inline hkMapBase<Key, Value, Operations>::~hkMapBase()
{
#line 73
    HK_ASSERT2(0x2a1ebb4e, (m_numElems & DONT_DEALLOCATE_FLAG) || (m_elem == HK_NULL), "memory not freed");
}

template<typename Key, typename Value, typename Operations>
inline int hkMapBase<Key, Value, Operations>::insert(hkMemoryAllocator & alloc, Key key, Value value)
{
#line 79
    HK_ASSERT2(0x19291575, OPS::isValid(key), "pointer map keys must not be the empty value");
    int numElems = m_numElems & NUM_ELEMS_MASK;
    if (numElems + numElems > m_hashMod)
        resizeTable(alloc, m_hashMod + m_hashMod + 2);

    int isNew = 1;
    unsigned int i;
    for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        if (OPS::equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].val = value;
    return isNew;
}

template<typename Key, typename Value, typename Operations>
inline typename hkMapBase<Key, Value, Operations>::Iterator hkMapBase<Key, Value, Operations>::findKey(Key key) const
{
    if (m_hashMod > 0)
    {
        for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
                return reinterpret_cast<Iterator>(i);
        }
    }
    return reinterpret_cast<Iterator>(m_hashMod + 1);
}

template<typename Key, typename Value, typename Operations>
inline typename hkMapBase<Key, Value, Operations>::Iterator hkMapBase<Key, Value, Operations>::findOrInsertKey(hkMemoryAllocator & alloc, Key key, Value value)
{
#line 132
    HK_ASSERT2(0x19291575, OPS::isValid(key), "pointer map keys must not be the empty value");
    int numElems = m_numElems & NUM_ELEMS_MASK;
    if (numElems + numElems > m_hashMod)
        resizeTable(alloc, m_hashMod + m_hashMod + 2);

    unsigned int i;
    for (i = OPS::hash(key, m_hashMod); ; i = (i + 1) & m_hashMod)
    {
        if (OPS::equal(m_elem[i].key, key))
            return reinterpret_cast<Iterator>(i);
        else if (!OPS::isValid(m_elem[i].key))
        {
            m_elem[i].key = key;
            m_elem[i].val = value;
            ++m_numElems;
            return reinterpret_cast<Iterator>(i);
        }
    }
}

template<typename Key, typename Value, typename Operations>
inline Value hkMapBase<Key, Value, Operations>::getWithDefault(Key key, Value fallback) const
{
    if (m_hashMod > 0)
    {
        for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
                return m_elem[i].val;
        }
    }
    return fallback;
}

template<typename Key, typename Value, typename Operations>
inline hkResult hkMapBase<Key, Value, Operations>::get(Key key, Value * value) const
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        *value = getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template<typename Key, typename Value, typename Operations>
inline hkResult hkMapBase<Key, Value, Operations>::remove(Key key)
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        remove(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template<typename Key, typename Value, typename Operations>
inline void hkMapBase<Key, Value, Operations>::remove(Iterator it)
{
#line 195
    HK_ASSERT(0x5a6d564c, isValid(it));
    HK_ASSERT(0x5a6d564d, getSize() > 0);
    unsigned int i = reinterpret_cast<unsigned int>(it);
    --m_numElems;
    OPS::invalidate(m_elem[i].key);

    unsigned int lo = (i + m_hashMod) & m_hashMod;
    while (OPS::isValid(m_elem[lo].key))
        lo = (lo + m_hashMod) & m_hashMod;
    lo = (lo + 1) & m_hashMod;

    unsigned int empty = i;
    for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        unsigned int hash = OPS::hash(m_elem[i].key, m_hashMod);
        if (i >= lo && hash > empty)
            continue;
        else if (i < empty && (hash > empty || hash <= i))
            continue;
        else if (hash > empty && hash < lo)
            continue;
#line 248
        HK_ASSERT(0x45e3d455, i != empty);
        HK_ASSERT(0x5ef0d6c0, i != lo);
        m_elem[empty].key = m_elem[i].key;
        m_elem[empty].val = m_elem[i].val;
        OPS::invalidate(m_elem[i].key);
        empty = i;
    }
}

template<typename Key, typename Value, typename Operations>
inline int hkMapBase<Key, Value, Operations>::getMemSize() const
{
    return (m_hashMod + 1) * sizeof(Pair);
}

template<typename Key, typename Value, typename Operations>
inline hkBool hkMapBase<Key, Value, Operations>::isOk() const
{
    int count = 0;
    int i;
    for (i = 0; i <= m_hashMod; ++i)
        count += OPS::isValid(m_elem[i].key);
#line 326
    HK_ASSERT(0x26f64ec4, count == (m_numElems & static_cast<int>(NUM_ELEMS_MASK)));

    for (i = 0; i <= m_hashMod; ++i)
    {
        if (OPS::isValid(m_elem[i].key))
        {
            unsigned int j = OPS::hash(m_elem[i].key, m_hashMod);
            while (!OPS::equal(m_elem[j].key, m_elem[i].key))
            {
                j = (j + 1) & m_hashMod;
#line 337
                HK_ASSERT(0x4f6528df, OPS::isValid(m_elem[j].key));
            }
        }
    }
    return true;
}

template<typename Key, typename Value, typename Operations>
inline void hkMapBase<Key, Value, Operations>::clear()
{
    int capacity = m_hashMod + 1;
    for (int i = 0; i < capacity; ++i)
        OPS::invalidate(m_elem[i].key);
    m_numElems &= DONT_DEALLOCATE_FLAG;
}

template<typename Key, typename Value, typename Operations>
inline void hkMapBase<Key, Value, Operations>::clearAndDeallocate(hkMemoryAllocator & alloc)
{
    clear();
    if (!(m_numElems & DONT_DEALLOCATE_FLAG))
    {
        alloc.blockFree(m_elem, (m_hashMod + 1) * sizeof(Pair));
        m_numElems |= DONT_DEALLOCATE_FLAG;
    }
}

template<typename Key, typename Value, typename Operations>
inline void hkMapBase<Key, Value, Operations>::reserve(hkMemoryAllocator & alloc, int numElements)
{
#line 276
    HK_ASSERT(0x4d0c5314, numElements >= 0 && (m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 <= numElements * 3);
    int required = 2 * numElements;
    int capacity = s_minimumCapacity;
    while (capacity < required)
        capacity *= 2;
    resizeTable(alloc, capacity);
}

template<typename Key, typename Value, typename Operations>
inline int hkMapBase<Key, Value, Operations>::getSizeInBytesFor(int numElements)
{
    int required = 2 * numElements;
    int capacity;
    for (capacity = s_minimumCapacity; capacity < required; capacity *= 2)
    {
    }
    return capacity * sizeof(Pair);
}

template<typename Key, typename Value, typename Operations>
inline void hkMapBase<Key, Value, Operations>::resizeTable(hkMemoryAllocator & alloc, int newcap)
{
    newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
#line 288
    HK_ASSERT2(0x57c91b4a, m_numElems < newcap, "table size is not big enough");
    HK_ASSERT2(0x6c8f2576, HK_NEXT_MULTIPLE_OF(2, newcap) == newcap, "table size should be a power of 2");

    int dontDeallocate = m_numElems & DONT_DEALLOCATE_FLAG;
    int oldcap = m_hashMod + 1;
    Pair * oldelem = m_elem;
    m_elem = static_cast<Pair *>(alloc.blockAlloc(newcap * sizeof(Pair)));
    for (int i = 0; i < newcap; ++i)
        OPS::invalidate(m_elem[i].key);
    m_numElems = 0;
    m_hashMod = newcap - 1;
    for (int i = 0; i < oldcap; ++i)
    {
        if (OPS::isValid(oldelem[i].key))
            insert(alloc, oldelem[i].key, oldelem[i].val);
    }
    if (!dontDeallocate)
        alloc.blockFree(oldelem, oldcap * sizeof(Pair));
}

#undef __FILE_HAVOK__

#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/PointerMultiMap/hkMultiMap.h"

template<typename Key, typename Value, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    typedef Dummy * Iterator;

    hkMultiMap()
    {
        const int capacity = 16;
        hkMemoryAllocator & alloc = Allocator().get(this);
        m_elem = static_cast<Pair *>(alloc.blockAlloc(capacity * sizeof(Pair)));
        m_numElems = 0;
        m_hashMod = capacity - 1;
        clear();
    }

    ~hkMultiMap()
    {
        if (!(m_numElems & DONT_DEALLOCATE_FLAG))
        {
            hkMemoryAllocator & alloc = Allocator().get(this);
            alloc.blockFree(m_elem, (m_hashMod + 1) * sizeof(Pair));
        }
    }

    Iterator getIterator() const
    {
        int i;
        for (i = 0; i <= m_hashMod; ++i)
        {
            if (OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }
        return reinterpret_cast<Iterator>(i);
    }

    Value getValue(Iterator it) const
    {
        int i = reinterpret_cast<int>(it);
#line 214
        HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
        return m_elem[i].value;
    }

    Iterator getNext(Iterator it) const
    {
        int i = reinterpret_cast<int>(it);
#line 230
        HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
        for (++i; i <= m_hashMod; ++i)
        {
            if (OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }
        return reinterpret_cast<Iterator>(i);
    }

    Iterator getNext(Iterator it, Key key) const
    {
        int i = reinterpret_cast<int>(it);
#line 245
        HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
        ++i;
        for (;;)
        {
            for (; i <= m_hashMod; ++i)
            {
                if (!OPS::isValid(m_elem[i].key))
                {
                    return reinterpret_cast<Iterator>(m_hashMod + 1);
                }
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(i);
                }
            }
            i = 0;
        }
    }

    hkBool isValid(Iterator it) const
    {
        int i = reinterpret_cast<int>(it);
#line 276
        HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod+1);
        return i <= m_hashMod;
    }

    Iterator findKey(Key key) const
    {
        for (int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(i);
            }
        }
        return reinterpret_cast<Iterator>(m_hashMod + 1);
    }

    void insert(Key key, Value value);
    void clear();

protected:
    enum { NUM_ELEMS_MASK = 0x7fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void resizeTable(int newcap);

    struct Pair
    {
        Key key;
        Value value;
    };

    Pair * m_elem;
    int m_numElems;
    int m_hashMod;
};

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/PointerMultiMap/hkMultiMap.cxx"

template<typename Key, typename Value, typename OPS, typename Allocator>
void hkMultiMap<Key, Value, OPS, Allocator>::insert(Key key, Value value)
{
#line 182
    HK_ASSERT2(0x19291575, OPS::isValid(key), "pointer map keys must not be the empty value");
    int size = m_numElems & NUM_ELEMS_MASK;
    if (size + size > m_hashMod)
    {
        resizeTable(m_hashMod + m_hashMod + 2);
    }

    int i;
    for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        // Multiple values may share a key. Continue to the first empty slot.
    }
    ++m_numElems;
    m_elem[i].key = key;
    m_elem[i].value = value;
}

template<typename Key, typename Value, typename OPS, typename Allocator>
void hkMultiMap<Key, Value, OPS, Allocator>::clear()
{
    int capacity = m_hashMod + 1;
    for (int i = 0; i < capacity; ++i)
    {
        OPS::invalidate(m_elem[i].key);
    }
    m_numElems &= DONT_DEALLOCATE_FLAG;
}

template<typename Key, typename Value, typename OPS, typename Allocator>
void hkMultiMap<Key, Value, OPS, Allocator>::resizeTable(int newcap)
{
#line 406
    HK_ASSERT2(0x57c91b4a, m_numElems < newcap, "table size is not big enough");
    HK_ASSERT2(0x6c8f2576, HK_NEXT_MULTIPLE_OF(2, newcap) == newcap, "table size should be a power of 2");
    int dontDeallocate = m_numElems & DONT_DEALLOCATE_FLAG;
    int oldCapacity = m_hashMod + 1;
    Pair * oldElems = m_elem;
    hkMemoryAllocator & alloc = Allocator().get(this);
    m_elem = static_cast<Pair *>(alloc.blockAlloc(newcap * sizeof(Pair)));
    for (int i = 0; i < newcap; ++i)
    {
        OPS::invalidate(m_elem[i].key);
    }
    m_numElems = 0;
    m_hashMod = newcap - 1;
    for (int i = 0; i < oldCapacity; ++i)
    {
        if (OPS::isValid(oldElems[i].key))
        {
            insert(oldElems[i].key, oldElems[i].value);
        }
    }
    if (!dontDeallocate)
    {
        alloc.blockFree(oldElems, oldCapacity * sizeof(Pair));
    }
}

#undef __FILE_HAVOK__

#undef hkSizeOf
#undef HK_NEXT_MULTIPLE_OF
#pragma pop_macro("__FILE_HAVOK__")
