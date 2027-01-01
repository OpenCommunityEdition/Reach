#pragma once
#ifndef __HKSTRINGMAP_H__
#define __HKSTRINGMAP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkStringMapOperations
{
    int equal(unsigned long a, unsigned long b) const;
    unsigned long hash(unsigned long key) const;
};

template<typename Operations>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Operations operations);
    ~hkCachedHashMap();
    void insert(unsigned long key, unsigned long value);
    unsigned long getWithDefault(unsigned long key, unsigned long fallback) const;

protected:
    unsigned long * m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

template<typename T>
class hkStringMap
{
public:
    hkStringMap();
    ~hkStringMap();

    void insert(char const * key, T value)
    {
        m_map.insert(reinterpret_cast<unsigned long>(key), reinterpret_cast<unsigned long>(value));
    }

    T getWithDefault(char const * key, T fallback) const
    {
        return reinterpret_cast<T>(m_map.getWithDefault(reinterpret_cast<unsigned long>(key),
            reinterpret_cast<unsigned long>(fallback)));
    }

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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRINGMAP_H__

