#pragma once
#ifndef __HKAABBTREE_H__
#define __HKAABBTREE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkNew.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkVector4Util.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkAlgorithm.h"

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Internal/Collide/Tree/AabbTree/hkAabbTreeData.inl"

namespace hkAabbTreeData
{
    struct Ray;
    struct RayBundle;

    struct hkAabbTreeAabb : public hkAabb
    {
        struct Metric
        {
            hkVector4 m_center;

            int select(hkAabbTreeAabb const & a, hkAabbTreeAabb const & b) const
            {
                hkVector4 aCenter;
                hkVector4 bCenter;
                aCenter.setAdd4(a.m_min, a.m_max);
                bCenter.setAdd4(b.m_min, b.m_max);
                aCenter.sub4(m_center);
                bCenter.sub4(m_center);
                hkSimdReal length1 = aCenter.lengthSquared3();
                hkSimdReal length2 = bCenter.lengthSquared3();
                int index = !hkMath::isNegative(length2 - length1);
#line 190
                HK_ASSERT(0xf0324567, index ==0 || index == 1);
                return index;
            }
        };

        Metric getMetric() const
        {
            Metric metric;
            metric.m_center.setAdd4(m_min, m_max);
            return metric;
        }

        void center(hkVector4 & result) const
        {
            result.setAdd4(m_min, m_max);
            hkSimdReal half(0.5f);
            result.mul4(half);
        }

        static void combine(hkAabbTreeAabb const & a, hkAabbTreeAabb const & b, hkAabbTreeAabb & result)
        {
            result.m_min.setMin4(a.m_min, b.m_min);
            result.m_max.setMax4(a.m_max, b.m_max);
        }

        static void convertAabbToTreeSpace(hkAabb const & box, hkVector4 const &, hkVector4 const &, hkVector4 const &, hkAabbTreeAabb & result)
        {
            result.m_max = box.m_max;
            result.m_min = box.m_min;
        }

        int overlaps(Ray const & r, hkVector4 const & earlyOutHitFraction) const;
        int overlaps(RayBundle const & ray, hkVector4 const & earlyOutFractions, hkVector4Comparison & hitOut) const;
        int overlaps(hkAabb const & aabb) const;
        static void restoreAabb(hkAabbTreeAabb const & in, hkVector4 const & bitScaleInv, hkVector4 const & bitOffsetLow, hkAabb & out);
    };

    struct hkAabbTreeAabb16
    {
        struct Metric
        {
            hkVector4 m_center;

            int select(hkAabbTreeAabb16 const & a, hkAabbTreeAabb16 const & b) const
            {
                hkVector4 aCenter;
                hkVector4 bCenter;
                a.center(aCenter);
                b.center(bCenter);
                aCenter.sub4(m_center);
                bCenter.sub4(m_center);
                hkSimdReal length1 = aCenter.lengthSquared3();
                hkSimdReal length2 = bCenter.lengthSquared3();
                int index = !hkMath::isNegative(length2 - length1);
#line 36
                HK_ASSERT(0xf0324567, index ==0 || index == 1);
                return index;
            }
        };

        Metric getMetric() const
        {
            Metric metric;
            center(metric.m_center);
            return metric;
        }

        hkAabbTreeAabb16() {}

        int equals(hkAabbTreeAabb16 const & other) const
        {
            for (int i = 0; i < 3; ++i)
                if (other.m_min[i] != m_min[i] || other.m_max[i] != m_max[i])
                    return 0;
            return 1;
        }

        hkBool contains(hkAabbTreeAabb16 const & other) const
        {
            hkUint8 outside = 0;
            for (int i = 0; i < 3; ++i)
                outside |= m_max[i] < other.m_max[i] || other.m_min[i] < m_min[i];
            return !outside;
        }

        static void combine(hkAabbTreeAabb16 const & a, hkAabbTreeAabb16 const & b, hkAabbTreeAabb16 & result)
        {
            for (int i = 0; i < 3; ++i)
            {
                result.m_min[i] = hkMath::min2(a.m_min[i], b.m_min[i]);
                result.m_max[i] = hkMath::max2(a.m_max[i], b.m_max[i]);
            }
        }

        void includeAabb(hkAabbTreeAabb16 const & other) { combine(*this, other, *this); }

        void center(hkVector4 & result) const
        {
            result.set(m_max[0], m_max[1], m_max[2], 0);
            hkVector4 low;
            low.set(m_min[0], m_min[1], m_min[2], 0);
            result.add4(low);
            hkSimdReal half(0.5f);
            result.mul4(half);
        }
        unsigned short m_max[3];
        unsigned short m_min[3];

        static void convertAabbToTreeSpace(hkAabb const & box, hkVector4 const & offsetLow, hkVector4 const & offsetHigh, hkVector4 const & scale, hkAabbTreeAabb16 & result)
        {
            hkAabbUint32 quantized;
            hkVector4Util::convertAabbToUint32(box, offsetLow, offsetHigh, scale, quantized);
            convertAabbToTreeSpace(quantized, offsetLow, offsetHigh, scale, result);
        }

