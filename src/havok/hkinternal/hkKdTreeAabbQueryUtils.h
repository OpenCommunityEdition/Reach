#pragma once
#ifndef __HKKDTREEAABBQUERYUTILS_H__
#define __HKKDTREEAABBQUERYUTILS_H__

/* ---------- headers */

#include "havok/hkinternal/hkKdTree.h"

/* ---------- constants */

/* ---------- definitions */

typedef unsigned long * hkPrimitiveIdIterator;

class hkKdTreeAabbQueryUtils
{
public:
    enum { DEFAULT_STACK_SIZE = 128 };

    static void queryAabbRecursive(hkKdTree const * tree, hkAabb const & aabb, hkArray<unsigned long, hkContainerTempAllocator> & hits);
    static void queryAabbIterative(hkKdTree const * tree, hkAabb const & aabb, hkArray<unsigned long, hkContainerTempAllocator> & hits);
    static unsigned int queryAabbIterative(hkKdTree const * tree, hkAabb const & aabb, hkPrimitiveIdIterator * hitsOut, int maxHits);

private:
    static unsigned int queryAabbInternal(
        hkKdTreeNode const * root,
        hkKdTreeProjectedEntry const * projectedEntries,
        hkVector4 const & scale,
        hkVector4 const & offset,
        hkAabb const & aabb,
        int stackSize,
        hkArray<unsigned long, hkContainerTempAllocator> * hitArray,
        hkPrimitiveIdIterator * hitsOut,
        int maxHits);

    static void _queryAabbRecursive(
        hkKdTreeNode const * root,
        hkKdTreeNode const * node,
        hkKdTreeProjectedEntry const * projectedEntries,
        hkVector4 const & scale,
        hkVector4 const & offset,
        hkAabb const & aabb,
        hkArray<unsigned long, hkContainerTempAllocator> & hits);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKKDTREEAABBQUERYUTILS_H__

