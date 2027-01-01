#include "havok/hkbase/hkStringMap.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/StringMap/hkCachedHashMap.cxx"
#define HK_NEXT_MULTIPLE_OF(n,x) (((x) + ((n) - 1)) & ~((n) - 1))
#define ELEM_HASH(i) m_elem[(i)]
#define ELEM_KEY(i) m_elem[(i) + m_hashMod + 1]
#define ELEM_VALUE(i) m_elem[(i) + m_hashMod + m_hashMod + 2]

static const hkUlong HASH_EMPTY = ~0UL;
static const int HK_MEMORY_CLASS_MAP = 24;

template<typename Operations>
hkBool hkCachedHashMap<Operations>::hasKey(hkUlong key) const
{
    return isValid(findKey(key));
}

template<typename Operations>
hkCachedHashMap<Operations>::hkCachedHashMap(Operations operations)
    : m_operations(operations)
{
    const int capacity = 16;
    m_elem = hkAllocateChunk<hkUlong>(3 * capacity, HK_MEMORY_CLASS_MAP);
    hkString::memSet(m_elem, 255, capacity * sizeof(hkUlong));
    m_numElems = 0;
    m_hashMod = capacity - 1;
}

template<typename Operations>
hkCachedHashMap<Operations>::~hkCachedHashMap()
{
    hkDeallocateChunk(m_elem, 3 * (m_hashMod + 1), HK_MEMORY_CLASS_MAP);
}

template<typename Operations>
Dummy * hkCachedHashMap<Operations>::getIterator() const
{
    int i;
    for (i = 0; i <= m_hashMod; ++i)
    {
        if (ELEM_HASH(i) != HASH_EMPTY)
            break;
    }
    return reinterpret_cast<Iterator>(i);
}

template<typename Operations>
hkUlong hkCachedHashMap<Operations>::getKey(Iterator iterator) const
{
    int i = reinterpret_cast<int>(iterator);
#line 83
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
    return ELEM_KEY(i);
}

template<typename Operations>
hkUlong hkCachedHashMap<Operations>::getValue(Iterator iterator) const
{
    int i = reinterpret_cast<int>(iterator);
#line 91
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
    return ELEM_VALUE(i);
}

template<typename Operations>
void hkCachedHashMap<Operations>::setValue(Iterator iterator, hkUlong value)
{
    int i = reinterpret_cast<int>(iterator);
#line 99
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
    ELEM_VALUE(i) = value;
}

template<typename Operations>
Dummy * hkCachedHashMap<Operations>::getNext(Iterator iterator) const
{
    int i = reinterpret_cast<int>(iterator);
#line 107
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod);
    for (++i; i <= m_hashMod; ++i)
    {
        if (ELEM_HASH(i) != HASH_EMPTY)
            break;
    }
    return reinterpret_cast<Iterator>(i);
}

template<typename Operations>
hkBool hkCachedHashMap<Operations>::isValid(Iterator iterator) const
{
    int i = reinterpret_cast<int>(iterator);
#line 123
    HK_ASSERT(0x7f305156, i>=0 && i<=m_hashMod+1);
    return i <= m_hashMod;
}

template<typename Operations>
void hkCachedHashMap<Operations>::insert(hkUlong key, hkUlong value)
{
    hkUlong hash = m_operations.hash(key);
#line 131
    HK_ASSERT(0x3665dd06, hash != HASH_EMPTY);
    if (m_numElems + m_numElems > m_hashMod)
        resizeTable(m_hashMod + m_hashMod + 2);
    int i = hash & m_hashMod;
    for (;;)
    {
        if (ELEM_HASH(i) == HASH_EMPTY)
        {
            ++m_numElems;
            break;
        }
        else if (ELEM_HASH(i) != hash || !m_operations.equal(key, ELEM_KEY(i)))
        {
            i = (i + 1) & m_hashMod;
        }
        else
        {
            break;
        }
    }
    ELEM_HASH(i) = hash;
    ELEM_KEY(i) = key;
    ELEM_VALUE(i) = value;
}

int hkStringMapOperations::equal(hkUlong a, hkUlong b) const
{
    return hkString::strCmp(reinterpret_cast<char const *>(a), reinterpret_cast<char const *>(b)) == 0;
}

hkUlong hkStringMapOperations::hash(hkUlong key) const
{
    char const * s = reinterpret_cast<char const *>(key);
    hkUlong hash = 0;
    for (int i = 0; s[i]; ++i)
        hash = hash * 31 + s[i];
    return hash & 0x7fffffff;
}

template<typename Operations>
Dummy * hkCachedHashMap<Operations>::findKey(hkUlong key) const
{
    hkUlong hash = m_operations.hash(key);
    for (int i = hash & m_hashMod; ELEM_HASH(i) != HASH_EMPTY; i = (i + 1) & m_hashMod)
    {
        if (ELEM_HASH(i) == hash && m_operations.equal(key, ELEM_KEY(i)))
            return reinterpret_cast<Iterator>(i);
    }
    return reinterpret_cast<Iterator>(m_hashMod + 1);
}

template<typename Operations>
hkUlong hkCachedHashMap<Operations>::getOrInsert(hkUlong key, hkUlong fallback)
{
    Iterator it = findKey(key);
    if (isValid(it))
        return getValue(it);
    insert(key, fallback);
    return fallback;
}

template<typename Operations>
hkUlong hkCachedHashMap<Operations>::getWithDefault(hkUlong key, hkUlong fallback) const
{
    hkUlong value = fallback;
    get(key, &value);
    return value;
}

template<typename Operations>
hkResult hkCachedHashMap<Operations>::get(hkUlong key, hkUlong * value) const
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        *value = getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template<typename Operations>
hkResult hkCachedHashMap<Operations>::remove(hkUlong key)
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        remove(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template<typename Operations>
void hkCachedHashMap<Operations>::remove(Iterator iterator)
{
    hkUlong i = reinterpret_cast<hkUlong>(iterator);
    --m_numElems;
    ELEM_HASH(i) = HASH_EMPTY;
    hkUlong lo = (i + m_hashMod) & m_hashMod;
    while (ELEM_HASH(lo) != HASH_EMPTY)
        lo = (lo + m_hashMod) & m_hashMod;
    lo = (lo + 1) & m_hashMod;

    hkUlong empty = i;
    for (i = (i + 1) & m_hashMod; ELEM_HASH(i) != HASH_EMPTY; i = (i + 1) & m_hashMod)
    {
        hkUlong hash = ELEM_HASH(i) & m_hashMod;
        if (i >= lo && hash > empty)
            continue;
        else if (i < empty && (hash > empty || hash <= i))
            continue;
        else if (hash > empty && hash < lo)
            continue;
#line 264
        HK_ASSERT(0x3278358f, i != empty);
        HK_ASSERT(0x7e3aeff8, i != lo);
        ELEM_HASH(empty) = ELEM_HASH(i);
        ELEM_KEY(empty) = ELEM_KEY(i);
        ELEM_VALUE(empty) = ELEM_VALUE(i);
        ELEM_HASH(i) = HASH_EMPTY;
        empty = i;
    }
}

template<typename Operations>
hkBool hkCachedHashMap<Operations>::isOk() const
{
    int count = 0;
    int i;
    for (i = 0; i <= m_hashMod; ++i)
        count += ELEM_HASH(i) != HASH_EMPTY;
#line 323
    HK_ASSERT(0x11c13481, count == m_numElems);
    for (i = 0; i <= m_hashMod; ++i)
    {
        if (ELEM_HASH(i) != HASH_EMPTY)
        {
            hkUlong hash = ELEM_HASH(i);
            hkUlong key = ELEM_KEY(i);
            int j = hash & m_hashMod;
            while (ELEM_HASH(j) != hash || !m_operations.equal(key, ELEM_KEY(j)))
            {
                j = (j + 1) & m_hashMod;
#line 336
                HK_ASSERT(0x5ec0df1b, ELEM_HASH(j) != HASH_EMPTY);
            }
        }
    }
    return true;
}

template<typename Operations>
hkCachedHashMap<Operations> * hkCachedHashMap<Operations>::operator=(hkCachedHashMap const * other)
{
    hkDeallocateChunk(m_elem, 3 * (m_hashMod + 1), HK_MEMORY_CLASS_MAP);
    m_hashMod = other->m_hashMod;
    m_numElems = other->m_numElems;
    m_elem = hkAllocateChunk<hkUlong>(3 * (m_hashMod + 1), HK_MEMORY_CLASS_MAP);
    hkString::memCpy(m_elem, other->m_elem, 3 * (m_hashMod + 1));
#line 61
    HK_ASSERT(0x74305156, this->isOk());
    return this;
}

template<typename Operations>
void hkCachedHashMap<Operations>::clear()
{
    for (int i = 0; i < m_hashMod + 1; ++i)
        ELEM_HASH(i) = HASH_EMPTY;
    m_numElems = 0;
}

template<typename Operations>
void hkCachedHashMap<Operations>::swap(hkCachedHashMap & other)
{
    hkUlong * elem = m_elem;
    int count = m_numElems;
    int mask = m_hashMod;
    m_elem = other.m_elem;
    m_numElems = other.m_numElems;
    m_hashMod = other.m_hashMod;
    other.m_elem = elem;
    other.m_numElems = count;
    other.m_hashMod = mask;
}

template<typename Operations>
void hkCachedHashMap<Operations>::merge(hkCachedHashMap const & other)
{
    int hashMod = other.m_hashMod;
    for (int i = 0; i <= hashMod; ++i)
    {
        if (other.m_elem[i] != HASH_EMPTY)
        {
            hkUlong srcKey = other.m_elem[i + hashMod + 1];
            hkUlong v = other.m_elem[i + hashMod + hashMod + 2];
            insert(srcKey, v);
        }
    }
}

template<typename Operations>
int hkCachedHashMap<Operations>::getCapacity() const
{
    return m_hashMod + 1;
}

template<typename Operations>
void hkCachedHashMap<Operations>::resizeTable(int newcap)
{
#line 292
    HK_ASSERT2(0x1fdccddd, m_numElems < newcap, "table size is not big enough");
    HK_ASSERT2(0x18d91741, HK_NEXT_MULTIPLE_OF(2, newcap) == newcap, "table size should be a power of 2");

    int oldcap = m_hashMod + 1;
    hkUlong * oldElem = m_elem;
    m_elem = hkAllocateChunk<hkUlong>(3 * newcap, HK_MEMORY_CLASS_MAP);
    hkString::memSet(m_elem, 255, newcap * sizeof(hkUlong));
    m_numElems = 0;
    m_hashMod = newcap - 1;
    for (int i = 0; i < oldcap; ++i)
    {
        if (oldElem[i] != HASH_EMPTY)
            insert(oldElem[i + oldcap], oldElem[i + oldcap + oldcap]);
    }
    hkDeallocateChunk(oldElem, 3 * oldcap, HK_MEMORY_CLASS_MAP);
}

template<typename Operations>
int hkCachedHashMap<Operations>::getSize() const
{
    return m_numElems;
}

template class hkCachedHashMap<hkStringMapOperations>;