        static void convertAabbToTreeSpace(hkAabbUint32 const & box, hkVector4 const &, hkVector4 const &, hkVector4 const &, hkAabbTreeAabb16 & result)
        {
            for (int i = 0; i < 3; ++i)
            {
                result.m_max[i] = static_cast<unsigned short>(box.m_max[i] >> 15);
                result.m_min[i] = static_cast<unsigned short>(box.m_min[i] >> 15);
            }
        }

        int overlaps(hkAabbTreeAabb16 const & testAabb) const;
        static void restoreAabb(hkAabbTreeAabb16 const & in, hkVector4 const & bitScaleInv, hkVector4 const & bitOffsetLow, hkAabb & out);
    };

    struct Ray
    {
        void setRay(hkVector4 const & from, hkVector4 const & to);

        hkVector4 m_origin;
        hkVector4 m_invDirection;
    };
}
#pragma pop_macro("__FILE_HAVOK__")

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Internal/Collide/Tree/AabbTree/hkAabbTree.h"

template<class Aabb, class hkIdxType>
struct hkAabbTreeRayCastUtil;

template<class Aabb, class hkIdxType>
struct hkAabbTreeQueryUtils;

template<class Aabb, class hkIdxType>
class hkAabbTree
{
    friend struct hkAabbTreeRayCastUtil<Aabb, hkIdxType>;
    friend struct hkAabbTreeQueryUtils<Aabb, hkIdxType>;
public:
#line 19
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkAabbTree)
    enum { LEAF_FLAG = 1u << (8 * sizeof(hkIdxType) - 1), INVALID_IDX = LEAF_FLAG - 1 };

    struct Node
    {
#line 29
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Node)
        Aabb m_volume;
        struct ChildPair { hkIdxType m_index[2]; };
        struct Leaf { void * m_data; };
        union
        {
            ChildPair m_children;
            Leaf m_leaf;
        };
        hkIdxType m_parent;
        hkIdxType m_skip;

        Node() : m_parent(0) {}
        hkIdxType getParentIdx() const { return m_parent & INVALID_IDX; }
        hkIdxType getSkipNodeIdx() const { return m_skip; }
        hkIdxType getChildIdx(int i) const { return m_children.m_index[i]; }
        void setSkipNodeIdx(hkIdxType idx) { m_skip = idx; }
        void setParentNodeIdx(hkIdxType idx) { m_parent = idx | (m_parent & LEAF_FLAG); }
        void setChildIdx(int i, hkIdxType idx) { m_children.m_index[i] = idx; }
        int isLeaf() const { return m_parent & LEAF_FLAG; }
        template<typename T>
        T getLeafData() const
        {
#line 61
            HK_ASSERT(0x0d95ed6f, isLeaf());
            return static_cast<T>(m_leaf.m_data);
        }

        void setLeafData(void * data)
        {
            m_leaf.m_data = data;
            m_parent |= LEAF_FLAG;
        }
    };

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Internal/Collide/Tree/AabbTree/hkAabbTree.inl"

    class NodeManager
    {
    public:
        hkIdxType pushBack(Node * & root, hkIdxType & rootIdx, Node & node)
        {
            if (!m_freeList.getSize())
                reserve(m_nodes.getSize() + 128, root, rootIdx);
            hkIdxType idx = m_freeList.back();
            m_freeList.popBack();
            m_nodes[idx] = node;
            return idx;
        }

        Node * newNode(Node * & root, hkIdxType & rootIdx, hkIdxType & idx)
        {
            if (!m_freeList.getSize())
                reserve(m_nodes.getSize() + 128, root, rootIdx);
            idx = m_freeList.back();
            m_freeList.popBack();
            Node * node = &m_nodes[idx];
            return node;
        }

        void deleteNode(hkIdxType idx) { removeAt(idx); }

        Node * getNode(hkIdxType idx)
        {
#line 46
            HK_ASSERT(0x017e484b, idx < hkIdxType(m_nodes.getSize()));
            return &m_nodes[idx];
        }

        Node const * getNode(hkIdxType idx) const
        {
#line 53
            HK_ASSERT(0x1396e0f5, idx < hkIdxType(m_nodes.getSize()));
            return &m_nodes[idx];
        }

        void removeAt(hkIdxType idx)
        {
            getNode(idx)->~Node();
            m_nodes[idx].setParentNodeIdx(INVALID_IDX);
            m_nodes[idx].setChildIdx(0, INVALID_IDX);
            m_nodes[idx].setChildIdx(1, INVALID_IDX);
            m_freeList.pushBack(idx);
        }

        void reserve(hkIdxType size, Node * & root, hkIdxType & rootIdx)
        {
            int oldSize = m_nodes.getSize();
            m_nodes.setSize(size);
            m_freeList.reserve(size);
            for (int i = size - 1; i >= oldSize; --i)
                m_freeList.pushBackUnchecked(hkIdxType(i));
            if (rootIdx != INVALID_IDX)
                root = &m_nodes[rootIdx];
        }

        void clear()
        {
            m_nodes.clear();
            m_freeList.clear();
        }

    private:
        hkArray<Node> m_nodes;
        hkArray<hkIdxType> m_freeList;
    };

    hkAabbTree(hkVector4 const & offsetLow, hkVector4 const & offsetHigh, hkVector4 const & scale)
    {
        m_offsetLow = offsetLow;
        m_offsetHigh = offsetHigh;
        m_scale = scale;
        m_invScale.setReciprocal3(scale);
        m_rootNode = 0;
        m_numLeaves = 0;
        m_rootNodeIdx = INVALID_IDX;
    }

    hkAabbTree()
    {
        m_offsetLow = hkVector4::getZero();
        m_offsetHigh = hkVector4::getZero();
        m_scale.set(1, 1, 1, 0);
        m_invScale.set(1, 1, 1, 0);
        m_rootNode = 0;
        m_numLeaves = 0;
        m_rootNodeIdx = INVALID_IDX;
    }

    virtual ~hkAabbTree() { clear(); }

    Node * getRootNode() const { return m_rootNode; }
    hkIdxType getRootNodeIdx() const { return m_rootNodeIdx; }
    int getNumLeaves() const { return m_numLeaves; }

    void clear()
    {
        m_nodeManager.clear();
        m_rootNode = 0;
        m_rootNodeIdx = INVALID_IDX;
        m_numLeaves = 0;
    }

    Node * getNode(hkIdxType idx) const { return const_cast<Node *>(m_nodeManager.getNode(idx)); }
    Node * getChild(Node const * node, int i) const { return const_cast<Node *>(m_nodeManager.getNode(node->m_children.m_index[i])); }
    Node * getSkipNode(Node const * node) const
    {
        return node->m_skip != INVALID_IDX ? const_cast<Node *>(m_nodeManager.getNode(node->m_skip)) : 0;
    }

    Node * getParent(Node const * node) const
    {
        return (node->m_parent & INVALID_IDX) != INVALID_IDX ? const_cast<Node *>(m_nodeManager.getNode(node->m_parent & INVALID_IDX)) : 0;
    }

    void build(hkAabb * boxes, void ** data, int numLeaves, hkArray<hkIdxType> & indices);
    void rebuild();
    hkIdxType add(hkAabb const & box, void * data);
    void remove(hkIdxType idx);
    void update(hkIdxType idx, hkAabb const & box);
    void checkConsistency(Node * node, Node * parent);
    int countLeaves(hkIdxType idx) const
    {
        hkArray<hkIdxType> leaves;
        collectNodesInternal(idx, 0, &leaves);
        return leaves.getSize();
    }

    void collectLeaves(hkIdxType idx, hkArray<hkIdxType> & leaves) const { collectNodesInternal(idx, 0, &leaves); }
    void collectInternals(hkIdxType idx, hkArray<hkIdxType> & nodes) const { collectNodesInternal(idx, &nodes, 0); }

