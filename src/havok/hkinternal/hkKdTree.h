#pragma once
#ifndef __HKKDTREE_H__
#define __HKKDTREE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkNew.h"

class hkKdTreeNode;
struct hkKdTreeProjectedEntry;

class hkKdTreeNode
{
public:
    hkUint32 m_data;
    hkUint32 m_data2;
};

struct __declspec(align(16)) hkKdTreeProjectedEntry
{
    void reset();
    void operator=(hkKdTreeProjectedEntry const & other);

    hkUint16 m_min[4];
    hkUint16 m_max[4];
};

struct hkKdTreeCinfo
{
    enum EmptyNodeAllocation
    {
        NO_EMPTY_NODES = 0,
        MIN_EMPTY_NODES = 1,
        DEFAULT_EMPTY_NODES = 2
    };

    hkKdTreeCinfo();

    int m_numPrimitives;
    hkEnum<EmptyNodeAllocation, hkUint8> m_emptyNodeAllocation;
    hkBool m_distributed;
    hkAabb m_aabb;
};

class hkKdTree
{
public:
    hkKdTree(hkKdTreeCinfo const & info);
    ~hkKdTree();

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Internal/KdTree/hkKdTree.h"
#line 203
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkKdTree)
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

    void reset(hkKdTreeCinfo const & cinfo);
    void invalidatePrimitive(unsigned long primitiveId);

    hkKdTreeNode * getRoot() { return m_nodes.begin(); }
    int getNumPrimitives() const { return m_numPrimitives; }
    int getNumReservedEmptyNodes() const { return m_numReservedEmptyNodes; }
    int getTotalNumNodes() const { return m_numReservedEmptyNodes + m_numNodes; }
    hkKdTreeProjectedEntry * getProjectedEntries() { return m_projectedEntries.begin(); }

private:
    hkArray<hkKdTreeNode> m_nodes;
    int m_treeFlags;
    int m_numPrimitives;
    int m_numNodes;
    int m_numReservedEmptyNodes;
    hkArray<hkKdTreeProjectedEntry> m_projectedEntries;
    hkAabb m_aabb;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKKDTREE_H__

