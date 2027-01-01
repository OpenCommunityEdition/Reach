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

private:
    hkCachedHashMap<hkStringMapOperations> m_map;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRINGMAP_H__