private:
    void buildTreeInternal(Aabb * boxes, void ** data, int count, Node * root, hkArray<hkIdxType> & indices, bool rebuilding);
    void addLeafInternal(hkIdxType rootIdx, hkIdxType leafIdx, hkIdxType parentIdx);
    Node * removeLeafInternal(hkIdxType idx, hkIdxType & parentIdx);
    void fixupTree(Node * node, hkIdxType idx, hkIdxType skipIdx);
    void collectNodesInternal(hkIdxType root, hkArray<hkIdxType> * internals, hkArray<hkIdxType> * leaves) const
    {
        if (root == INVALID_IDX)
            return;
        hkArray<hkIdxType> stack;
        stack.pushBack(root);
        while (stack.getSize())
        {
            hkIdxType idx = stack.back();
            stack.popBack();
            Node * node = getNode(idx);
            if (node->isLeaf())
            {
                if (leaves)
                    leaves->pushBack(idx);
            }
            else
            {
                stack.pushBack(node->getChildIdx(0));
                stack.pushBack(node->getChildIdx(1));
                if (internals)
                    internals->pushBack(idx);
            }
        }
    }

    __declspec(align(16)) Node * m_rootNode;
    hkIdxType m_rootNodeIdx;
    int m_numLeaves;
    NodeManager m_nodeManager;
    hkVector4 m_offsetLow;
    hkVector4 m_offsetHigh;
    hkVector4 m_scale;
    hkVector4 m_invScale;
};
#pragma pop_macro("__FILE_HAVOK__")

template<class Aabb, class Index>
struct OptimizeStruct
{
    hkAabb m_bounds;
    Index m_start;
    int m_count;
    typename hkAabbTree<Aabb, Index>::Node * m_node;
};

template<class Aabb, class Index>
void splitInto2(hkAabb const & bounds, Aabb * boxes, hkArray<Index> & order, Index start, int count,
    hkAabb & leftBounds, hkAabb & rightBounds, int & numLeft, int & numRight);

struct hkAabbTreeUtil
{
    template<class Aabb, class hkIdxType>
    static typename hkAabbTree<Aabb, hkIdxType>::Node const * getNode(
        typename hkAabbTree<Aabb, hkIdxType>::Node const * node, int cacheIdx, bool isRoot);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABBTREE_H__

