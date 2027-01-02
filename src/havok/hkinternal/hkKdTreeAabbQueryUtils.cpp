/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_KDTREEAABBQUERYUTILS_INTERNAL
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkinternal/hkKdTreeAabbQueryUtils.h"
#include "havok/hkinternal/hkKdTreeAabbQueryUtilsInternal.h"

#undef HK_ASSERT
#define HK_ASSERT(id, cond) \
    do { \
        if (!(cond)) \
        { \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, __FILE_HAVOK__, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\KdTree\\QueryUtils\\hkKdTreeAabbQueryUtils.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkKdTreeAabbQueryUtils::queryAabbRecursive(
    hkKdTree const * tree,
    hkAabb const & aabb,
    hkArray<unsigned long, hkContainerTempAllocator> & hits)
{
    hkKdTreeNode const * root = tree->getRoot();
    hkKdTreeProjectedEntry const * projectedEntries = tree->getProjectedEntries();

#line 33
    HK_ASSERT(0x649b3d88, tree->getAabb().isValid());

    hkVector4 offset;
    reinterpret_cast<__vector4 &>(offset) = reinterpret_cast<__vector4 const &>(tree->getAabb().m_min);
    hkVector4 scale;
    scale.setSub4(tree->getAabb().m_max, tree->getAabb().m_min);

    _queryAabbRecursive(root, root, projectedEntries, scale, offset, aabb, hits);
}

void hkKdTreeAabbQueryUtils::_queryAabbRecursive(
    hkKdTreeNode const * root,
    hkKdTreeNode const * node,
    hkKdTreeProjectedEntry const * projectedEntries,
    hkVector4 const & scale,
    hkVector4 const & offset,
    hkAabb const & aabb,
    hkArray<unsigned long, hkContainerTempAllocator> & hits)
{
    hkKdTreeNode spuNode = *hkGetNodeFromMainMemory(node);

    if (spuNode.isLeaf32())
    {
        if (~spuNode.isEmptyLeaf32())
        {
            int numPrims = spuNode.getNumPrimitivesInLeaf();
            for (int i = 0; i < numPrims; ++i)
            {
                hkKdTreeProjectedEntry const * pe = hkGetProjectedEntry(spuNode, projectedEntries, i);
                unsigned long primId = pe->getPrimitiveId();

                hkAabb primAabb;
                hkKdTreeMath::getAabbFromProjectedEntry(pe, primAabb, offset, scale);

                if (aabb.overlaps(primAabb))
                {
                    hits.pushBack(primId);
                }
            }
        }
        return;
    }

    hkKdTreeNode const * leftPtr = hkGetLeftMainMemoryAddr(spuNode, node);
    hkKdTreeNode const * rightPtr = hkGetRightMainMemoryAddr(spuNode, node);

    int splitAxis = spuNode.getSplitAxis();
    float splitMin = hkConvertSplitTypeToReal(spuNode.getSplitMin(), offset(splitAxis), scale(splitAxis));
    float splitMax = hkConvertSplitTypeToReal(spuNode.getSplitMax(), offset(splitAxis), scale(splitAxis));

    if (aabb.m_max(splitAxis) < splitMin)
    {
        _queryAabbRecursive(root, leftPtr, projectedEntries, scale, offset, aabb, hits);
    }
    else if (aabb.m_min(splitAxis) > splitMax)
    {
        _queryAabbRecursive(root, rightPtr, projectedEntries, scale, offset, aabb, hits);
    }
    else
    {
        _queryAabbRecursive(root, leftPtr, projectedEntries, scale, offset, aabb, hits);
        _queryAabbRecursive(root, rightPtr, projectedEntries, scale, offset, aabb, hits);
    }
}

void hkKdTreeAabbQueryUtils::queryAabbIterative(
    hkKdTree const * tree,
    hkAabb const & aabb,
    hkArray<unsigned long, hkContainerTempAllocator> & hits)
{
    HK_MONITOR_TIMER("TtqueryAabb");
    hkTimeFunctionHelper timeblock97;

    hkKdTreeNode const * root = tree->getRoot();
    hkKdTreeProjectedEntry const * projectedEntries = tree->getProjectedEntries();

#line 100
    HK_ASSERT(0x5ee3bd23, tree->getAabb().isValid());

    hkVector4 offset;
    reinterpret_cast<__vector4 &>(offset) = reinterpret_cast<__vector4 const &>(tree->getAabb().m_min);
    hkVector4 scale;
    scale.setSub4(tree->getAabb().m_max, tree->getAabb().m_min);

    int stackSize = tree->m_treeFlags > 0 ? tree->m_treeFlags : DEFAULT_STACK_SIZE;
    queryAabbInternal(root, projectedEntries, scale, offset, aabb, stackSize, &hits, 0, 0);
}

unsigned int hkKdTreeAabbQueryUtils::queryAabbIterative(
    hkKdTree const * tree,
    hkAabb const & aabb,
    hkPrimitiveIdIterator * hitsOut,
    int maxHits)
{
    hkKdTreeNode const * root = tree->getRoot();
    hkKdTreeProjectedEntry const * projectedEntries = tree->getProjectedEntries();

#line 113
    HK_ASSERT(0x085432c7, tree->getAabb().isValid());

    hkVector4 offset;
    reinterpret_cast<__vector4 &>(offset) = reinterpret_cast<__vector4 const &>(tree->getAabb().m_min);
    hkVector4 scale;
    scale.setSub4(tree->getAabb().m_max, tree->getAabb().m_min);

    int stackSize = tree->m_treeFlags > 0 ? tree->m_treeFlags : DEFAULT_STACK_SIZE;
    return queryAabbInternal(root, projectedEntries, scale, offset, aabb, stackSize, 0, hitsOut, maxHits);
}

unsigned int hkKdTreeAabbQueryUtils::queryAabbInternal(
    hkKdTreeNode const * root,
    hkKdTreeProjectedEntry const * projectedEntries,
    hkVector4 const & scale,
    hkVector4 const & offset,
    hkAabb const & aabb,
    int stackSize,
    hkArray<unsigned long, hkContainerTempAllocator> * hitArray,
    hkPrimitiveIdIterator * hitsOut,
    int maxHits)
{
    hkKdTreeNode const * node = root;
    hkKdTreeNode spuNode = *hkGetNodeFromMainMemory(root);

    hkKdTreeNode const ** stackStart = hkAllocateStack<hkKdTreeNode const *>(stackSize, "hkKdTreeAabbQueryUtils::queryAabbInternal stack");
    hkKdTreeNode const ** stackPtr = stackStart;

    hkAabb const localAabb = aabb;

    hkVector4 hkOneOver65K;
    {
        __vector4 const oneOver65K = { 1.0f / 65535.0f, 1.0f / 65535.0f, 1.0f / 65535.0f, 1.0f / 65535.0f };
        hkOneOver65K.getQuad() = oneOver65K;
    }
    hkVector4 scaledScale;
    scaledScale.setMul4(scale, hkOneOver65K);

    unsigned int numOut = 0;

    while (true)
    {
        while (~spuNode.isLeaf32())
        {
            hkKdTreeNode const * leftPtr = hkGetLeftMainMemoryAddr(spuNode, node);
            hkKdTreeNode const * rightPtr = hkGetRightMainMemoryAddr(spuNode, node);

            int splitAxis = spuNode.getSplitAxis();
            float splitMin = hkConvertSplitTypeToReal(spuNode.getSplitMin(), offset(splitAxis), scale(splitAxis));
            float splitMax = hkConvertSplitTypeToReal(spuNode.getSplitMax(), offset(splitAxis), scale(splitAxis));

            if (localAabb.m_max(splitAxis) < splitMin)
            {
                node = leftPtr;
            }
            else if (localAabb.m_min(splitAxis) > splitMax)
            {
                node = rightPtr;
            }
            else
            {
#line 164
                HK_ASSERT(0x11e3ef2f, stackPtr - stackStart < stackSize);
                *stackPtr++ = rightPtr;
                node = leftPtr;
            }

            spuNode = *hkGetNodeFromMainMemory(node);
        }

        if (~spuNode.isEmptyLeaf32())
        {
            int numPrims = spuNode.getNumPrimitivesInLeaf();
            for (int i = 0; i < numPrims; ++i)
            {
                hkKdTreeProjectedEntry const * pe = hkGetProjectedEntry(spuNode, projectedEntries, i);
                unsigned long primId = pe->getPrimitiveId();

                hkAabb primAabb;
                hkKdTreeMath::getAabbFromProjectedEntry(pe, primAabb, offset, scale);

                if (aabb.overlaps(primAabb))
                {
                    if (hitArray)
                    {
                        hitArray->pushBack(primId);
                    }
                    else if (hitsOut)
                    {
                        *(*hitsOut) = primId;
                        (*hitsOut)++;
                        ++numOut;
                        if (static_cast<int>(numOut) >= maxHits)
                        {
                            goto done;
                        }
                    }
                }
            }
        }

        if (stackPtr == stackStart)
        {
            break;
        }
        node = *--stackPtr;
        spuNode = *hkGetNodeFromMainMemory(node);
    }

done:
    hkDeallocateStack(stackStart);
    return numOut;
}

/* ---------- private code */
