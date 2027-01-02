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
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Common/Internal/KdTree/hkKdTree.h"
#line 37
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkKdTreeNode)
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

    hkKdTreeNode();
    ~hkKdTreeNode() {}

    void setEmpty();
    hkBool isLeaf() const;
    hkKdTreeNode * getLeft() const;
    void setLeftAndRightByteOffset(unsigned long offset);
    int getSplitAxis() const;
    hkUint16 getSplitMin() const;
    hkUint16 getSplitMax() const;
    void setSplit(int axis, hkUint16 splitMin, hkUint16 splitMax);
    void setPrimitiveId(unsigned long id);
    void setNumPrimitivesInLeaf(unsigned int offset);
    hkUint32 getNumPrimitivesInLeaf() const;
    int isLeaf32() const;
    int isEmptyLeaf32() const;

    hkUint32 m_data;
    hkUint32 m_data2;
};

struct __declspec(align(16)) hkKdTreeProjectedEntry
{
    void reset();
    void operator=(hkKdTreeProjectedEntry const & other);
    unsigned long getPrimitiveId() const;
    void invalidate();
    void setPrimitiveId(unsigned long primId);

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
    hkKdTree(int prealloc);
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
    hkArray<hkKdTreeNode> & getNodes() { return m_nodes; }
    friend class hkKdTreeBuildingUtils;
    friend class hkKdTreeAabbQueryUtils;
    hkKdTreeNode const * getRoot() const;
    int getNumPrimitives() const { return m_numPrimitives; }
    int getNumReservedEmptyNodes() const { return m_numReservedEmptyNodes; }
    int getTotalNumNodes() const { return m_numReservedEmptyNodes + m_numNodes; }
    hkKdTreeProjectedEntry * getProjectedEntries() { return m_projectedEntries.begin(); }
    hkKdTreeProjectedEntry const * getProjectedEntries() const;
    hkAabb const & getAabb() const;

    enum
    {
        DISTRIBUTED_BUILD_SUBTREE_OFFSET = 8,
    };

    static int getSizeForFastBuild(int numPrimitives);
    static int getSizeForDistributedBuild(int numPrimitives);
    static int getNumExtraNodesForFastBuild(int numPrimitives, hkKdTreeCinfo::EmptyNodeAllocation ena);

private:
    hkArray<hkKdTreeNode> m_nodes;
    int m_treeFlags;
    int m_numPrimitives;
    int m_numNodes;
    int m_numReservedEmptyNodes;
    hkArray<hkKdTreeProjectedEntry> m_projectedEntries;
    hkAabb m_aabb;

protected:
    void initNodeArray(int numNodes);
    void setNumPrimitives(int n);
};

inline hkKdTreeNode::hkKdTreeNode()
{
    m_data = 0x7FFFFFFF;
    m_data2 = 0;
}

inline void hkKdTreeNode::setEmpty()
{
    m_data = 0x7FFFFFFF;
}

inline void hkKdTreeNode::setLeftAndRightByteOffset(unsigned long offset)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Common/Internal/KdTree/hkKdTree.inl"
#line 150
    HK_ASSERT(0x7006becc, (offset & 0x3) == 0);
    HK_ASSERT(0x77fc899b, (offset & 0x80000000) == 0);
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")
    m_data = (m_data & 0x80000003) | static_cast<hkUint32>(offset);
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Common/Internal/KdTree/hkKdTree.inl"

inline void hkKdTreeNode::setSplit(int axis, hkUint16 splitMin, hkUint16 splitMax)
{
#line 85
    HK_ASSERT(0x430fd315, (axis >=0) && (axis <=3));
    reinterpret_cast<hkUint16 *>(&m_data2)[0] = splitMin;
    reinterpret_cast<hkUint16 *>(&m_data2)[1] = splitMax;
    m_data = 0x80000000 | (m_data & 0xFFFFFFFC) | axis;
}

inline void hkKdTreeNode::setNumPrimitivesInLeaf(unsigned int offset)
{
    m_data2 = offset;
}

inline void hkKdTreeNode::setPrimitiveId(unsigned long id)
{
#line 143
    HK_ASSERT(0x4097d487, id < 0x7FFFFFFF);
    m_data = (int)id & 0x7FFFFFFF;
}

#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

inline unsigned long hkKdTreeProjectedEntry::getPrimitiveId() const
{
    union PointerHalfUnion
    {
        unsigned long m_ulong;
        hkUint16 m_halfPointer[2];
    };
    PointerHalfUnion u;
    u.m_halfPointer[0] = m_min[3];
    u.m_halfPointer[1] = m_max[3];
    return u.m_ulong;
}

inline void hkKdTreeProjectedEntry::invalidate()
{
    m_min[0] = m_min[1] = m_min[2] = hkUint16(-1);
    m_max[0] = m_max[1] = m_max[2] = hkUint16(0);
}

inline void hkKdTreeProjectedEntry::reset()
{
    m_min[0] = m_min[1] = m_min[2] = 0;
    m_max[0] = m_max[1] = m_max[2] = hkUint16(-1);
}

inline void hkKdTreeProjectedEntry::operator=(hkKdTreeProjectedEntry const & other)
{
    *reinterpret_cast<__vector4 *>(this) = *reinterpret_cast<__vector4 const *>(&other);
}

inline void hkKdTreeProjectedEntry::setPrimitiveId(unsigned long primId)
{
    union PointerHalfUnion
    {
        unsigned long m_ulong;
        hkUint16 m_halfPointer[2];
    };
    PointerHalfUnion u;
    u.m_ulong = primId;
    m_min[3] = u.m_halfPointer[0];
    m_max[3] = u.m_halfPointer[1];
}

inline void hkKdTree::setNumPrimitives(int n)
{
    m_numPrimitives = n;
    m_projectedEntries.setSize(n);
}

inline int hkKdTree::getSizeForFastBuild(int numPrimitives)
{
    return 2 * numPrimitives;
}

inline int hkKdTree::getSizeForDistributedBuild(int numPrimitives)
{
    int const smallSubTreeSize = getSizeForFastBuild(1);
    int const bigSubTreeSize = getSizeForFastBuild(numPrimitives - 3);
    int const singleThreadedOverhead = DISTRIBUTED_BUILD_SUBTREE_OFFSET;

    return singleThreadedOverhead + bigSubTreeSize + 3 * smallSubTreeSize;
}

inline int hkKdTree::getNumExtraNodesForFastBuild(int numPrimitives, hkKdTreeCinfo::EmptyNodeAllocation ena)
{
    if (ena == hkKdTreeCinfo::NO_EMPTY_NODES)
    {
        return 0;
    }
    else
    {
        return numPrimitives / static_cast<int>(ena);
    }
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKKDTREE_H__


