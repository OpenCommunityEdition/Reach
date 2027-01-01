#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
/* ---------- headers */

#include "havok\hkinternal\hkAabbTree.h"

#include <float.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Collide\\Tree\\AabbTree\\hkAabbTree.cpp"

template<class Aabb, class hkIdxType>
void hkAabbTree<Aabb, hkIdxType>::build(hkAabb * boxes, void ** data, int numLeaves, hkArray<hkIdxType> & indices)
{
    m_numLeaves = numLeaves;
    if (!numLeaves)
        return;
    indices.setSize(numLeaves);
    m_nodeManager.reserve(2 * numLeaves - 1, m_rootNode, m_rootNodeIdx);
    m_rootNode = m_nodeManager.newNode(m_rootNode, m_rootNodeIdx, m_rootNodeIdx);
    m_rootNode->setParentNodeIdx(INVALID_IDX);
    Node * rootPtr = m_rootNode;
    hkArray<Aabb> treeBoxes;
    treeBoxes.setSize(numLeaves);
    for (int i = 0; i < numLeaves; ++i)
        Aabb::convertAabbToTreeSpace(boxes[i], m_offsetLow, m_offsetHigh, m_scale, treeBoxes[i]);

    if (numLeaves == 1)
    {
        m_rootNode->setLeafData(data[0]);
        m_rootNode->setSkipNodeIdx(INVALID_IDX);
        indices[0] = m_rootNodeIdx;
    }
    else
    {
        buildTreeInternal(treeBoxes.begin(), data, numLeaves, m_rootNode, indices, false);
    }
#line 291
    HK_ASSERT(0x0f42169a, rootPtr == m_rootNode);
    fixupTree(m_rootNode, m_rootNodeIdx, INVALID_IDX);
    checkConsistency(m_rootNode, 0);
}

template<class Aabb, class hkIdxType>
void hkAabbTree<Aabb, hkIdxType>::buildTreeInternal(Aabb * boxes, void ** data, int count, Node * root, hkArray<hkIdxType> & indices, bool rebuilding)
{
    hkArray<hkIdxType> permutation;
    permutation.setSize(count);
    for (int i = 0; i < count; ++i)
        permutation[i] = hkIdxType(i);

    typedef OptimizeStruct<Aabb, hkIdxType> Task;
    hkInplaceArrayAligned16<Task, 64> stack;
    {
        hkAabb bounds;
        bounds.setEmpty();
        for (int i = 0; i < count; ++i)
        {
            hkVector4 center;
            boxes[i].center(center);
            bounds.includePoint(center);
        }

        Task * initial = stack.expandByUnchecked(1);
        initial->m_start = 0;
        initial->m_count = count;
        initial->m_bounds = bounds;
        initial->m_node = root;
    }

    while (!stack.isEmpty())
    {
        Task entry = stack.back();
        stack.popBack();
        if (entry.m_count <= 2)
        {
            for (int i = 0; i < 2; ++i)
            {
                int pos = entry.m_start + i;
                int dataIdx = permutation[pos];
                hkIdxType childIdx;
                Node * child;
                if (rebuilding)
                {
                    childIdx = indices[dataIdx];
                    child = getNode(childIdx);
                }
                else
                    child = m_nodeManager.newNode(m_rootNode, m_rootNodeIdx, childIdx);
                indices[dataIdx] = childIdx;
                child->m_volume = boxes[dataIdx];
                child->setLeafData(data[dataIdx]);
                entry.m_node->setChildIdx(i, childIdx);
            }
            continue;
        }

        hkAabb childSpaces[2];
        int numChildren[2];
        splitInto2(entry.m_bounds, boxes, permutation, entry.m_start, entry.m_count,
            childSpaces[0], childSpaces[1], numChildren[0], numChildren[1]);
#line 180
        HK_ASSERT(0x0934350d, numChildren[0] >= 1);
        HK_ASSERT(0x363e48ab, numChildren[1] >= 1);
        Task branches[2];
        for (int i = 0; i < 2; ++i)
        {
            hkIdxType childIdx;
            Node * child;
            if (numChildren[i] > 1)
            {
                child = m_nodeManager.newNode(m_rootNode, m_rootNodeIdx, childIdx);
                branches[i].m_node = child;
                branches[i].m_count = numChildren[i];
                branches[i].m_bounds = childSpaces[i];
                branches[i].m_start = entry.m_start + numChildren[0] * i;
            }
            else
            {
                int pos = entry.m_start + numChildren[0] * i;
                int dataIdx = permutation[pos];
                if (rebuilding)
                {
                    childIdx = indices[dataIdx];
                    child = getNode(childIdx);
                }
                else
                    child = m_nodeManager.newNode(m_rootNode, m_rootNodeIdx, childIdx);
                child->m_volume = boxes[dataIdx];
                child->setLeafData(data[dataIdx]);
                indices[dataIdx] = childIdx;
            }
            entry.m_node->setChildIdx(i, childIdx);
        }
        for (int i = 1; i >= 0; --i)
        {
            if (numChildren[i] > 1)
                stack.pushBack(branches[i]);
        }
    }
}

int hkAabb::equals(hkAabb const & other) const
{
    // Retail compares the upper bounds twice.
    hkVector4Comparison maskA = other.m_max.compareEqual4(m_max);
    hkVector4Comparison maskB = other.m_max.compareEqual4(m_max);
    hkVector4Comparison mask;
    mask.setAnd(maskA, maskB);
    return mask.allAreSet(hkVector4Comparison::MASK_XYZ);
}

template<class Aabb, class hkIdxType>
void hkAabbTree<Aabb, hkIdxType>::fixupTree(Node * node, hkIdxType idx, hkIdxType skipIdx)
{
    node->setSkipNodeIdx(skipIdx);
    if (node->isLeaf())
        return;
    Node * child0 = getChild(node, 0);
    Node * child1 = getChild(node, 1);
    child0->setParentNodeIdx(idx);
    child1->setParentNodeIdx(idx);
    fixupTree(child0, node->getChildIdx(0), node->getChildIdx(1));
    fixupTree(child1, node->getChildIdx(1), skipIdx);
    Aabb::combine(child0->m_volume, child1->m_volume, node->m_volume);
}

template<class Aabb, class hkIdxType>
hkIdxType hkAabbTree<Aabb, hkIdxType>::add(hkAabb const & box, void * data)
{
    Node leaf;
    Aabb::convertAabbToTreeSpace(box, m_offsetLow, m_offsetHigh, m_scale, leaf.m_volume);
    leaf.setLeafData(data);
    hkIdxType idx = m_nodeManager.pushBack(m_rootNode, m_rootNodeIdx, leaf);
    if (m_rootNodeIdx == INVALID_IDX)
    {
        Node * node = m_nodeManager.getNode(idx);
        node->setParentNodeIdx(INVALID_IDX);
        node->setSkipNodeIdx(INVALID_IDX);
        m_rootNode = node;
        m_rootNodeIdx = idx;
    }
    else
    {
        hkIdxType parentIdx;
        m_nodeManager.newNode(m_rootNode, m_rootNodeIdx, parentIdx);
        addLeafInternal(m_rootNodeIdx, idx, parentIdx);
    }
    ++m_numLeaves;
    return idx;
}

template<class Aabb, class hkIdxType>
void hkAabbTree<Aabb, hkIdxType>::remove(hkIdxType idx)
{
    if (!m_rootNode->isLeaf())
    {
        hkIdxType parentIdx;
        removeLeafInternal(idx, parentIdx);
        m_nodeManager.deleteNode(parentIdx);
    }
    else
    {
        m_rootNode = 0;
        m_rootNodeIdx = INVALID_IDX;
    }
    m_nodeManager.deleteNode(idx);
    --m_numLeaves;
}

template<class Aabb, class hkIdxType>
void hkAabbTree<Aabb, hkIdxType>::update(hkIdxType idx, hkAabb const & box)
{
    if (m_rootNodeIdx == idx)
    {
        Node * root = getNode(idx);
        Aabb::convertAabbToTreeSpace(box, m_offsetLow, m_offsetHigh, m_scale, root->m_volume);
        return;
    }

    hkIdxType nodeIdx;
    removeLeafInternal(idx, nodeIdx);
    Node * leaf = getNode(idx);
    Aabb volume;
    Aabb::convertAabbToTreeSpace(box, m_offsetLow, m_offsetHigh, m_scale, volume);
    leaf->m_volume = volume;
    addLeafInternal(m_rootNodeIdx, idx, nodeIdx);
}

template<class Aabb, class hkIdxType>
void hkAabbTree<Aabb, hkIdxType>::checkConsistency(Node * start, Node * skipNode)
{
    if (start)
    {
        Node const * node = start;
        hkInplaceArray<Node const *, 128> stack;
        while (true)
        {
            if (node->isLeaf())
            {
                if (stack.isEmpty())
                {
                    Node const * thisSkipNode = getSkipNode(node);
#line 341
                    HK_ASSERT(0x1b6082b6, thisSkipNode == skipNode);
                    break;
                }
                Node const * thisSkipNode = getSkipNode(node);
#line 345
                HK_ASSERT(0x138c05c1, thisSkipNode == stack.back());
                node = stack.back();
                stack.popBack();
            }
            else
            {
                Node const * child0 = getChild(node, 0);
                Node const * child1 = getChild(node, 1);
                Node const * childParent0 = getParent(child0);
                Node const * childParent1 = getParent(child1);
                Node const * childSkip0 = getSkipNode(child0);
                Node const * childSkip1 = getSkipNode(child1);
#line 358
                HK_ASSERT(0x392956f9, childParent0 == childParent1);
                HK_ASSERT(0x10dc9f17, childSkip0 == child1);
                if (stack.getSize())
                {
#line 363
                    HK_ASSERT(0x58043233, childSkip1 == stack.back());
                }
                else
                {
#line 367
                    HK_ASSERT(0x6a33c813, childSkip1 == skipNode);
                }
                Aabb bv;
                Aabb::combine(child0->m_volume, child1->m_volume, bv);
#line 372
                HK_ASSERT(0x2d7c7574, bv.equals( node->m_volume ));
                node = child0;
                stack.pushBack(childSkip0);
            }
        }
    }
}

