#pragma once
#ifndef __HKUNIONFIND_H__
#define __HKUNIONFIND_H__

/* ---------- headers */

#include "havok\hkbase\hkArrayUtil.h"

/* ---------- constants */

/* ---------- definitions */

template<typename T>
class hkFixedArray
{
public:
    T & operator[](int i);
    T const & operator[](int i) const;
    T * begin();

    int getSizeDebug() const
    {
        return m_size;
    }

private:
    T * m_data;
    int m_size;
};

template<typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int size, char const * name);
    ~hkLocalBuffer();
};

class hkUnionFind
{
public:
    hkUnionFind(hkFixedArray<int> & parents, int numNodes);
    int findRootOfNode(int node);
    void unionRoots(int r1, int r2);
    void addEdge(int a, int b);
    void assignGroups(hkArray<int> & elementsPerGroup);
    int moveBiggestGroupToIndexZero(hkArray<int> & elementsPerGroup);
    void reindex(hkFixedArray<int> const & rindex, int numGroups, hkArray<int> & elementsPerGroup);
    void sortByGroupId(hkArray<int> const & elementsPerGroup, hkArray<int> & nodeIndices) const;

private:
    void collapseTree();
    int _findRootOfNode(int node);
    void _unionRoots(int r1, int r2);

    hkFixedArray<int> & m_parents;
    int m_numNodes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKUNIONFIND_H__

