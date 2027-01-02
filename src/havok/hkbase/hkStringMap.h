#pragma once
#ifndef __HKSTRINGMAP_H__
#define __HKSTRINGMAP_H__

/* ---------- headers */

#include "havok\hkbase\hkBaseTypes.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMemoryRouter.h"
#include "havok\hkbase\hkString.h"

#include "havok/hkbase/hkNew.h"
#include "havok/hkbase/hkResult.h"

/* ---------- constants */

/* ---------- definitions */

class Dummy;

struct hkStringMapOperations
{
    int equal(unsigned long a, unsigned long b) const;
    unsigned long hash(unsigned long key) const;
};

template<typename Operations>
class hkCachedHashMap
{
public:
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/StringMap/hkCachedHashMap.h"
#line 17
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCachedHashMap<Operations>)
#pragma pop_macro("__FILE_HAVOK__")

    typedef Dummy * Iterator;

    hkBool hasKey(unsigned long key) const;
    unsigned long getValue(Iterator iterator) const;
    unsigned long getOrInsert(unsigned long key, unsigned long fallback);
    hkResult get(unsigned long key, unsigned long * value) const;
    hkResult remove(unsigned long key);
    void remove(Iterator iterator);
    hkBool isOk() const;
    hkCachedHashMap * operator=(hkCachedHashMap const * other);
    void swap(hkCachedHashMap & other);
    void merge(hkCachedHashMap const & other);
    int getCapacity() const;
    hkCachedHashMap(Operations operations);
    ~hkCachedHashMap();
    int getSize() const;
    void insert(unsigned long key, unsigned long value);
    unsigned long getWithDefault(unsigned long key, unsigned long fallback) const;

    Dummy * findKey(unsigned long key) const;
    unsigned long getKey(Dummy * iterator) const;
    void setValue(Dummy * iterator, unsigned long value);
    hkBool isValid(Dummy * iterator) const;
    Dummy * getIterator() const;
    Dummy * getNext(Dummy * iterator) const;
    void clear();

protected:
    void resizeTable(int newcap);
    unsigned long * m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

template<typename T>
class hkStringMap
{
    template<typename Value, typename Allocator> friend class hkStorageStringMap;

public:
    hkStringMap();
    ~hkStringMap();

    hkResult get(char const * key, T * value) const
    {
        unsigned long result;
        if (m_map.get(reinterpret_cast<unsigned long>(key), &result) == HK_SUCCESS)
        {
            *value = (T)result;
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    int getSize() const { return m_map.getSize(); }

    typedef Dummy * Iterator;
    T getValue(Iterator it) const { return reinterpret_cast<T>(m_map.getValue(it)); }

    void insert(char const * key, T value)
    {
        m_map.insert(reinterpret_cast<unsigned long>(key), reinterpret_cast<unsigned long>(value));
    }

    void remove(Iterator it)
    {
        m_map.remove(it);
    }

    T getWithDefault(char const * key, T fallback) const
    {
        return reinterpret_cast<T>(m_map.getWithDefault(reinterpret_cast<unsigned long>(key),
            reinterpret_cast<unsigned long>(fallback)));
    }

    Iterator findKey(char const * key) const { return m_map.findKey(reinterpret_cast<unsigned long>(key)); }
    char const * getKey(Iterator it) const { return reinterpret_cast<char const *>(m_map.getKey(it)); }
    void setValue(Iterator it, T value) { m_map.setValue(it, (unsigned long)value); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    hkBool hasKey(char const * key) const { return m_map.hasKey(reinterpret_cast<unsigned long>(key)); }
    Iterator getIterator() const { return m_map.getIterator(); }
    Iterator getNext(Iterator it) const { return m_map.getNext(it); }
    void clear() { m_map.clear(); }
    hkResult remove(char const * key) { return m_map.remove(reinterpret_cast<unsigned long>(key)); }

private:
    hkCachedHashMap<hkStringMapOperations> m_map;
};

template<typename T>
inline hkStringMap<T>::hkStringMap()
    : m_map(hkStringMapOperations())
{
}

template<typename T>
inline hkStringMap<T>::~hkStringMap()
{
}

template<>
inline void hkStringMap<unsigned int>::insert(char const * key, unsigned int value)
{
    m_map.insert(reinterpret_cast<unsigned long>(key), static_cast<unsigned long>(value));
}

template<>
inline unsigned int hkStringMap<unsigned int>::getWithDefault(char const * key, unsigned int fallback) const
{
    return m_map.getWithDefault(reinterpret_cast<unsigned long>(key), fallback);
}

template<>
inline void hkStringMap<int>::insert(char const * key, int value)
{
    m_map.insert(reinterpret_cast<unsigned long>(key), static_cast<unsigned long>(value));
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/StringMap/hkStorageStringMap.h"

template<typename T, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<T>
{
public:
    static void * operator new(unsigned int nbytes)
    {
#line 22
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkStorageStringMap));
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkStorageStringMap));
        }
    }

    ~hkStorageStringMap()
    {
        clear();
    }

    char const * insert(char const * key, T value)
    {
        typename hkStringMap<T>::Iterator it = this->findKey(key);
        char const * storedKey;
        if (!this->isValid(it))
        {
            storedKey = hkString::strDup(key, Allocator().get(this));
            hkStringMap<T>::insert(storedKey, value);
        }
        else
        {
            storedKey = this->getKey(it);
            this->setValue(it, value);
        }
        return storedKey;
    }

    void clear()
    {
        for (typename hkStringMap<T>::Iterator it = this->getIterator(); this->isValid(it); it = this->getNext(it))
        {
            char * key = reinterpret_cast<char *>(this->m_map.getKey(it));
            hkString::strFree(key, Allocator().get(this));
        }
        hkStringMap<T>::clear();
    }
};

#pragma pop_macro("__FILE_HAVOK__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<>
inline int hkStringMap<int>::getWithDefault(char const * key, int fallback) const
{
    return static_cast<int>(m_map.getWithDefault(reinterpret_cast<unsigned long>(key),
        static_cast<unsigned long>(fallback)));
}

template<>
inline int hkStringMap<int>::getValue(Iterator it) const
{
    return static_cast<int>(m_map.getValue(it));
}


#endif // __HKSTRINGMAP_H__