template<class Aabb, class hkIdxType>
void hkAabbTree<Aabb, hkIdxType>::rebuild()
{
    hkArray<hkIdxType> leafNodes;
    hkArray<hkIdxType> branchNodes;
    collectNodesInternal(m_rootNodeIdx, &branchNodes, &leafNodes);
    for (int i = 0; i < branchNodes.getSize(); ++i)
        if (branchNodes[i] != m_rootNodeIdx)
            m_nodeManager.removeAt(branchNodes[i]);
    m_numLeaves = leafNodes.getSize();
    if (!m_numLeaves)
        return;

    Node * rootPtr = m_rootNode;
    hkArray<Aabb> leafVolumes;
    leafVolumes.setSize(m_numLeaves);
    hkArray<void *> userDatas;
    userDatas.setSize(m_numLeaves);
    for (int i = 0; i < m_numLeaves; ++i)
    {
        Node * leaf = getNode(leafNodes[i]);
        leafVolumes[i] = leaf->m_volume;
        userDatas[i] = leaf->template getLeafData<void*>();
    }
    if (m_numLeaves == 1)
    {
        m_rootNode->setLeafData(userDatas[0]);
        m_rootNode->setSkipNodeIdx(INVALID_IDX);
    }
    else
    {
        buildTreeInternal(leafVolumes.begin(), userDatas.begin(), m_numLeaves, m_rootNode, leafNodes, true);
    }
    {
        hkArray<hkIdxType> checkLeaves;
        collectLeaves(m_rootNodeIdx, checkLeaves);
        for (int i = 0; i < leafNodes.getSize(); ++i)
        {
            int idx = checkLeaves.indexOf(leafNodes[i]);
#line 582
            HK_ASSERT(0x31683442, idx != -1);
            Node * leaf = m_nodeManager.getNode(checkLeaves[idx]);
            HK_ASSERT(0x22191d84, leaf->template getLeafData<void*>() == userDatas[i]);
            HK_ASSERT(0x519c22cb, leaf->m_volume.equals( leafVolumes[i] ));
            checkLeaves.removeAt(idx);
        }
#line 589
        HK_ASSERT(0x5f29286d, checkLeaves.getSize() == 0);
    }
#line 593
    HK_ASSERT(0x2c1f792e, rootPtr == m_rootNode);
    fixupTree(m_rootNode, m_rootNodeIdx, INVALID_IDX);
    checkConsistency(m_rootNode, 0);
}

template<class T>
inline T hkSelectOther(T selected, T first, T second)
{
    return T(hkUlong(selected) ^ hkUlong(first) ^ hkUlong(second));
}

template<class Aabb, class hkIdxType>
void hkAabbTree<Aabb, hkIdxType>::addLeafInternal(hkIdxType rootIdx, hkIdxType leafIdx, hkIdxType parentIdx)
{
    Node * rootNode = m_nodeManager.getNode(rootIdx);
    Node * newLeaf = m_nodeManager.getNode(leafIdx);
    Node * pair = m_nodeManager.getNode(parentIdx);
    Aabb volume = newLeaf->m_volume;
    typename Aabb::Metric metric = volume.getMetric();
    Node * currentNode = rootNode;
    hkIdxType currentIdx = rootIdx;
    int childIdx = 0;
    while (!currentNode->isLeaf())
    {
        Node * leftChild = getChild(currentNode, 0);
        Node * rightChild = getChild(currentNode, 1);
        childIdx = metric.select(leftChild->m_volume, rightChild->m_volume);
        currentIdx = currentNode->getChildIdx(childIdx);
        currentNode = getChild(currentNode, childIdx);
    }
    Node * parent = getParent(currentNode);
    hkIdxType nodeIdx = currentNode->getParentIdx();
    Aabb::combine(newLeaf->m_volume, currentNode->m_volume, pair->m_volume);
    pair->setChildIdx(0, currentIdx);
    pair->setChildIdx(1, leafIdx);
    currentNode->setParentNodeIdx(parentIdx);
    newLeaf->setParentNodeIdx(parentIdx);
    {
        hkIdxType skipIdx = currentNode->getSkipNodeIdx();
        currentNode->setSkipNodeIdx(leafIdx);
        newLeaf->setSkipNodeIdx(skipIdx);
        pair->setSkipNodeIdx(skipIdx);
    }
    if (parent)
    {
        parent->setChildIdx(childIdx, parentIdx);
        pair->setParentNodeIdx(nodeIdx);
        if (childIdx == 1)
        {
            Node * left = getChild(parent, 0);
            while (true)
            {
                left->setSkipNodeIdx(parentIdx);
                if (!left->isLeaf())
                {
                    left = getChild(left, 1);
                    continue;
                }
                break;
            }
        }
        do
        {
            if (!parent->m_volume.contains(volume))
                parent->m_volume.includeAabb(volume);
            else
                break;
            parent = getParent(parent);
        } while (parent);
    }
    else
    {
        m_rootNode = pair;
        m_rootNode->setParentNodeIdx(INVALID_IDX);
        m_rootNodeIdx = parentIdx;
    }
}

template<class Aabb, class hkIdxType>
typename hkAabbTree<Aabb, hkIdxType>::Node * hkAabbTree<Aabb, hkIdxType>::removeLeafInternal(hkIdxType idx, hkIdxType & parentIdx)
{
    Node * leaf = m_nodeManager.getNode(idx);
    Node * parent = getParent(leaf);
    Node * ancestorNode = getParent(parent);
    hkIdxType ancestorIndex = parent->getParentIdx();
    Node * brother = hkSelectOther(leaf, getChild(parent, 0), getChild(parent, 1));
    hkIdxType brotherIdx = hkSelectOther(idx, parent->getChildIdx(0), parent->getChildIdx(1));
    parentIdx = leaf->getParentIdx();
    Node * newRoot;
    if (ancestorNode)
    {
        int index = getChild(ancestorNode, 1) == parent;
        ancestorNode->setChildIdx(index, brotherIdx);
        brother->setParentNodeIdx(ancestorIndex);
        newRoot = m_rootNode;
        if (index == 1)
        {
            Node * left = getChild(ancestorNode, 0);
            while (true)
            {
                left->setSkipNodeIdx(brotherIdx);
                if (left->isLeaf())
                    break;
                left = getChild(left, 1);
            }
        }
        do
        {
            Aabb volume;
            Aabb::combine(getChild(ancestorNode, 0)->m_volume, getChild(ancestorNode, 1)->m_volume, volume);
            if (!volume.equals(ancestorNode->m_volume))
            {
                ancestorNode->m_volume = volume;
                ancestorNode = getParent(ancestorNode);
            }
            else
            {
                newRoot = ancestorNode;
                break;
            }
        } while (ancestorNode);
    }
    else
    {
        m_rootNode = brother;
        brother->setParentNodeIdx(INVALID_IDX);
        newRoot = m_rootNode;
        m_rootNodeIdx = brotherIdx;
    }

    if (getChild(parent, 0) == brother)
    {
        Node * current = brother;
        hkIdxType skipIdx = parent->getSkipNodeIdx();
        while (true)
        {
            current->setSkipNodeIdx(skipIdx);
            if (current->isLeaf())
                break;
            current = getChild(current, 1);
        }
    }
    return newRoot;
}

template<class Aabb, class Index>
void splitInto2(hkAabb const & bounds, Aabb * boxes, hkArray<Index> & order, Index start, int count,
    hkAabb & leftSpace, hkAabb & rightSpace, int & numLeft, int & numRight)
{
    leftSpace.setEmpty();
    rightSpace.setEmpty();
    hkVector4 centroid;
    hkVector4 dimensions;
    // Delay halving the center until the split axis is known.
    centroid.setAdd4(bounds.m_max, bounds.m_min);
    dimensions.setSub4(bounds.m_max, bounds.m_min);
    int dimension = dimensions.getMajorAxis();
    float width = dimensions(dimension);
    float pivot = centroid(dimension) * 0.5f;
    int middle;
    if (width > 2.0f * FLT_EPSILON)
    {
        int left = start;
        int right = start + count - 1;
        do
        {
            while (true)
            {
                int idx = order[left];
                hkVector4 point;
                boxes[idx].center(point);
                if (point(dimension) <= pivot)
                {
                    ++left;
                    leftSpace.includePoint(point);
                    continue;
                }
                break;
            }
            while (true)
            {
                int idx = order[right];
                hkVector4 point;
                boxes[idx].center(point);
                if (point(dimension) > pivot)
                {
                    --right;
                    rightSpace.includePoint(point);
                    continue;
                }
                break;
            }
            if (left >= right)
                break;
            hkAlgorithm::swap(order[left], order[right]);
            {
                int idx0 = order[left];
                int idx1 = order[right];
                hkVector4 pointA;
                hkVector4 pointB;
                boxes[idx0].center(pointA);
                boxes[idx1].center(pointB);
                leftSpace.includePoint(pointA);
                rightSpace.includePoint(pointB);
            }
            ++left;
            --right;
        } while (left <= right);
        middle = left;
        {
            int leftCount = middle - start;
            int nRight = count - leftCount;
            hkAabb lV;
            lV.setEmpty();
            hkAabb rV;
            rV.setEmpty();
            for (int i = 0; i < leftCount; ++i)
            {
                hkVector4 point;
                boxes[order[start + i]].center(point);
                lV.includePoint(point);
            }
            for (int i = 0; i < nRight; ++i)
            {
                hkVector4 point;
                boxes[order[start + leftCount + i]].center(point);
                rV.includePoint(point);
            }
#line 102
            HK_ASSERT(0x10687443, lV.equals( (const hkAabb&)leftSpace ));
            HK_ASSERT(0x7687a1d8, rV.equals( (const hkAabb&)rightSpace ));
        }
    }
    else
    {
        middle = start + (count >> 1);
        leftSpace = bounds;
        rightSpace = bounds;
    }
    numLeft = middle - start;
    numRight = count - numLeft;
}

template class hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>;
template class hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>;
template class hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>;
template class hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>;

/* ---------- private code */

/* ---------- reverse engineering */

// const hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::`RTTI Complete Object Locator'; // "??_R4?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@6B@"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@8"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::`RTTI Base Class Array'; // "??_R2?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@8"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@8"
// const hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::`RTTI Complete Object Locator'; // "??_R4?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@6B@"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@8"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::`RTTI Base Class Array'; // "??_R2?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@8"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@8"
// const hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::`RTTI Complete Object Locator'; // "??_R4?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@6B@"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@8"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::`RTTI Base Class Array'; // "??_R2?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@8"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@8"
// const hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::`RTTI Complete Object Locator'; // "??_R4?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@6B@"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@8"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::`RTTI Base Class Array'; // "??_R2?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@8"
// hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@8"
// class hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::`RTTI Type Descriptor'; // "??_R0?AV?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@8"
// class hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::`RTTI Type Descriptor'; // "??_R0?AV?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@8"
// class hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::`RTTI Type Descriptor'; // "??_R0?AV?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@8"
// class hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::`RTTI Type Descriptor'; // "??_R0?AV?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@8"

// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::iShouldNotHaveVtable(void) const;
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator new(unsigned int);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator delete(void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator new(unsigned int, void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator new[](unsigned int, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator delete(void *, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator delete[](void *, void *);
// public: virtual hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::~hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(void);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getRootNode(void) const;
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getRootNodeIdx(void) const;
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getNumLeaves(void) const;
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::NodeManager(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::iShouldNotHaveVtable(void) const;
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator new(unsigned int);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator delete(void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator new(unsigned int, void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator new[](unsigned int, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator delete(void *, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator delete[](void *, void *);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::Node(void);
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::getParentIdx(void) const;
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::getSkipNodeIdx(void) const;
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::getChildIdx(int) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::setSkipNodeIdx(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::setParentNodeIdx(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::setChildIdx(int, unsigned int);
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::isLeaf(void) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::setLeafData(void *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::iShouldNotHaveVtable(void) const;
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator new(unsigned int);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator delete(void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator new(unsigned int, void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator new[](unsigned int, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator delete(void *, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator delete[](void *, void *);
// public: virtual hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::~hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(void);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getRootNode(void) const;
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getRootNodeIdx(void) const;
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getNumLeaves(void) const;
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::NodeManager(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::iShouldNotHaveVtable(void) const;
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator new(unsigned int);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator delete(void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator new(unsigned int, void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator new[](unsigned int, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator delete(void *, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator delete[](void *, void *);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::Node(void);
// public: hkAabbTreeData::hkAabbTreeAabb16::hkAabbTreeAabb16(void);
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::getParentIdx(void) const;
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::getSkipNodeIdx(void) const;
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::getChildIdx(int) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::setSkipNodeIdx(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::setParentNodeIdx(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::setChildIdx(int, unsigned int);
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::isLeaf(void) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::setLeafData(void *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::iShouldNotHaveVtable(void) const;
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator new(unsigned int);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator delete(void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator new(unsigned int, void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator new[](unsigned int, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator delete(void *, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator delete[](void *, void *);
// public: virtual hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::~hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(void);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getRootNode(void) const;
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getRootNodeIdx(void) const;
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getNumLeaves(void) const;
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::NodeManager(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::iShouldNotHaveVtable(void) const;
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator new(unsigned int);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator delete(void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator new(unsigned int, void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator new[](unsigned int, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator delete(void *, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator delete[](void *, void *);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::Node(void);
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::getParentIdx(void) const;
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::getSkipNodeIdx(void) const;
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::getChildIdx(int) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::setSkipNodeIdx(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::setParentNodeIdx(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::setChildIdx(int, unsigned short);
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::isLeaf(void) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::setLeafData(void *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::iShouldNotHaveVtable(void) const;
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator delete(void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator new(unsigned int, void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator new[](unsigned int, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator delete(void *, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator delete[](void *, void *);
// public: virtual hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::~hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(void);
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::getNumLeaves(void) const;
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::NodeManager(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::iShouldNotHaveVtable(void) const;
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator new(unsigned int);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator delete(void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator new(unsigned int, void *);
// public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator new[](unsigned int, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator delete(void *, void *);
// public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator delete[](void *, void *);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::Node(void);
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::getParentIdx(void) const;
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::getSkipNodeIdx(void) const;
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::getChildIdx(int) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::setSkipNodeIdx(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::setParentNodeIdx(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::setChildIdx(int, unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::setLeafData(void *);
// merged_84784248;
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::~NodeManager(void);
// public: hkAabbTreeData::hkAabbTreeAabb::hkAabbTreeAabb(void);
// merged_847842F8;
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::~NodeManager(void);
// merged_84784378;
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::~NodeManager(void);
// merged_847843F8;
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::~NodeManager(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>(void);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::build(class hkAabb *, void **, int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &);
// public: static void hkAabbTreeData::hkAabbTreeAabb::convertAabbToTreeSpace(class hkAabb const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, struct hkAabbTreeData::hkAabbTreeAabb &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::rebuild(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::checkConsistency(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *);
// public: static void hkAabbTreeData::hkAabbTreeAabb::combine(struct hkAabbTreeData::hkAabbTreeAabb const &, struct hkAabbTreeData::hkAabbTreeAabb const &, struct hkAabbTreeData::hkAabbTreeAabb &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::clear(void);
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::add(class hkAabb const &, void *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::remove(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::update(unsigned int, class hkAabb const &);
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::countLeaves(unsigned int) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::collectLeaves(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::collectInternals(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getChild(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getSkipNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getParent(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getNode(unsigned int) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::buildTreeInternal(struct hkAabbTreeData::hkAabbTreeAabb *, void **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, class hkArray<unsigned int, struct hkContainerHeapAllocator> &, bool);
// public: void hkAabbTreeData::hkAabbTreeAabb::center(class hkVector4&) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::fixupTree(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, unsigned int, unsigned int);
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::collectNodesInternal(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> *, class hkArray<unsigned int, struct hkContainerHeapAllocator> *) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::addLeafInternal(unsigned int, unsigned int, unsigned int);
// public: int hkAabbTreeData::hkAabbTreeAabb::Metric::select(struct hkAabbTreeData::hkAabbTreeAabb const &, struct hkAabbTreeData::hkAabbTreeAabb const &) const;
// public: struct hkAabbTreeData::hkAabbTreeAabb::Metric hkAabbTreeData::hkAabbTreeAabb::getMetric(void) const;
// private: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::removeLeafInternal(unsigned int, unsigned int &);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>(void);
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *&, unsigned int &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node &);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::newNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *&, unsigned int &, unsigned int &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::deleteNode(unsigned int);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::getNode(unsigned int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::getNode(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::removeAt(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::reserve(unsigned int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *&, unsigned int &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::clear(void);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::build(class hkAabb *, void **, int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &);
// public: static void hkAabbTreeData::hkAabbTreeAabb16::convertAabbToTreeSpace(class hkAabb const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, struct hkAabbTreeData::hkAabbTreeAabb16&);
// public: static void hkAabbTreeData::hkAabbTreeAabb16::convertAabbToTreeSpace(struct hkAabbUint32const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, struct hkAabbTreeData::hkAabbTreeAabb16&);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::rebuild(void);
// public: int hkAabbTreeData::hkAabbTreeAabb16::equals(struct hkAabbTreeData::hkAabbTreeAabb16const &) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::checkConsistency(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *);
// public: static void hkAabbTreeData::hkAabbTreeAabb16::combine(struct hkAabbTreeData::hkAabbTreeAabb16const &, struct hkAabbTreeData::hkAabbTreeAabb16const &, struct hkAabbTreeData::hkAabbTreeAabb16&);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::clear(void);
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::add(class hkAabb const &, void *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::remove(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::update(unsigned int, class hkAabb const &);
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::countLeaves(unsigned int) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::collectLeaves(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::collectInternals(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getChild(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getSkipNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getParent(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getNode(unsigned int) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::buildTreeInternal(struct hkAabbTreeData::hkAabbTreeAabb16*, void **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, class hkArray<unsigned int, struct hkContainerHeapAllocator> &, bool);
// public: void hkAabbTreeData::hkAabbTreeAabb16::center(class hkVector4&) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::fixupTree(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, unsigned int, unsigned int);
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::collectNodesInternal(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> *, class hkArray<unsigned int, struct hkContainerHeapAllocator> *) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::addLeafInternal(unsigned int, unsigned int, unsigned int);
// public: int hkAabbTreeData::hkAabbTreeAabb16::Metric::select(struct hkAabbTreeData::hkAabbTreeAabb16const &, struct hkAabbTreeData::hkAabbTreeAabb16const &) const;
// public: struct hkAabbTreeData::hkAabbTreeAabb16::Metric hkAabbTreeData::hkAabbTreeAabb16::getMetric(void) const;
// public: class hkBool hkAabbTreeData::hkAabbTreeAabb16::contains(struct hkAabbTreeData::hkAabbTreeAabb16const &) const;
// public: void hkAabbTreeData::hkAabbTreeAabb16::includeAabb(struct hkAabbTreeData::hkAabbTreeAabb16const &);
// private: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::removeLeafInternal(unsigned int, unsigned int &);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>(void);
// public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *&, unsigned int &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node &);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::newNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *&, unsigned int &, unsigned int &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::deleteNode(unsigned int);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::getNode(unsigned int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::getNode(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::removeAt(unsigned int);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::reserve(unsigned int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *&, unsigned int &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::clear(void);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::build(class hkAabb *, void **, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::rebuild(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::checkConsistency(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::clear(void);
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::add(class hkAabb const &, void *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::remove(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::update(unsigned short, class hkAabb const &);
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::countLeaves(unsigned short) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::collectLeaves(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> &) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::collectInternals(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> &) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getChild(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getSkipNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getParent(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getNode(unsigned short) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::buildTreeInternal(struct hkAabbTreeData::hkAabbTreeAabb *, void **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, bool);
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::fixupTree(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, unsigned short, unsigned short);
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::collectNodesInternal(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> *, class hkArray<unsigned short, struct hkContainerHeapAllocator> *) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::addLeafInternal(unsigned short, unsigned short, unsigned short);
// private: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::removeLeafInternal(unsigned short, unsigned short &);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>(void);
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *&, unsigned short &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node &);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::newNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *&, unsigned short &, unsigned short &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::deleteNode(unsigned short);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::getNode(unsigned short) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::getNode(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::removeAt(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::reserve(unsigned short, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *&, unsigned short &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::clear(void);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::build(class hkAabb *, void **, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::rebuild(void);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::checkConsistency(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::clear(void);
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::add(class hkAabb const &, void *);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::remove(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::update(unsigned short, class hkAabb const &);
// public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::countLeaves(unsigned short) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::collectLeaves(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> &) const;
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::collectInternals(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> &) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::getChild(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::getSkipNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::getParent(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::buildTreeInternal(struct hkAabbTreeData::hkAabbTreeAabb16*, void **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, bool);
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::fixupTree(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, unsigned short, unsigned short);
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::collectNodesInternal(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> *, class hkArray<unsigned short, struct hkContainerHeapAllocator> *) const;
// private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::addLeafInternal(unsigned short, unsigned short, unsigned short);
// public: int hkAabb::equals(class hkAabb const &) const;
// private: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::removeLeafInternal(unsigned short, unsigned short &);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>(void);
// public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *&, unsigned short &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node &);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::newNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *&, unsigned short &, unsigned short &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::deleteNode(unsigned short);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::getNode(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::removeAt(unsigned short);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::reserve(unsigned short, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *&, unsigned short &);
// public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::clear(void);
// public: struct hkAabbTreeData::hkAabbTreeAabb & hkAabbTreeData::hkAabbTreeAabb::operator=(struct hkAabbTreeData::hkAabbTreeAabb const &);
// public: OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(void);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node & hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator=(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const &);
// public: OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(void);
// public: OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(void);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node & hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator=(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const &);
// public: OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArray<unsigned int, struct hkContainerHeapAllocator>::reserve(int);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>::setSize(int);
// public: hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>::setSize(int);
// public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *const &);
// public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, 64>::~hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, 64>(void);
// public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>::pushBack(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> const &);
// public: hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>::setSize(int);
// public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *const &);
// public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, 64>::~hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, 64>(void);
// public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>::pushBack(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> const &);
// public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *const &);
// public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, 64>::~hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, 64>(void);
// public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>::pushBack(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> const &);
// public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *const &);
// public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, 64>::~hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, 64>(void);
// public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>::pushBack(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const &);
// public: hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>(void);
// public: struct hkAabbTreeData::hkAabbTreeAabb & hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::operator[](int);
// public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::_setSize(class hkMemoryAllocator &, int);
// public: struct hkAabbTreeData::hkAabbTreeAabb * hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::begin(void);
// public: hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::~hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>(void);
// public: unsigned int & hkArrayBase<unsigned int>::back(void);
// public: void hkArrayBase<unsigned int>::removeAt(int);
// public: void hkArrayBase<unsigned int>::popBack(int);
// public: void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::getLeafData<void *>(void) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *& hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::back(void);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::getSize(void) const;
// public: class hkBool hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::isEmpty(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::popBack(int);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::_pushBack(class hkMemoryAllocator &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *const &);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>(int);
// public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> & hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::back(void);
// public: class hkBool hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::isEmpty(void) const;
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::popBack(int);
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::_pushBack(class hkMemoryAllocator &, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> const &);
// public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> * hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::expandByUnchecked(int);
// public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>::~hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, 64>::hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, 64>(int);
// void splitInto2<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(class hkAabb const &, struct hkAabbTreeData::hkAabbTreeAabb *, class hkArray<unsigned int, struct hkContainerHeapAllocator> &, unsigned int, int, class hkAabb &, class hkAabb &, int &, int &);
// struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkSelectOther<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *);
// unsigned int hkSelectOther<unsigned int>(unsigned int, unsigned int, unsigned int);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::operator[](int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::operator[](int);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::getSize(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::clear(void);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::_setSize(class hkMemoryAllocator &, int);
// public: hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>(void);
// public: struct hkAabbTreeData::hkAabbTreeAabb16& hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::operator[](int);
// public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::_setSize(class hkMemoryAllocator &, int);
// public: struct hkAabbTreeData::hkAabbTreeAabb16* hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::begin(void);
// public: hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::~hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>(void);
// public: void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::getLeafData<void *>(void) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *& hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::back(void);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::getSize(void) const;
// public: class hkBool hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::isEmpty(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::popBack(int);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::_pushBack(class hkMemoryAllocator &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *const &);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>(int);
// public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> & hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::back(void);
// public: class hkBool hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::isEmpty(void) const;
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::popBack(int);
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::_pushBack(class hkMemoryAllocator &, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> const &);
// public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> * hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::expandByUnchecked(int);
// public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>::~hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, 64>::hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, 64>(int);
// void splitInto2<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(class hkAabb const &, struct hkAabbTreeData::hkAabbTreeAabb16*, class hkArray<unsigned int, struct hkContainerHeapAllocator> &, unsigned int, int, class hkAabb &, class hkAabb &, int &, int &);
// struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkSelectOther<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::operator[](int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::operator[](int);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::getSize(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::clear(void);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::_setSize(class hkMemoryAllocator &, int);
// public: void hkArrayBase<unsigned short>::popBack(int);
// public: void hkArrayBase<unsigned short>::pushBackUnchecked(unsigned short const &);
// public: void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::getLeafData<void *>(void) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *& hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::back(void);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::getSize(void) const;
// public: class hkBool hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::isEmpty(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::popBack(int);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::_pushBack(class hkMemoryAllocator &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *const &);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>(int);
// public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> & hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::back(void);
// public: class hkBool hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::isEmpty(void) const;
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::popBack(int);
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::_pushBack(class hkMemoryAllocator &, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> const &);
// public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> * hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::expandByUnchecked(int);
// public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>::~hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, 64>::hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, 64>(int);
// void splitInto2<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(class hkAabb const &, struct hkAabbTreeData::hkAabbTreeAabb *, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, unsigned short, int, class hkAabb &, class hkAabb &, int &, int &);
// struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkSelectOther<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *);
// unsigned short hkSelectOther<unsigned short>(unsigned short, unsigned short, unsigned short);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::operator[](int) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::operator[](int);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::getSize(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::clear(void);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::_setSize(class hkMemoryAllocator &, int);
// public: void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::getLeafData<void *>(void) const;
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *& hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::back(void);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::getSize(void) const;
// public: class hkBool hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::isEmpty(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::popBack(int);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::_pushBack(class hkMemoryAllocator &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *const &);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>(int);
// public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> & hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::back(void);
// public: class hkBool hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::isEmpty(void) const;
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::popBack(int);
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::_pushBack(class hkMemoryAllocator &, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const &);
// public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::expandByUnchecked(int);
// public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>::~hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, 64>::hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, 64>(int);
// void splitInto2<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(class hkAabb const &, struct hkAabbTreeData::hkAabbTreeAabb16*, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, unsigned short, int, class hkAabb &, class hkAabb &, int &, int &);
// struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkSelectOther<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *);
// public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::operator[](int);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::clear(void);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::_setSize(class hkMemoryAllocator &, int);
// public: void hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const **, int, int);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>::hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, int);
// public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const **, int, int);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>::hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, int);
// public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const **, int, int);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>::hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, int);
// public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const **, int, int);
// public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>::hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, int);
// public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<struct hkAabbTreeData::hkAabbTreeAabb>(struct hkAabbTreeData::hkAabbTreeAabb *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkAabbTreeData::hkAabbTreeAabb>(struct hkAabbTreeData::hkAabbTreeAabb *, int, struct hkTraitBool<0>);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const **, int, int);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>(void);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *const &, struct hkTraitBool<1>);
// public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, int);
// public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::~hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(void);
// public: int hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::getCapacity(void) const;
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::constructWithCopy<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> const &, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<struct hkAabbTreeData::hkAabbTreeAabb16>(struct hkAabbTreeData::hkAabbTreeAabb16*, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkAabbTreeData::hkAabbTreeAabb16>(struct hkAabbTreeData::hkAabbTreeAabb16*, int, struct hkTraitBool<0>);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const **, int, int);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>(void);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *const &, struct hkTraitBool<1>);
// public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, int);
// public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::~hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(void);
// public: int hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::getCapacity(void) const;
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::constructWithCopy<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> const &, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, int, struct hkTraitBool<0>);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const **, int, int);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>(void);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *const &, struct hkTraitBool<1>);
// public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, int);
// public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::~hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(void);
// public: int hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::getCapacity(void) const;
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::constructWithCopy<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> const &, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, int, struct hkTraitBool<0>);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const **, int, int);
// public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>(void);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *const &, struct hkTraitBool<1>);
// public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, int);
// public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::~hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(void);
// public: int hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::getCapacity(void) const;
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::constructWithCopy<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const &, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::clear(void);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::clear(void);
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::clear(void);
// public: int hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::getCapacity(void) const;
// public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::clear(void);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::clear(void);
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::clear(void);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::clear(void);
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::clear(void);
// public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::clear(void);
// public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::clear(void);

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::iShouldNotHaveVtable(void) const
//{
//    mangled_ppc("?iShouldNotHaveVtable@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAXXZ");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator new(unsigned int)
//{
//    mangled_ppc("??2?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAPAXI@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAXPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAPAXIPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator new[](unsigned int, void *)
//{
//    mangled_ppc("??_U?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAPAXIPAX@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator delete(void *, void *)
//{
//    mangled_ppc("??3?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAXPAX0@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::operator delete[](void *, void *)
//{
//    mangled_ppc("??_V?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAXPAX0@Z");
//};

//public: virtual hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::~hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(void)
//{
//    mangled_ppc("??1?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UAA@XZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getRootNode(void) const
//{
//    mangled_ppc("?getRootNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAPAUNode@1@XZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getRootNodeIdx(void) const
//{
//    mangled_ppc("?getRootNodeIdx@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAIXZ");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getNumLeaves(void) const
//{
//    mangled_ppc("?getNumLeaves@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAHXZ");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::NodeManager(void)
//{
//    mangled_ppc("??0NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::iShouldNotHaveVtable(void) const
//{
//    mangled_ppc("?iShouldNotHaveVtable@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAXXZ");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator new(unsigned int)
//{
//    mangled_ppc("??2Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAPAXI@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator delete(void *)
//{
//    mangled_ppc("??3Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAXPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAPAXIPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator new[](unsigned int, void *)
//{
//    mangled_ppc("??_UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAPAXIPAX@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator delete(void *, void *)
//{
//    mangled_ppc("??3Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAXPAX0@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator delete[](void *, void *)
//{
//    mangled_ppc("??_VNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@SAXPAX0@Z");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::Node(void)
//{
//    mangled_ppc("??0Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::getParentIdx(void) const
//{
//    mangled_ppc("?getParentIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAIXZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::getSkipNodeIdx(void) const
//{
//    mangled_ppc("?getSkipNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAIXZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::getChildIdx(int) const
//{
//    mangled_ppc("?getChildIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAIH@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::setSkipNodeIdx(unsigned int)
//{
//    mangled_ppc("?setSkipNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::setParentNodeIdx(unsigned int)
//{
//    mangled_ppc("?setParentNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::setChildIdx(int, unsigned int)
//{
//    mangled_ppc("?setChildIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXHI@Z");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::isLeaf(void) const
//{
//    mangled_ppc("?isLeaf@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAHXZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::setLeafData(void *)
//{
//    mangled_ppc("?setLeafData@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXPAX@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::iShouldNotHaveVtable(void) const
//{
//    mangled_ppc("?iShouldNotHaveVtable@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAXXZ");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator new(unsigned int)
//{
//    mangled_ppc("??2?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAPAXI@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAXPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAPAXIPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator new[](unsigned int, void *)
//{
//    mangled_ppc("??_U?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAPAXIPAX@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator delete(void *, void *)
//{
//    mangled_ppc("??3?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAXPAX0@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::operator delete[](void *, void *)
//{
//    mangled_ppc("??_V?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAXPAX0@Z");
//};

//public: virtual hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::~hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(void)
//{
//    mangled_ppc("??1?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UAA@XZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getRootNode(void) const
//{
//    mangled_ppc("?getRootNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAPAUNode@1@XZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getRootNodeIdx(void) const
//{
//    mangled_ppc("?getRootNodeIdx@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAIXZ");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getNumLeaves(void) const
//{
//    mangled_ppc("?getNumLeaves@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAHXZ");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::NodeManager(void)
//{
//    mangled_ppc("??0NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::iShouldNotHaveVtable(void) const
//{
//    mangled_ppc("?iShouldNotHaveVtable@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAXXZ");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator new(unsigned int)
//{
//    mangled_ppc("??2Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAPAXI@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator delete(void *)
//{
//    mangled_ppc("??3Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAXPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAPAXIPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator new[](unsigned int, void *)
//{
//    mangled_ppc("??_UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAPAXIPAX@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator delete(void *, void *)
//{
//    mangled_ppc("??3Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAXPAX0@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::operator delete[](void *, void *)
//{
//    mangled_ppc("??_VNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@SAXPAX0@Z");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::Node(void)
//{
//    mangled_ppc("??0Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: hkAabbTreeData::hkAabbTreeAabb16::hkAabbTreeAabb16(void)
//{
//    mangled_ppc("??0hkAabbTreeAabb16@hkAabbTreeData@@QAA@XZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::getParentIdx(void) const
//{
//    mangled_ppc("?getParentIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAIXZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::getSkipNodeIdx(void) const
//{
//    mangled_ppc("?getSkipNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAIXZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::getChildIdx(int) const
//{
//    mangled_ppc("?getChildIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAIH@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::setSkipNodeIdx(unsigned int)
//{
//    mangled_ppc("?setSkipNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::setParentNodeIdx(unsigned int)
//{
//    mangled_ppc("?setParentNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::setChildIdx(int, unsigned int)
//{
//    mangled_ppc("?setChildIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXHI@Z");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::isLeaf(void) const
//{
//    mangled_ppc("?isLeaf@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAHXZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::setLeafData(void *)
//{
//    mangled_ppc("?setLeafData@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXPAX@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::iShouldNotHaveVtable(void) const
//{
//    mangled_ppc("?iShouldNotHaveVtable@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAXXZ");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator new(unsigned int)
//{
//    mangled_ppc("??2?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAPAXI@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAXPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAPAXIPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator new[](unsigned int, void *)
//{
//    mangled_ppc("??_U?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAPAXIPAX@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator delete(void *, void *)
//{
//    mangled_ppc("??3?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAXPAX0@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::operator delete[](void *, void *)
//{
//    mangled_ppc("??_V?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAXPAX0@Z");
//};

//public: virtual hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::~hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(void)
//{
//    mangled_ppc("??1?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UAA@XZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getRootNode(void) const
//{
//    mangled_ppc("?getRootNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAPAUNode@1@XZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getRootNodeIdx(void) const
//{
//    mangled_ppc("?getRootNodeIdx@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAGXZ");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getNumLeaves(void) const
//{
//    mangled_ppc("?getNumLeaves@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAHXZ");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::NodeManager(void)
//{
//    mangled_ppc("??0NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::iShouldNotHaveVtable(void) const
//{
//    mangled_ppc("?iShouldNotHaveVtable@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAXXZ");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator new(unsigned int)
//{
//    mangled_ppc("??2Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAPAXI@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator delete(void *)
//{
//    mangled_ppc("??3Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAXPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAPAXIPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator new[](unsigned int, void *)
//{
//    mangled_ppc("??_UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAPAXIPAX@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator delete(void *, void *)
//{
//    mangled_ppc("??3Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAXPAX0@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator delete[](void *, void *)
//{
//    mangled_ppc("??_VNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@SAXPAX0@Z");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::Node(void)
//{
//    mangled_ppc("??0Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::getParentIdx(void) const
//{
//    mangled_ppc("?getParentIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAGXZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::getSkipNodeIdx(void) const
//{
//    mangled_ppc("?getSkipNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAGXZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::getChildIdx(int) const
//{
//    mangled_ppc("?getChildIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAGH@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::setSkipNodeIdx(unsigned short)
//{
//    mangled_ppc("?setSkipNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::setParentNodeIdx(unsigned short)
//{
//    mangled_ppc("?setParentNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::setChildIdx(int, unsigned short)
//{
//    mangled_ppc("?setChildIdx@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXHG@Z");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::isLeaf(void) const
//{
//    mangled_ppc("?isLeaf@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAHXZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::setLeafData(void *)
//{
//    mangled_ppc("?setLeafData@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXPAX@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::iShouldNotHaveVtable(void) const
//{
//    mangled_ppc("?iShouldNotHaveVtable@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAXXZ");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAXPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAPAXIPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator new[](unsigned int, void *)
//{
//    mangled_ppc("??_U?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAPAXIPAX@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator delete(void *, void *)
//{
//    mangled_ppc("??3?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAXPAX0@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::operator delete[](void *, void *)
//{
//    mangled_ppc("??_V?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAXPAX0@Z");
//};

//public: virtual hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::~hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(void)
//{
//    mangled_ppc("??1?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UAA@XZ");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::getNumLeaves(void) const
//{
//    mangled_ppc("?getNumLeaves@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAHXZ");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::NodeManager(void)
//{
//    mangled_ppc("??0NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::iShouldNotHaveVtable(void) const
//{
//    mangled_ppc("?iShouldNotHaveVtable@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAXXZ");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator new(unsigned int)
//{
//    mangled_ppc("??2Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAPAXI@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator delete(void *)
//{
//    mangled_ppc("??3Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAXPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAPAXIPAX@Z");
//};

//public: static void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator new[](unsigned int, void *)
//{
//    mangled_ppc("??_UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAPAXIPAX@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator delete(void *, void *)
//{
//    mangled_ppc("??3Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAXPAX0@Z");
//};

//public: static void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::operator delete[](void *, void *)
//{
//    mangled_ppc("??_VNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@SAXPAX0@Z");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::Node(void)
//{
//    mangled_ppc("??0Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::getParentIdx(void) const
//{
//    mangled_ppc("?getParentIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAGXZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::getSkipNodeIdx(void) const
//{
//    mangled_ppc("?getSkipNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAGXZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::getChildIdx(int) const
//{
//    mangled_ppc("?getChildIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAGH@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::setSkipNodeIdx(unsigned short)
//{
//    mangled_ppc("?setSkipNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::setParentNodeIdx(unsigned short)
//{
//    mangled_ppc("?setParentNodeIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::setChildIdx(int, unsigned short)
//{
//    mangled_ppc("?setChildIdx@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXHG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::setLeafData(void *)
//{
//    mangled_ppc("?setLeafData@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXPAX@Z");
//};

//merged_84784248
//{
//    mangled_ppc("merged_84784248");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::~NodeManager(void)
//{
//    mangled_ppc("??1NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: hkAabbTreeData::hkAabbTreeAabb::hkAabbTreeAabb(void)
//{
//    mangled_ppc("??0hkAabbTreeAabb@hkAabbTreeData@@QAA@XZ");
//};

//merged_847842F8
//{
//    mangled_ppc("merged_847842F8");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::~NodeManager(void)
//{
//    mangled_ppc("??1NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAA@XZ");
//};

//merged_84784378
//{
//    mangled_ppc("merged_84784378");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::~NodeManager(void)
//{
//    mangled_ppc("??1NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAA@XZ");
//};

//merged_847843F8
//{
//    mangled_ppc("merged_847843F8");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::~NodeManager(void)
//{
//    mangled_ppc("??1NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("??0?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAA@ABVhkVector4@@00@Z");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(void)
//{
//    mangled_ppc("??0?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::build(class hkAabb *, void **, int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?build@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXPAVhkAabb@@PAPAXHAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkAabbTreeData::hkAabbTreeAabb::convertAabbToTreeSpace(class hkAabb const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, struct hkAabbTreeData::hkAabbTreeAabb &)
//{
//    mangled_ppc("?convertAabbToTreeSpace@hkAabbTreeAabb@hkAabbTreeData@@SAXABVhkAabb@@ABVhkVector4@@11AAU12@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::rebuild(void)
//{
//    mangled_ppc("?rebuild@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXXZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::checkConsistency(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *)
//{
//    mangled_ppc("?checkConsistency@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXPAUNode@1@0@Z");
//};

//public: static void hkAabbTreeData::hkAabbTreeAabb::combine(struct hkAabbTreeData::hkAabbTreeAabb const &, struct hkAabbTreeData::hkAabbTreeAabb const &, struct hkAabbTreeData::hkAabbTreeAabb &)
//{
//    mangled_ppc("?combine@hkAabbTreeAabb@hkAabbTreeData@@SAXABU12@0AAU12@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::clear(void)
//{
//    mangled_ppc("?clear@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXXZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::add(class hkAabb const &, void *)
//{
//    mangled_ppc("?add@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAIABVhkAabb@@PAX@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::remove(unsigned int)
//{
//    mangled_ppc("?remove@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::update(unsigned int, class hkAabb const &)
//{
//    mangled_ppc("?update@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXIABVhkAabb@@@Z");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::countLeaves(unsigned int) const
//{
//    mangled_ppc("?countLeaves@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAHI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::collectLeaves(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectLeaves@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAXIAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::collectInternals(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectInternals@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAXIAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getChild(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, int) const
//{
//    mangled_ppc("?getChild@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAPAUNode@1@PBU21@H@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getSkipNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *) const
//{
//    mangled_ppc("?getSkipNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAPAUNode@1@PBU21@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getParent(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *) const
//{
//    mangled_ppc("?getParent@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAPAUNode@1@PBU21@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::getNode(unsigned int) const
//{
//    mangled_ppc("?getNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAPAUNode@1@I@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::buildTreeInternal(struct hkAabbTreeData::hkAabbTreeAabb *, void **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, class hkArray<unsigned int, struct hkContainerHeapAllocator> &, bool)
//{
//    mangled_ppc("?buildTreeInternal@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@AAAXPAUhkAabbTreeAabb@hkAabbTreeData@@PAPAXHPAUNode@1@AAV?$hkArray@IUhkContainerHeapAllocator@@@@_N@Z");
//};

//public: void hkAabbTreeData::hkAabbTreeAabb::center(class hkVector4&) const
//{
//    mangled_ppc("?center@hkAabbTreeAabb@hkAabbTreeData@@QBAXAAVhkVector4@@@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::fixupTree(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, unsigned int, unsigned int)
//{
//    mangled_ppc("?fixupTree@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@AAAXPAUNode@1@II@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::collectNodesInternal(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> *, class hkArray<unsigned int, struct hkContainerHeapAllocator> *) const
//{
//    mangled_ppc("?collectNodesInternal@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@ABAXIPAV?$hkArray@IUhkContainerHeapAllocator@@@@0@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::addLeafInternal(unsigned int, unsigned int, unsigned int)
//{
//    mangled_ppc("?addLeafInternal@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@AAAXIII@Z");
//};

//public: int hkAabbTreeData::hkAabbTreeAabb::Metric::select(struct hkAabbTreeData::hkAabbTreeAabb const &, struct hkAabbTreeData::hkAabbTreeAabb const &) const
//{
//    mangled_ppc("?select@Metric@hkAabbTreeAabb@hkAabbTreeData@@QBAHABU23@0@Z");
//};

//public: struct hkAabbTreeData::hkAabbTreeAabb::Metric hkAabbTreeData::hkAabbTreeAabb::getMetric(void) const
//{
//    mangled_ppc("?getMetric@hkAabbTreeAabb@hkAabbTreeData@@QBA?AUMetric@12@XZ");
//};

//private: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::removeLeafInternal(unsigned int, unsigned int &)
//{
//    mangled_ppc("?removeLeafInternal@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@AAAPAUNode@1@IAAI@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAA@XZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAA@XZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *&, unsigned int &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node &)
//{
//    mangled_ppc("?pushBack@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAIAAPAUNode@2@AAIAAU32@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::newNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *&, unsigned int &, unsigned int &)
//{
//    mangled_ppc("?newNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAPAUNode@2@AAPAU32@AAI1@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::deleteNode(unsigned int)
//{
//    mangled_ppc("?deleteNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::getNode(unsigned int) const
//{
//    mangled_ppc("?getNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAPBUNode@2@I@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::getNode(unsigned int)
//{
//    mangled_ppc("?getNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAPAUNode@2@I@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::removeAt(unsigned int)
//{
//    mangled_ppc("?removeAt@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::reserve(unsigned int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *&, unsigned int &)
//{
//    mangled_ppc("?reserve@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXIAAPAUNode@2@AAI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::NodeManager::clear(void)
//{
//    mangled_ppc("?clear@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAXXZ");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("??0?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAA@ABVhkVector4@@00@Z");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(void)
//{
//    mangled_ppc("??0?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::build(class hkAabb *, void **, int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?build@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXPAVhkAabb@@PAPAXHAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkAabbTreeData::hkAabbTreeAabb16::convertAabbToTreeSpace(class hkAabb const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, struct hkAabbTreeData::hkAabbTreeAabb16&)
//{
//    mangled_ppc("?convertAabbToTreeSpace@hkAabbTreeAabb16@hkAabbTreeData@@SAXABVhkAabb@@ABVhkVector4@@11AAU12@@Z");
//};

//public: static void hkAabbTreeData::hkAabbTreeAabb16::convertAabbToTreeSpace(struct hkAabbUint32const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, struct hkAabbTreeData::hkAabbTreeAabb16&)
//{
//    mangled_ppc("?convertAabbToTreeSpace@hkAabbTreeAabb16@hkAabbTreeData@@SAXABUhkAabbUint32@@ABVhkVector4@@11AAU12@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::rebuild(void)
//{
//    mangled_ppc("?rebuild@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXXZ");
//};

//public: int hkAabbTreeData::hkAabbTreeAabb16::equals(struct hkAabbTreeData::hkAabbTreeAabb16const &) const
//{
//    mangled_ppc("?equals@hkAabbTreeAabb16@hkAabbTreeData@@QBAHABU12@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::checkConsistency(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *)
//{
//    mangled_ppc("?checkConsistency@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXPAUNode@1@0@Z");
//};

//public: static void hkAabbTreeData::hkAabbTreeAabb16::combine(struct hkAabbTreeData::hkAabbTreeAabb16const &, struct hkAabbTreeData::hkAabbTreeAabb16const &, struct hkAabbTreeData::hkAabbTreeAabb16&)
//{
//    mangled_ppc("?combine@hkAabbTreeAabb16@hkAabbTreeData@@SAXABU12@0AAU12@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::clear(void)
//{
//    mangled_ppc("?clear@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXXZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::add(class hkAabb const &, void *)
//{
//    mangled_ppc("?add@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAIABVhkAabb@@PAX@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::remove(unsigned int)
//{
//    mangled_ppc("?remove@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::update(unsigned int, class hkAabb const &)
//{
//    mangled_ppc("?update@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXIABVhkAabb@@@Z");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::countLeaves(unsigned int) const
//{
//    mangled_ppc("?countLeaves@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAHI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::collectLeaves(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectLeaves@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAXIAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::collectInternals(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectInternals@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAXIAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getChild(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, int) const
//{
//    mangled_ppc("?getChild@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAPAUNode@1@PBU21@H@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getSkipNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *) const
//{
//    mangled_ppc("?getSkipNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAPAUNode@1@PBU21@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getParent(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *) const
//{
//    mangled_ppc("?getParent@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAPAUNode@1@PBU21@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::getNode(unsigned int) const
//{
//    mangled_ppc("?getNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAPAUNode@1@I@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::buildTreeInternal(struct hkAabbTreeData::hkAabbTreeAabb16*, void **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, class hkArray<unsigned int, struct hkContainerHeapAllocator> &, bool)
//{
//    mangled_ppc("?buildTreeInternal@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@AAAXPAUhkAabbTreeAabb16@hkAabbTreeData@@PAPAXHPAUNode@1@AAV?$hkArray@IUhkContainerHeapAllocator@@@@_N@Z");
//};

//public: void hkAabbTreeData::hkAabbTreeAabb16::center(class hkVector4&) const
//{
//    mangled_ppc("?center@hkAabbTreeAabb16@hkAabbTreeData@@QBAXAAVhkVector4@@@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::fixupTree(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, unsigned int, unsigned int)
//{
//    mangled_ppc("?fixupTree@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@AAAXPAUNode@1@II@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::collectNodesInternal(unsigned int, class hkArray<unsigned int, struct hkContainerHeapAllocator> *, class hkArray<unsigned int, struct hkContainerHeapAllocator> *) const
//{
//    mangled_ppc("?collectNodesInternal@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@ABAXIPAV?$hkArray@IUhkContainerHeapAllocator@@@@0@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::addLeafInternal(unsigned int, unsigned int, unsigned int)
//{
//    mangled_ppc("?addLeafInternal@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@AAAXIII@Z");
//};

//public: int hkAabbTreeData::hkAabbTreeAabb16::Metric::select(struct hkAabbTreeData::hkAabbTreeAabb16const &, struct hkAabbTreeData::hkAabbTreeAabb16const &) const
//{
//    mangled_ppc("?select@Metric@hkAabbTreeAabb16@hkAabbTreeData@@QBAHABU23@0@Z");
//};

//public: struct hkAabbTreeData::hkAabbTreeAabb16::Metric hkAabbTreeData::hkAabbTreeAabb16::getMetric(void) const
//{
//    mangled_ppc("?getMetric@hkAabbTreeAabb16@hkAabbTreeData@@QBA?AUMetric@12@XZ");
//};

//public: class hkBool hkAabbTreeData::hkAabbTreeAabb16::contains(struct hkAabbTreeData::hkAabbTreeAabb16const &) const
//{
//    mangled_ppc("?contains@hkAabbTreeAabb16@hkAabbTreeData@@QBA?AVhkBool@@ABU12@@Z");
//};

//public: void hkAabbTreeData::hkAabbTreeAabb16::includeAabb(struct hkAabbTreeData::hkAabbTreeAabb16const &)
//{
//    mangled_ppc("?includeAabb@hkAabbTreeAabb16@hkAabbTreeData@@QAAXABU12@@Z");
//};

//private: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::removeLeafInternal(unsigned int, unsigned int &)
//{
//    mangled_ppc("?removeLeafInternal@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@AAAPAUNode@1@IAAI@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAA@XZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAA@XZ");
//};

//public: unsigned int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *&, unsigned int &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node &)
//{
//    mangled_ppc("?pushBack@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAIAAPAUNode@2@AAIAAU32@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::newNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *&, unsigned int &, unsigned int &)
//{
//    mangled_ppc("?newNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAPAUNode@2@AAPAU32@AAI1@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::deleteNode(unsigned int)
//{
//    mangled_ppc("?deleteNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::getNode(unsigned int) const
//{
//    mangled_ppc("?getNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAPBUNode@2@I@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::getNode(unsigned int)
//{
//    mangled_ppc("?getNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAPAUNode@2@I@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::removeAt(unsigned int)
//{
//    mangled_ppc("?removeAt@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::reserve(unsigned int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *&, unsigned int &)
//{
//    mangled_ppc("?reserve@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXIAAPAUNode@2@AAI@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::NodeManager::clear(void)
//{
//    mangled_ppc("?clear@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAAXXZ");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("??0?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAA@ABVhkVector4@@00@Z");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(void)
//{
//    mangled_ppc("??0?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::build(class hkAabb *, void **, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?build@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXPAVhkAabb@@PAPAXHAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::rebuild(void)
//{
//    mangled_ppc("?rebuild@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXXZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::checkConsistency(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *)
//{
//    mangled_ppc("?checkConsistency@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXPAUNode@1@0@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::clear(void)
//{
//    mangled_ppc("?clear@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXXZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::add(class hkAabb const &, void *)
//{
//    mangled_ppc("?add@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAGABVhkAabb@@PAX@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::remove(unsigned short)
//{
//    mangled_ppc("?remove@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::update(unsigned short, class hkAabb const &)
//{
//    mangled_ppc("?update@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXGABVhkAabb@@@Z");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::countLeaves(unsigned short) const
//{
//    mangled_ppc("?countLeaves@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAHG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::collectLeaves(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectLeaves@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAXGAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::collectInternals(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectInternals@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAXGAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getChild(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, int) const
//{
//    mangled_ppc("?getChild@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAPAUNode@1@PBU21@H@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getSkipNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *) const
//{
//    mangled_ppc("?getSkipNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAPAUNode@1@PBU21@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getParent(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *) const
//{
//    mangled_ppc("?getParent@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAPAUNode@1@PBU21@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::getNode(unsigned short) const
//{
//    mangled_ppc("?getNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAPAUNode@1@G@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::buildTreeInternal(struct hkAabbTreeData::hkAabbTreeAabb *, void **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, bool)
//{
//    mangled_ppc("?buildTreeInternal@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@AAAXPAUhkAabbTreeAabb@hkAabbTreeData@@PAPAXHPAUNode@1@AAV?$hkArray@GUhkContainerHeapAllocator@@@@_N@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::fixupTree(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, unsigned short, unsigned short)
//{
//    mangled_ppc("?fixupTree@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@AAAXPAUNode@1@GG@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::collectNodesInternal(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> *, class hkArray<unsigned short, struct hkContainerHeapAllocator> *) const
//{
//    mangled_ppc("?collectNodesInternal@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@ABAXGPAV?$hkArray@GUhkContainerHeapAllocator@@@@0@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::addLeafInternal(unsigned short, unsigned short, unsigned short)
//{
//    mangled_ppc("?addLeafInternal@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@AAAXGGG@Z");
//};

//private: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::removeLeafInternal(unsigned short, unsigned short &)
//{
//    mangled_ppc("?removeLeafInternal@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@AAAPAUNode@1@GAAG@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAA@XZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAA@XZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *&, unsigned short &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node &)
//{
//    mangled_ppc("?pushBack@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAGAAPAUNode@2@AAGAAU32@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::newNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *&, unsigned short &, unsigned short &)
//{
//    mangled_ppc("?newNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAPAUNode@2@AAPAU32@AAG1@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::deleteNode(unsigned short)
//{
//    mangled_ppc("?deleteNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::getNode(unsigned short) const
//{
//    mangled_ppc("?getNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAPBUNode@2@G@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::getNode(unsigned short)
//{
//    mangled_ppc("?getNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAPAUNode@2@G@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::removeAt(unsigned short)
//{
//    mangled_ppc("?removeAt@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::reserve(unsigned short, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *&, unsigned short &)
//{
//    mangled_ppc("?reserve@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXGAAPAUNode@2@AAG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::NodeManager::clear(void)
//{
//    mangled_ppc("?clear@NodeManager@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAXXZ");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("??0?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAA@ABVhkVector4@@00@Z");
//};

//public: hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(void)
//{
//    mangled_ppc("??0?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::build(class hkAabb *, void **, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?build@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXPAVhkAabb@@PAPAXHAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::rebuild(void)
//{
//    mangled_ppc("?rebuild@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXXZ");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::checkConsistency(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *)
//{
//    mangled_ppc("?checkConsistency@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXPAUNode@1@0@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::clear(void)
//{
//    mangled_ppc("?clear@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXXZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::add(class hkAabb const &, void *)
//{
//    mangled_ppc("?add@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAGABVhkAabb@@PAX@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::remove(unsigned short)
//{
//    mangled_ppc("?remove@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::update(unsigned short, class hkAabb const &)
//{
//    mangled_ppc("?update@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXGABVhkAabb@@@Z");
//};

//public: int hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::countLeaves(unsigned short) const
//{
//    mangled_ppc("?countLeaves@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAHG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::collectLeaves(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectLeaves@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAXGAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::collectInternals(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectInternals@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAXGAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::getChild(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, int) const
//{
//    mangled_ppc("?getChild@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAPAUNode@1@PBU21@H@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::getSkipNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *) const
//{
//    mangled_ppc("?getSkipNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAPAUNode@1@PBU21@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::getParent(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *) const
//{
//    mangled_ppc("?getParent@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAPAUNode@1@PBU21@@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::buildTreeInternal(struct hkAabbTreeData::hkAabbTreeAabb16*, void **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, bool)
//{
//    mangled_ppc("?buildTreeInternal@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@AAAXPAUhkAabbTreeAabb16@hkAabbTreeData@@PAPAXHPAUNode@1@AAV?$hkArray@GUhkContainerHeapAllocator@@@@_N@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::fixupTree(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, unsigned short, unsigned short)
//{
//    mangled_ppc("?fixupTree@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@AAAXPAUNode@1@GG@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::collectNodesInternal(unsigned short, class hkArray<unsigned short, struct hkContainerHeapAllocator> *, class hkArray<unsigned short, struct hkContainerHeapAllocator> *) const
//{
//    mangled_ppc("?collectNodesInternal@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@ABAXGPAV?$hkArray@GUhkContainerHeapAllocator@@@@0@Z");
//};

//private: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::addLeafInternal(unsigned short, unsigned short, unsigned short)
//{
//    mangled_ppc("?addLeafInternal@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@AAAXGGG@Z");
//};

//public: int hkAabb::equals(class hkAabb const &) const
//{
//    mangled_ppc("?equals@hkAabb@@QBAHABV1@@Z");
//};

//private: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::removeLeafInternal(unsigned short, unsigned short &)
//{
//    mangled_ppc("?removeLeafInternal@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@AAAPAUNode@1@GAAG@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAA@XZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAA@XZ");
//};

//public: unsigned short hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *&, unsigned short &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node &)
//{
//    mangled_ppc("?pushBack@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAGAAPAUNode@2@AAGAAU32@@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::newNode(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *&, unsigned short &, unsigned short &)
//{
//    mangled_ppc("?newNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAPAUNode@2@AAPAU32@AAG1@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::deleteNode(unsigned short)
//{
//    mangled_ppc("?deleteNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::getNode(unsigned short)
//{
//    mangled_ppc("?getNode@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAPAUNode@2@G@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::removeAt(unsigned short)
//{
//    mangled_ppc("?removeAt@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::reserve(unsigned short, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *&, unsigned short &)
//{
//    mangled_ppc("?reserve@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXGAAPAUNode@2@AAG@Z");
//};

//public: void hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::NodeManager::clear(void)
//{
//    mangled_ppc("?clear@NodeManager@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAAXXZ");
//};

//public: struct hkAabbTreeData::hkAabbTreeAabb & hkAabbTreeData::hkAabbTreeAabb::operator=(struct hkAabbTreeData::hkAabbTreeAabb const &)
//{
//    mangled_ppc("??4hkAabbTreeAabb@hkAabbTreeData@@QAAAAU01@ABU01@@Z");
//};

//public: OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(void)
//{
//    mangled_ppc("??0?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node & hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::operator=(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const &)
//{
//    mangled_ppc("??4Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QAAAAU01@ABU01@@Z");
//};

//public: OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(void)
//{
//    mangled_ppc("??0?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QAA@XZ");
//};

//public: OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(void)
//{
//    mangled_ppc("??0?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node & hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::operator=(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const &)
//{
//    mangled_ppc("??4Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QAAAAU01@ABU01@@Z");
//};

//public: OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(void)
//{
//    mangled_ppc("??0?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QAA@XZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArray<unsigned int, struct hkContainerHeapAllocator>::reserve(int)
//{
//    mangled_ppc("?reserve@?$hkArray@IUhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UhkAabbTreeAabb@hkAabbTreeData@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UhkAabbTreeAabb@hkAabbTreeData@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@$0IA@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXABQBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@Z");
//};

//public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, 64>::~hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, 64>(void)
//{
//    mangled_ppc("??1?$hkInplaceArrayAligned16@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@$0EA@@@QAA@XZ");
//};

//public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>::pushBack(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXABU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@Z");
//};

//public: hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UhkAabbTreeAabb16@hkAabbTreeData@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UhkAabbTreeAabb16@hkAabbTreeData@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@$0IA@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXABQBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@Z");
//};

//public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, 64>::~hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, 64>(void)
//{
//    mangled_ppc("??1?$hkInplaceArrayAligned16@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@$0EA@@@QAA@XZ");
//};

//public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>::pushBack(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXABU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@Z");
//};

//public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@$0IA@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXABQBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@Z");
//};

//public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, 64>::~hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, 64>(void)
//{
//    mangled_ppc("??1?$hkInplaceArrayAligned16@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@$0EA@@@QAA@XZ");
//};

//public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>::pushBack(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXABU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@Z");
//};

//public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@$0IA@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>::pushBack(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXABQBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@Z");
//};

//public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, 64>::~hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, 64>(void)
//{
//    mangled_ppc("??1?$hkInplaceArrayAligned16@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@$0EA@@@QAA@XZ");
//};

//public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>::pushBack(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXABU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@Z");
//};

//public: hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QAA@XZ");
//};

//public: struct hkAabbTreeData::hkAabbTreeAabb & hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QAAAAUhkAabbTreeAabb@hkAabbTreeData@@H@Z");
//};

//public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: struct hkAabbTreeData::hkAabbTreeAabb * hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QAAPAUhkAabbTreeAabb@hkAabbTreeData@@XZ");
//};

//public: hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UhkAabbTreeAabb@hkAabbTreeData@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::~hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QAA@XZ");
//};

//public: unsigned int & hkArrayBase<unsigned int>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@I@@QAAAAIXZ");
//};

//public: void hkArrayBase<unsigned int>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@I@@QAAXH@Z");
//};

//public: void hkArrayBase<unsigned int>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@I@@QAAXH@Z");
//};

//public: void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node::getLeafData<void *>(void) const
//{
//    mangled_ppc("??$getLeafData@PAX@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@QBAPAXXZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *& hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAAAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@XZ");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: class hkBool hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::_pushBack(class hkMemoryAllocator &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@ABQBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@Z");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@$0IA@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> & hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAAAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@XZ");
//};

//public: class hkBool hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::_pushBack(class hkMemoryAllocator &, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@ABU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@Z");
//};

//public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> * hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::expandByUnchecked(int)
//{
//    mangled_ppc("?expandByUnchecked@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAPAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@H@Z");
//};

//public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>::~hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, 64>::hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, 64>(int)
//{
//    mangled_ppc("??0?$hkInplaceArrayAligned16@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@$0EA@@@QAA@H@Z");
//};

//void splitInto2<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>(class hkAabb const &, struct hkAabbTreeData::hkAabbTreeAabb *, class hkArray<unsigned int, struct hkContainerHeapAllocator> &, unsigned int, int, class hkAabb &, class hkAabb &, int &, int &)
//{
//    mangled_ppc("??$splitInto2@UhkAabbTreeAabb@hkAabbTreeData@@I@@YAXABVhkAabb@@PAUhkAabbTreeAabb@hkAabbTreeData@@AAV?$hkArray@IUhkContainerHeapAllocator@@@@IHAAV0@3AAH4@Z");
//};

//struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node * hkSelectOther<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *)
//{
//    mangled_ppc("??$hkSelectOther@PAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@YAPAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@PAU01@00@Z");
//};

//unsigned int hkSelectOther<unsigned int>(unsigned int, unsigned int, unsigned int)
//{
//    mangled_ppc("??$hkSelectOther@I@@YAIIII@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QBAABUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@H@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAAAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@H@Z");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QAA@XZ");
//};

//public: struct hkAabbTreeData::hkAabbTreeAabb16& hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QAAAAUhkAabbTreeAabb16@hkAabbTreeData@@H@Z");
//};

//public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: struct hkAabbTreeData::hkAabbTreeAabb16* hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QAAPAUhkAabbTreeAabb16@hkAabbTreeData@@XZ");
//};

//public: hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UhkAabbTreeAabb16@hkAabbTreeData@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::~hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QAA@XZ");
//};

//public: void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node::getLeafData<void *>(void) const
//{
//    mangled_ppc("??$getLeafData@PAX@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@QBAPAXXZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *& hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAAAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@XZ");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: class hkBool hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::_pushBack(class hkMemoryAllocator &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@ABQBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@Z");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, 128, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@$0IA@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> & hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAAAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@XZ");
//};

//public: class hkBool hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::_pushBack(class hkMemoryAllocator &, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@ABU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@Z");
//};

//public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> * hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::expandByUnchecked(int)
//{
//    mangled_ppc("?expandByUnchecked@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAPAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@H@Z");
//};

//public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>::~hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, 64>::hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, 64>(int)
//{
//    mangled_ppc("??0?$hkInplaceArrayAligned16@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@$0EA@@@QAA@H@Z");
//};

//void splitInto2<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>(class hkAabb const &, struct hkAabbTreeData::hkAabbTreeAabb16*, class hkArray<unsigned int, struct hkContainerHeapAllocator> &, unsigned int, int, class hkAabb &, class hkAabb &, int &, int &)
//{
//    mangled_ppc("??$splitInto2@UhkAabbTreeAabb16@hkAabbTreeData@@I@@YAXABVhkAabb@@PAUhkAabbTreeAabb16@hkAabbTreeData@@AAV?$hkArray@IUhkContainerHeapAllocator@@@@IHAAV0@3AAH4@Z");
//};

//struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node * hkSelectOther<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *)
//{
//    mangled_ppc("??$hkSelectOther@PAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@YAPAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@PAU01@00@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QBAABUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@H@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAAAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@H@Z");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: void hkArrayBase<unsigned short>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@G@@QAAXH@Z");
//};

//public: void hkArrayBase<unsigned short>::pushBackUnchecked(unsigned short const &)
//{
//    mangled_ppc("?pushBackUnchecked@?$hkArrayBase@G@@QAAXABG@Z");
//};

//public: void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node::getLeafData<void *>(void) const
//{
//    mangled_ppc("??$getLeafData@PAX@Node@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@QBAPAXXZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *& hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAAAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@XZ");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: class hkBool hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::_pushBack(class hkMemoryAllocator &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@ABQBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@Z");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@$0IA@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> & hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAAAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@XZ");
//};

//public: class hkBool hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::_pushBack(class hkMemoryAllocator &, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@ABU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@Z");
//};

//public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> * hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::expandByUnchecked(int)
//{
//    mangled_ppc("?expandByUnchecked@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAPAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@H@Z");
//};

//public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>::~hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, 64>::hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, 64>(int)
//{
//    mangled_ppc("??0?$hkInplaceArrayAligned16@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@$0EA@@@QAA@H@Z");
//};

//void splitInto2<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>(class hkAabb const &, struct hkAabbTreeData::hkAabbTreeAabb *, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, unsigned short, int, class hkAabb &, class hkAabb &, int &, int &)
//{
//    mangled_ppc("??$splitInto2@UhkAabbTreeAabb@hkAabbTreeData@@G@@YAXABVhkAabb@@PAUhkAabbTreeAabb@hkAabbTreeData@@AAV?$hkArray@GUhkContainerHeapAllocator@@@@GHAAV0@3AAH4@Z");
//};

//struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node * hkSelectOther<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *)
//{
//    mangled_ppc("??$hkSelectOther@PAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@YAPAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@PAU01@00@Z");
//};

//unsigned short hkSelectOther<unsigned short>(unsigned short, unsigned short, unsigned short)
//{
//    mangled_ppc("??$hkSelectOther@G@@YAGGGG@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QBAABUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@H@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAAAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@H@Z");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: void * hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node::getLeafData<void *>(void) const
//{
//    mangled_ppc("??$getLeafData@PAX@Node@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@QBAPAXXZ");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *& hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAAAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@XZ");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: class hkBool hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::_pushBack(class hkMemoryAllocator &, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@ABQBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@Z");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>::~hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, 128, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@$0IA@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> & hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAAAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@XZ");
//};

//public: class hkBool hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QBA?AVhkBool@@XZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::_pushBack(class hkMemoryAllocator &, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@ABU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@Z");
//};

//public: struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::expandByUnchecked(int)
//{
//    mangled_ppc("?expandByUnchecked@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAPAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@H@Z");
//};

//public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>::~hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, 64>::hkInplaceArrayAligned16<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, 64>(int)
//{
//    mangled_ppc("??0?$hkInplaceArrayAligned16@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@$0EA@@@QAA@H@Z");
//};

//void splitInto2<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(class hkAabb const &, struct hkAabbTreeData::hkAabbTreeAabb16*, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, unsigned short, int, class hkAabb &, class hkAabb &, int &, int &)
//{
//    mangled_ppc("??$splitInto2@UhkAabbTreeAabb16@hkAabbTreeData@@G@@YAXABVhkAabb@@PAUhkAabbTreeAabb16@hkAabbTreeData@@AAV?$hkArray@GUhkContainerHeapAllocator@@@@GHAAV0@3AAH4@Z");
//};

//struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkSelectOther<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *)
//{
//    mangled_ppc("??$hkSelectOther@PAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@YAPAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@PAU01@00@Z");
//};

//public: struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node & hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAAAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@H@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: void hkArray<struct hkAabbTreeData::hkAabbTreeAabb, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UhkAabbTreeAabb@hkAabbTreeData@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const **, int, int)
//{
//    mangled_ppc("??0?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@PAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@HH@Z");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>::hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, int)
//{
//    mangled_ppc("??0?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@PAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@HH@Z");
//};

//public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkAabbTreeData::hkAabbTreeAabb16, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UhkAabbTreeAabb16@hkAabbTreeData@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const **, int, int)
//{
//    mangled_ppc("??0?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@PAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HH@Z");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>::hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, int)
//{
//    mangled_ppc("??0?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAA@PAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HH@Z");
//};

//public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const **, int, int)
//{
//    mangled_ppc("??0?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@PAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@HH@Z");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>::hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, int)
//{
//    mangled_ppc("??0?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@PAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@HH@Z");
//};

//public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>::hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const **, int, int)
//{
//    mangled_ppc("??0?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@PAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HH@Z");
//};

//public: void hkArray<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>::hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, int)
//{
//    mangled_ppc("??0?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAA@PAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HH@Z");
//};

//public: void hkArray<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTreeData::hkAabbTreeAabb>(struct hkAabbTreeData::hkAabbTreeAabb *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UhkAabbTreeAabb@hkAabbTreeData@@@hkArrayUtil@@SAXPAUhkAabbTreeAabb@hkAabbTreeData@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkAabbTreeData::hkAabbTreeAabb>(struct hkAabbTreeData::hkAabbTreeAabb *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UhkAabbTreeAabb@hkAabbTreeData@@@hkArrayUtil@@SAXPAUhkAabbTreeAabb@hkAabbTreeData@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const **, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAA@PAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@HH@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@HABQBU12@U?$hkTraitBool@$00@@@Z");
//};

//public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAA@PAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@HH@Z");
//};

//public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::~hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@HABU1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTreeData::hkAabbTreeAabb16>(struct hkAabbTreeData::hkAabbTreeAabb16*, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UhkAabbTreeAabb16@hkAabbTreeData@@@hkArrayUtil@@SAXPAUhkAabbTreeAabb16@hkAabbTreeData@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkAabbTreeData::hkAabbTreeAabb16>(struct hkAabbTreeData::hkAabbTreeAabb16*, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UhkAabbTreeAabb16@hkAabbTreeData@@@hkArrayUtil@@SAXPAUhkAabbTreeAabb16@hkAabbTreeData@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const **, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAA@PAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HH@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HABQBU12@U?$hkTraitBool@$00@@@Z");
//};

//public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAA@PAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HH@Z");
//};

//public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::~hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HABU1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@hkArrayUtil@@SAXPAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const **, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAA@PAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@HH@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAPBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@HABQBU12@U?$hkTraitBool@$00@@@Z");
//};

//public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAA@PAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@HH@Z");
//};

//public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::~hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@HABU1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const **, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAA@PAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HH@Z");
//};

//public: hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::~hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const **, int, struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAPBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HABQBU12@U?$hkTraitBool@$00@@@Z");
//};

//public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAA@PAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HH@Z");
//};

//public: hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::~hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HABU1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >(struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAU?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node>(struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@hkArrayUtil@@SAXPAUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UhkAabbTreeAabb@hkAabbTreeData@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned int> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@I@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkAabbTreeData::hkAabbTreeAabb16>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UhkAabbTreeAabb16@hkAabbTreeData@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned int> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@I@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb, unsigned short> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb@hkAabbTreeData@@G@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkAabbTree<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PBUNode@?$hkAabbTree@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct OptimizeStruct<struct hkAabbTreeData::hkAabbTreeAabb16, unsigned short> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@U?$OptimizeStruct@UhkAabbTreeAabb16@hkAabbTreeData@@G@@@@QAAXXZ");
//};

