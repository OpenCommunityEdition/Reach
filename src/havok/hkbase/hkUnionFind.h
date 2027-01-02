#pragma once
#ifndef __HKUNIONFIND_H__
#define __HKUNIONFIND_H__

/* ---------- headers */

#include "havok\hkbase\hkArrayUtil.h"

#include "havok/hkbase/hkPadSpuInline.h"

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
        return m_debugSize;
    }

protected:
    hkFixedArray() {}

private:
    template<typename U> friend class hkLocalBuffer;
    hkPadSpu<T *> m_data;
    int m_debugSize;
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
    ~hkUnionFind() {}
    int findRootOfNode(int node);
    void unionRoots(int r1, int r2);
    void addEdge(int a, int b);
    hkBool isOneGroup();
    void assignGroups(hkArray<int> & elementsPerGroup);
    int moveBiggestGroupToIndexZero(hkArray<int> & elementsPerGroup);
    void reindex(hkFixedArray<int> const & rindex, int numGroups, hkArray<int> & elementsPerGroup);
    void sortByGroupId(hkArray<int> const & elementsPerGroup, hkArray<int> & nodeIndices) const;

private:
    friend void identifyDeactivatedSubgroups(hkUnionFind &, hkArray<class hkpEntity *> const &, class hkpWorld const *, hkArray<int> &, hkFixedArray<signed char> &);
    friend void findInactiveGroups(hkUnionFind const &, hkArray<class hkpEntity *> const &, class hkpWorld const *, int, hkFixedArray<int> &);
    friend void mergeSmallSubgroups(class hkpWorld *, hkUnionFind &, hkArray<class hkpEntity *> const &, hkArray<int> &, hkFixedArray<signed char> &);
    friend void findInactiveGroupsAndEstimateSolverSize(hkUnionFind const &, hkArray<class hkpEntity *> const &, int, hkFixedArray<int> &, hkFixedArray<int> &, unsigned char *);
    friend void estimateSolverSize(hkUnionFind const &, hkArray<class hkpEntity *> const &, int, hkFixedArray<int> &, hkFixedArray<int> &);
    void collapseTree();
    int _findRootOfNode(int node);
    void _unionRoots(int r1, int r2);

    hkFixedArray<int> & m_parents;
    int m_numNodes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#ifndef HK_CONTINUOUS_SIMULATION_INTERNAL
template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}
#endif

template<typename T>
inline T & hkFixedArray<T>::operator[](int i)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Base/Container/LocalArray/hkLocalBuffer.h"
#elif defined(HK_LIBRARY_BUILD)
#define __FILE_HAVOK__ "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\Common/Base/Container/LocalArray/hkLocalBuffer.h"
#else
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/LocalArray/hkLocalBuffer.h"
#endif
#line 82
    HK_ASSERT(0x394e9c6c, i >= 0 && i < m_debugSize);
#pragma pop_macro("__FILE_HAVOK__")
    return m_data[i];
}

template<typename T>
inline T const & hkFixedArray<T>::operator[](int i) const
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Base/Container/LocalArray/hkLocalBuffer.h"
#elif defined(HK_LIBRARY_BUILD)
#define __FILE_HAVOK__ "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\Common/Base/Container/LocalArray/hkLocalBuffer.h"
#else
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/LocalArray/hkLocalBuffer.h"
#endif
#line 89
    HK_ASSERT(0x264718f3, i >= 0 && i < m_debugSize);
#pragma pop_macro("__FILE_HAVOK__")
    return m_data[i];
}

template<typename T>
inline T * hkFixedArray<T>::begin()
{
    return m_data;
}

template<typename T>
inline hkLocalBuffer<T>::hkLocalBuffer(int size, char const * name)
{
    m_data = hkAllocateStack<T>(size, HK_NULL);
    m_debugSize = size;
}

template<typename T>
inline hkLocalBuffer<T>::~hkLocalBuffer()
{
    hkDeallocateStack(m_data.val());
}

#endif // __HKUNIONFIND_H__
