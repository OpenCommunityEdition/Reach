/* ---------- headers */

#include "havok\hkbase\hkUnionFind.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Algorithm\\UnionFind\\hkUnionFind.cpp"

#define HK_ASSERT(id, cond) \
    do { \
        if (!(cond) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, __FILE_HAVOK__, __LINE__)) \
            __debugbreak(); \
    } while (0)

/* ---------- public code */

hkUnionFind::hkUnionFind(hkFixedArray<int> & parents, int numNodes)
    : m_parents(parents)
    , m_numNodes(numNodes)
{
    for (int i = 0; i < numNodes; ++i)
        m_parents[i] = -1;
}

int hkUnionFind::findRootOfNode(int node)
{
    return _findRootOfNode(node);
}

void hkUnionFind::unionRoots(int r1, int r2)
{
#line 117
    HK_ASSERT2(0xf0234345, r1 != r2 && m_parents[r1]<0 && m_parents[r2] < 0, "Your two input values are not valid");
    _unionRoots(r1, r2);
}

void hkUnionFind::addEdge(int a, int b)
{
    int r1 = _findRootOfNode(a);
    int r2 = _findRootOfNode(b);
#line 133
    HK_ASSERT(0x2a09ea55, m_parents[r1]<0 && m_parents[r2]<0);
    if (r1 != r2)
        _unionRoots(r1, r2);
}

void hkUnionFind::collapseTree()
{
    int * p = m_parents.begin();
    int * end = p + m_numNodes;
    for (; p != end; ++p)
    {
        if (*p >= 0)
        {
            while (m_parents[*p] >= 0)
                *p = m_parents[*p];
        }
    }
}

void hkUnionFind::assignGroups(hkArray<int> & elementsPerGroup)
{
    collapseTree();
    int numGroups = 0;
    for (int i = 0; i < m_numNodes; i++)
    {
        int parent = m_parents[i];
        if (parent < 0)
        {
            elementsPerGroup.pushBack(-parent);
            m_parents[i] = numGroups++;
        }
        else
        {
            int group = m_parents[parent];
            m_parents[i] = group;
#line 182
            HK_ASSERT(0x27fc55e0, group >=0 && group < numGroups);
        }
    }
}

int hkUnionFind::moveBiggestGroupToIndexZero(hkArray<int> & elementsPerGroup)
{
    int maxGroupSize = elementsPerGroup[0];
    int biggestIndex = 0;
    int nGroups = elementsPerGroup.getSize();
    for (int i = 1; i < nGroups; i++)
    {
        if (elementsPerGroup[i] > maxGroupSize)
        {
            maxGroupSize = elementsPerGroup[i];
            biggestIndex = i;
        }
    }
    if (biggestIndex == 0)
        return 0;

    hkArray<int, hkContainerTempAllocator> remapping(nGroups);
    {
        int temp;
        for (int i = 0; i < nGroups; i++)
            remapping[i] = i;
        remapping[0] = biggestIndex;
        remapping[biggestIndex] = 0;

        temp = elementsPerGroup[biggestIndex];
        elementsPerGroup[biggestIndex] = elementsPerGroup[0];
        elementsPerGroup[0] = temp;
    }

    for (int i = 0; i < m_numNodes; i++)
    {
        int oldGroup = m_parents[i];
        int newGroup = remapping[oldGroup];
        m_parents[i] = newGroup;
    }
    return biggestIndex;
}

void hkUnionFind::reindex(hkFixedArray<int> const & rindex, int numGroups, hkArray<int> & elementsPerGroup)
{
#line 237
    HK_ASSERT(0xf0322345, rindex.getSizeDebug() == elementsPerGroup.getSize());
    for (int i = 0; i < m_numNodes; i++)
    {
        int oldGroup = m_parents[i];
        int newGroup = rindex[oldGroup];
        m_parents[i] = newGroup;
    }
    hkArray<int, hkContainerTempAllocator> counts(numGroups);
    for (int i = 0; i < numGroups; i++)
        counts[i] = 0;
    for (int i = 0; i < elementsPerGroup.getSize(); i++)
    {
        int group = rindex[i];
        counts[group] += elementsPerGroup[i];
    }
    elementsPerGroup.setSize(numGroups);
    for (int i = 0; i < numGroups; i++)
        elementsPerGroup[i] = counts[i];
}

void hkUnionFind::sortByGroupId(hkArray<int> const & elementsPerGroup, hkArray<int> & nodeIndices) const
{
    nodeIndices.setSize(m_numNodes);
    int count = elementsPerGroup.getSize();
    if (count <= 0)
        return;

    hkArray<int, hkContainerTempAllocator> offsets(count);
    int * groupWritePositions = offsets.begin();
    int total = 0;
    for (int i = 0; i < count; i++)
    {
        groupWritePositions[i] = total;
        total += elementsPerGroup[i];
    }

    int * orderedNodes = nodeIndices.begin();
    int * src = m_parents.begin();
    for (int i = 0; i < m_numNodes; i++)
    {
        int group = src[i];
        int index = groupWritePositions[group];
        groupWritePositions[group] = index + 1;
        orderedNodes[index] = i;
    }
}

/* ---------- private code */

int hkUnionFind::_findRootOfNode(int node)
{
    int root = node;
    for (;;)
    {
        if (m_parents[root] < 0)
            break;
        root = m_parents[root];
    }
    while (m_parents[node] >= 0)
    {
        int next = m_parents[node];
        m_parents[node] = root;
        node = next;
    }
    return node;
}

void hkUnionFind::_unionRoots(int r1, int r2)
{
    int n1 = m_parents[r1];
    int bSize = m_parents[r2];
    if (r1 < r2)
    {
        m_parents[r1] += bSize;
        m_parents[r2] = r1;
    }
    else
    {
        m_parents[r2] += n1;
        m_parents[r1] = r2;
    }
}
