/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkbase\hkArrayInline.h"
#include "havok\hkbase\hkMath.h"
#include "havok\hkinternal\hkKdTree.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\KdTree\\hkKdTree.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkKdTreeCinfo::hkKdTreeCinfo()
    : m_numPrimitives(-1),
      m_emptyNodeAllocation(DEFAULT_EMPTY_NODES),
      m_distributed(true)
{
    m_aabb.setEmpty();
}

#line 27
hkKdTree::hkKdTree(int prealloc)
    : m_treeFlags(-1)
{
    HK_WARN(0x6d8bca01, "Deprecated!");
    initNodeArray(prealloc);
}

hkKdTree::hkKdTree(hkKdTreeCinfo const & cinfo)
{
    reset(cinfo);
}

hkKdTree::~hkKdTree()
{
}

#line 44
void hkKdTree::reset(hkKdTreeCinfo const & cinfo)
{
    m_treeFlags = -1;
    HK_ASSERT2(0x1c89daf2, cinfo.m_numPrimitives == 0 || cinfo.m_aabb.isValid(), "Must specify the hkKdTree's AABB.");
    m_aabb = cinfo.m_aabb;

    m_numNodes = cinfo.m_distributed
        ? getSizeForDistributedBuild(cinfo.m_numPrimitives)
        : getSizeForFastBuild(cinfo.m_numPrimitives);
    m_numReservedEmptyNodes = getNumExtraNodesForFastBuild(cinfo.m_numPrimitives, cinfo.m_emptyNodeAllocation);
    initNodeArray(m_numNodes + m_numReservedEmptyNodes);
    setNumPrimitives(cinfo.m_numPrimitives);
}

void hkKdTree::initNodeArray(int numNodes)
{
    int minNodes = hkMath::max2(numNodes, 2);
    if (m_nodes.getSize() < minNodes)
    {
        m_nodes.setSize(minNodes);
    }

    hkKdTreeNode * root = m_nodes.begin();
    new (root) hkKdTreeNode();
    m_nodes[0].setEmpty();
    m_nodes[1].setEmpty();
}

void hkKdTree::invalidatePrimitive(unsigned long primitiveId)
{
    int index = -1;
    for (int i = 0; i < m_projectedEntries.getSize(); i++)
    {
        hkKdTreeProjectedEntry & entry = m_projectedEntries[i];
        if (entry.getPrimitiveId() == primitiveId)
        {
            index = i;
            entry.invalidate();
            break;
        }
    }
}

/* ---------- private code */
