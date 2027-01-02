/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkinternal/hkAabbTreeQueryUtils.h"
#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkError.h"

extern __vector4 const hkQuadReal1111;

#define HK_REAL_MAX 3.40282e+38f

#define HK_TRANSPOSE4(v0, v1, v2, v3)                \
    do {                                             \
        __vector4 tmp0 = __vmrghw((v0), (v2));       \
        __vector4 tmp1 = __vmrghw((v1), (v3));       \
        __vector4 tmp2 = __vmrglw((v0), (v2));       \
        __vector4 tmp3 = __vmrglw((v1), (v3));       \
        (v0) = __vmrghw(tmp0, tmp1);                 \
        (v1) = __vmrglw(tmp0, tmp1);                 \
        (v2) = __vmrghw(tmp2, tmp3);                 \
        (v3) = __vmrglw(tmp2, tmp3);                 \
    } while (0)

/* ---------- globals */

hkVector4Comparison::Mask hkAabbTreeQueryUtilsData::s_numRaysToMask[5] =
{
    hkVector4Comparison::MASK_NONE,
    hkVector4Comparison::MASK_X,
    hkVector4Comparison::MASK_XY,
    hkVector4Comparison::MASK_XYZ,
    hkVector4Comparison::MASK_XYZW
};

/* ---------- hkAabbTreeQueryUtilsData */

hkAabbTreeData::RayBundle hkAabbTreeQueryUtilsData::bundleRays(
    hkVector4 const & from0, hkVector4 const & to0,
    hkVector4 const & from1, hkVector4 const & to1,
    hkVector4 const & from2, hkVector4 const & to2,
    hkVector4 const & from3, hkVector4 const & to3,
    hkVector4Comparison::Mask mask)
{
    hkAabbTreeData::Bundle orig;
    orig.m_data[0] = from0;
    orig.m_data[1] = from1;
    orig.m_data[2] = from2;
    hkVector4 fromRow3;
    fromRow3 = from3;
    hkAabbTreeData::Bundle dest;
    dest.m_data[0] = to0;
    dest.m_data[1] = to1;
    dest.m_data[2] = to2;
    hkVector4 toRow3;
    toRow3 = to3;

    HK_TRANSPOSE4(orig.m_data[0], orig.m_data[1], orig.m_data[2], fromRow3);
    HK_TRANSPOSE4(dest.m_data[0], dest.m_data[1], dest.m_data[2], toRow3);

    hkAabbTreeData::RayBundle res(orig, dest, mask);
    return res;
}

/* ---------- hkAabbTreeData */

hkAabbTreeData::RayBundle::RayBundle(Bundle const & from, Bundle const & to, hkVector4Comparison::Mask mask)
{
    static __vector4 const QuadRealMax_Const = { HK_REAL_MAX, HK_REAL_MAX, HK_REAL_MAX, HK_REAL_MAX };

    m_mask = mask;
    m_from = from;
    Bundle delta;
    for (int i = 0; i < 3; i++)
    {
        delta.m_data[i].setSub4(to.m_data[i], m_from.m_data[i]);
        hkVector4Comparison isZero = delta.m_data[i].compareEqual4(hkVector4::getZero());
        hkVector4 maskedDelta;
        maskedDelta.select32(delta.m_data[i], reinterpret_cast<hkVector4 const &>(hkQuadReal1111), isZero);
        hkVector4 invDelta;
        invDelta.setReciprocal4(maskedDelta);
        m_invDir.m_data[i].select32(invDelta, reinterpret_cast<hkVector4 const &>(QuadRealMax_Const), isZero);
    }
}

void hkAabbTreeData::Ray::setRay(hkVector4 const & start, hkVector4 const & end)
{
    static __vector4 const QuadRealMax_Const = { HK_REAL_MAX, HK_REAL_MAX, HK_REAL_MAX, HK_REAL_MAX };

    m_origin = start;
    hkVector4 delta;
    delta.setSub4(end, start);
    hkVector4Comparison isZero = delta.compareEqual4(hkVector4::getZero());
    hkVector4 maskedDelta;
    maskedDelta.select32(delta, reinterpret_cast<hkVector4 const &>(hkQuadReal1111), isZero);
    hkVector4 invDelta;
    invDelta.setReciprocal3(maskedDelta);
    m_invDirection.select32(invDelta, reinterpret_cast<hkVector4 const &>(QuadRealMax_Const), isZero);
}

int hkAabbTreeData::hkAabbTreeAabb::overlaps(Ray const & r, hkVector4 const & earlyOutHitFraction) const
{
    hkVector4 dNearTemp;
    hkVector4 dFarTemp;

    dNearTemp.setSub4(m_min, r.m_origin);
    dFarTemp.setSub4(m_max, r.m_origin);

    dNearTemp.mul4(r.m_invDirection);
    dFarTemp.mul4(r.m_invDirection);

    hkVector4 dNear;
    dNear.setMin4(dNearTemp, dFarTemp);
    hkVector4 dFar;
    dFar.setMax4(dNearTemp, dFarTemp);

    hkVector4 dNearY;
    dNearY.setBroadcast(dNear, 1);
    hkVector4 dNearZ;
    dNearZ.setBroadcast(dNear, 2);
    hkVector4 dFarY;
    dFarY.setBroadcast(dFar, 1);
    hkVector4 dFarZ;
    dFarZ.setBroadcast(dFar, 2);

    hkVector4 nearYZ;
    nearYZ.setMax4(dNearY, dNearZ);
    hkVector4 farYZ;
    farYZ.setMin4(dFarY, dFarZ);
    hkVector4 nearX;
    nearX.setMax4(dNear, hkVector4::getZero());
    hkVector4 farX;
    farX.setMin4(dFar, earlyOutHitFraction);

    nearX.setMax4(nearX, nearYZ);
    farX.setMin4(farX, farYZ);

    hkVector4Comparison nearLtFar = nearX.compareLessThan4(farX);
    return nearLtFar.anyIsSet(hkVector4Comparison::MASK_X);
}

int hkAabbTreeData::hkAabbTreeAabb::overlaps(RayBundle const & ray, hkVector4 const & earlyOutFractions, hkVector4Comparison & hitOut) const
{
    hkVector4 max[3];
    max[0].setBroadcast(m_max, 0);
    max[1].setBroadcast(m_max, 1);
    max[2].setBroadcast(m_max, 2);

    hkVector4 min[3];
    min[0].setBroadcast(m_min, 0);
    min[1].setBroadcast(m_min, 1);
    min[2].setBroadcast(m_min, 2);

    Bundle dNear;
    Bundle dFar;

    for (int i = 0; i < 3; i++)
    {
        hkVector4 dNearTmp;
        hkVector4 dFarTmp;
        dNearTmp.setSub4(min[i], ray.m_from.m_data[i]);
        dFarTmp.setSub4(max[i], ray.m_from.m_data[i]);
        dNearTmp.mul4(ray.m_invDir.m_data[i]);
        dFarTmp.mul4(ray.m_invDir.m_data[i]);

        dNear.m_data[i].setMin4(dNearTmp, dFarTmp);
        dFar.m_data[i].setMax4(dNearTmp, dFarTmp);
    }

    hkVector4 maxNear;
    hkVector4 minFar;

    maxNear.setMax4(dNear.m_data[0], dNear.m_data[1]);
    maxNear.setMax4(maxNear, dNear.m_data[2]);
    maxNear.setMax4(maxNear, hkVector4::getZero());

    minFar.setMin4(dFar.m_data[0], dFar.m_data[1]);
    minFar.setMin4(minFar, dFar.m_data[2]);
    minFar.setMin4(minFar, earlyOutFractions);

    hitOut.set(ray.m_mask);
    hitOut.setAnd(maxNear.compareLessThan4(minFar), hitOut);

    return hitOut.anyIsSet(ray.m_mask);
}

int hkAabbTreeData::hkAabbTreeAabb::overlaps(hkAabb const & aabb) const
{
    return hkAabb::overlaps(aabb);
}

void hkAabbTreeData::hkAabbTreeAabb::restoreAabb(hkAabbTreeAabb const & in, hkVector4 const &, hkVector4 const &, hkAabb & out)
{
    out = in;
}

int hkAabbTreeData::hkAabbTreeAabb16::overlaps(hkAabbTreeAabb16 const & testAabb) const
{
    int xCmp = (m_min[0] <= testAabb.m_max[0]) && (testAabb.m_min[0] <= m_max[0]);
    int yCmp = (m_min[1] <= testAabb.m_max[1]) && (testAabb.m_min[1] <= m_max[1]);
    int zCmp = (m_min[2] <= testAabb.m_max[2]) && (testAabb.m_min[2] <= m_max[2]);
    return xCmp && yCmp && zCmp;
}

void hkAabbTreeData::hkAabbTreeAabb16::restoreAabb(hkAabbTreeAabb16 const & in, hkVector4 const & bitScaleInv, hkVector4 const & bitOffsetLow, hkAabb & out)
{
    out.m_max.set(static_cast<float>(in.m_max[0] << 15), static_cast<float>(in.m_max[1] << 15), static_cast<float>(in.m_max[2] << 15), 0.0f);
    out.m_min.set(static_cast<float>(in.m_min[0] << 15), static_cast<float>(in.m_min[1] << 15), static_cast<float>(in.m_min[2] << 15), 0.0f);

    out.m_min.mul4(bitScaleInv);
    out.m_max.mul4(bitScaleInv);
    out.m_min.sub4(bitOffsetLow);
    out.m_max.sub4(bitOffsetLow);
}

/* ---------- hkAabb::overlaps & hkAabbUtil::distanceSquared */

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Common/Base/Types/Geometry/Aabb/hkAabb.inl"

int hkAabb::overlaps(hkAabb const & other) const
{
#line 16
    HK_ASSERT2(0x3f5578fc, isValid(), "Invalid aabb in hkAabb::overlaps.");
#line 17
    HK_ASSERT2(0x76dd800a, other.isValid(), "Invalid aabb in hkAabb::overlaps.");
    hkVector4Comparison mincomp = m_min.compareLessThanEqual4(other.m_max);
    hkVector4Comparison maxcomp = other.m_min.compareLessThanEqual4(m_max);
    hkVector4Comparison both;
    both.setAnd(mincomp, maxcomp);
    return both.allAreSet(hkVector4Comparison::MASK_XYZ);
}

#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

float hkAabbUtil::distanceSquared(hkAabb const & aabb, hkVector4 const & point)
{
    if (aabb.containsPoint(point))
    {
        return 0.0f;
    }
    else
    {
        hkVector4 c;
        c.setMin4(point, aabb.m_max);
        hkVector4 d;
        d.setMax4(c, aabb.m_min);
        return d.distanceToSquared3(point);
    }
}

/* ---------- hkAabbTreeUtil */

template<class Aabb, class hkIdxType>
typename hkAabbTree<Aabb, hkIdxType>::Node const * hkAabbTreeUtil::getNode(
    typename hkAabbTree<Aabb, hkIdxType>::Node const * node, int cacheIdx, bool isRoot)
{
    return node;
}

/* ---------- hkAabbTreeQueryUtils */

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Collide\\Tree\\AabbTree\\QueryUtils\\hkAabbTreeQueryUtils.cpp"

template<class Aabb, class hkIdxType>
void hkAabbTreeQueryUtils<Aabb, hkIdxType>::castRay(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    hkVector4 const & rayFrom,
    hkVector4 const & rayTo,
    Collector & collector,
    float initialEarlyOutFraction)
{
    if (!tree)
    {
        return;
    }

    typename hkAabbTree<Aabb, hkIdxType>::Node const * rNode = tree->getRootNode();
    typename hkAabbTree<Aabb, hkIdxType>::Node const * node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(rNode, 0, true);
    if (!node)
    {
        return;
    }

    hkVector4 earlyOut;
    earlyOut.setAll(initialEarlyOutFraction);

    hkAabbTreeData::Ray ray;
    ray.setRay(rayFrom, rayTo);

    hkVector4 bitScaleInv;
    hkVector4 offsetLow;
    reinterpret_cast<__vector4 &>(bitScaleInv) = reinterpret_cast<__vector4 const &>(tree->m_invScale);
    reinterpret_cast<__vector4 &>(offsetLow) = reinterpret_cast<__vector4 const &>(tree->m_offsetLow);

    int iter = 0;
    while (true)
    {
        iter++;
        hkAabbTreeData::hkAabbTreeAabb volume;
        Aabb::restoreAabb(node->m_volume, bitScaleInv, offsetLow, volume);
        typename hkAabbTree<Aabb, hkIdxType>::Node const * skipNode = tree->getSkipNode(node);

        if (volume.overlaps(ray, earlyOut))
        {
            if (!node->isLeaf())
            {
                node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(tree->getChild(node, 0), 0, true);
                continue;
            }
            float fraction = collector.addLeaf(node);
            earlyOut.setAll(fraction);
        }

        node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(skipNode, 0, true);
        if (node)
        {
            continue;
        }
        break;
    }
}

template<class Aabb, class hkIdxType>
void hkAabbTreeQueryUtils<Aabb, hkIdxType>::castRayBundle(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    typename hkAabbTree<Aabb, hkIdxType>::Node const * nodePpu,
    typename hkAabbTree<Aabb, hkIdxType>::Node const * escapeNode,
    hkAabbTreeData::RayBundle const & rayBundle,
    Collector * collectors[4],
    float earlyHitFractions[4])
{
    typename hkAabbTree<Aabb, hkIdxType>::Node const * node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(nodePpu, 0, true);
    castRayBundleSpu(tree, node, escapeNode, rayBundle, collectors, earlyHitFractions);
}

template<class Aabb, class hkIdxType>
void hkAabbTreeQueryUtils<Aabb, hkIdxType>::castRayBundleSpu(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    typename hkAabbTree<Aabb, hkIdxType>::Node const * nodeSpu,
    typename hkAabbTree<Aabb, hkIdxType>::Node const * escapeNode,
    hkAabbTreeData::RayBundle const & rayBundle,
    Collector * collectors[4],
    float earlyHitFractions[4])
{
    hkVector4Comparison hits;
    hkVector4 earlyOut;
    earlyOut.set(earlyHitFractions[0], earlyHitFractions[1], earlyHitFractions[2], earlyHitFractions[3]);

    hkVector4 const & bitScaleInv = tree->m_invScale;
    hkVector4 const & bitOffsetLow = tree->m_offsetLow;

    int numTests = 0;
    while (true)
    {
        hkAabbTreeData::hkAabbTreeAabb volume;
        Aabb::restoreAabb(nodeSpu->m_volume, bitScaleInv, bitOffsetLow, volume);
        typename hkAabbTree<Aabb, hkIdxType>::Node const * skipNode = tree->getSkipNode(nodeSpu);

        numTests++;
        if (volume.overlaps(rayBundle, earlyOut, hits))
        {
            if (!nodeSpu->isLeaf())
            {
                nodeSpu = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(tree->getChild(nodeSpu, 0), 0, true);
                continue;
            }
#line 324
            HK_ASSERT(0x2be69a85, hits.anyIsSet( rayBundle.m_mask ));
            for (int ir = 0; ir < 4; ir++)
            {
                if (hits.anyIsSet(hkVector4Comparison::s_components[ir]))
                {
#line 329
                    HK_ASSERT(0x7099deac, collectors[ir]);
                    earlyOut(ir) = collectors[ir]->addLeaf(nodeSpu);
                }
            }
        }

        if (skipNode != escapeNode)
        {
            nodeSpu = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(skipNode, 0, true);
            continue;
        }
        break;
    }
}

template<class Aabb, class hkIdxType>
int hkAabbTreeQueryUtils<Aabb, hkIdxType>::queryAabb(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    hkAabb const & aabb,
    void *** hitArray,
    int hitCapacity)
{
    if (!tree)
    {
        return 0;
    }
    return queryAabbInternal(tree, aabb, HK_NULL, hitArray, hitCapacity);
}

template<class Aabb, class hkIdxType>
int hkAabbTreeQueryUtils<Aabb, hkIdxType>::queryAabb(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    hkAabb const & aabb,
    Collector * collector)
{
    if (!tree)
    {
        return 0;
    }
    return queryAabbInternal(tree, aabb, collector, HK_NULL, 0);
}

template<class Aabb, class hkIdxType>
int hkAabbTreeQueryUtils<Aabb, hkIdxType>::castAabb(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    hkAabb const & queryVolume,
    hkAabbTreeData::CastVolumeInput & input,
    Collector * collector,
    float aabbCheckTolerance,
    void ** hitArray,
    int hitCapacity)
{
    if (!tree)
    {
        return 0;
    }

    typename hkAabbTree<Aabb, hkIdxType>::Node const * root = tree->getRootNode();
    typename hkAabbTree<Aabb, hkIdxType>::Node const * node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(root, 0, true);
    if (!node)
    {
        return 0;
    }

    hkAabbTreeData::Ray ray;
    ray.setRay(input.m_from, input.m_to);

    hkVector4 halfExtents;
    halfExtents.setAll(aabbCheckTolerance);
    halfExtents.add4(input.m_halfExtents);

    hkVector4 const & bitScaleInv = tree->m_invScale;
    hkVector4 const & bitOffsetLow = tree->m_offsetLow;

    hkVector4 earlyOut;
    earlyOut.setAll(1.0f);

    int numHits = 0;
    while (true)
    {
        hkAabbTreeData::hkAabbTreeAabb volume;
        Aabb::restoreAabb(node->m_volume, bitScaleInv, bitOffsetLow, volume);
        volume.m_max.add4(halfExtents);
        volume.m_min.sub4(halfExtents);
        typename hkAabbTree<Aabb, hkIdxType>::Node const * skipNode = tree->getSkipNode(node);

        if (volume.overlaps(ray, earlyOut))
        {
            if (!node->isLeaf())
            {
                node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(tree->getChild(node, 0), 0, true);
                continue;
            }
            if (collector)
            {
                float fraction = collector->addLeaf(node);
                earlyOut.setAll(fraction);
            }
            else if (hitArray)
            {
                *hitArray = node->template getLeafData<void *>();
                hitArray++;
                if (numHits >= hitCapacity)
                {
                    return numHits;
                }
            }
            numHits++;
        }

        node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(skipNode, 0, true);
        if (node)
        {
            continue;
        }
        break;
    }

    return numHits;
}

template<class Aabb, class hkIdxType>
int hkAabbTreeQueryUtils<Aabb, hkIdxType>::queryTreeCollision(
    hkAabbTree<Aabb, hkIdxType> const * treeA,
    hkAabbTree<Aabb, hkIdxType> const * treeB,
    hkArray<IdxPair> * pairsOut)
{
    typename hkAabbTree<Aabb, hkIdxType>::Node const * rootA = treeA->getRootNode();
    typename hkAabbTree<Aabb, hkIdxType>::Node const * rootB = treeB->getRootNode();

    if (rootA == HK_NULL || rootB == HK_NULL)
    {
        return 0;
    }

    int const defStackSize = 64;
    int maxSize = defStackSize;
    int sp = 0;
    hkInplaceArray<IdxPair, 64> stack;
    stack.setSize(defStackSize);

    stack[sp++] = IdxPair(treeA->getRootNodeIdx(), treeB->getRootNodeIdx());

    int numHits = 0;
    int numPairs = 0;

    while (sp != 0)
    {
        IdxPair pair = stack[--sp];

        if (sp > maxSize - 4)
        {
            maxSize *= 2;
            stack.setSize(maxSize);
        }

        typename hkAabbTree<Aabb, hkIdxType>::Node * nodeA = treeA->getNode(pair.m_a);
        typename hkAabbTree<Aabb, hkIdxType>::Node * nodeB = treeB->getNode(pair.m_b);

        int isLeafA = nodeA->isLeaf();
        int isLeafB = nodeB->isLeaf();

        if (nodeA == nodeB)
        {
            if (!isLeafA)
            {
                hkIdxType child0 = nodeA->getChildIdx(0);
                hkIdxType child1 = nodeA->getChildIdx(1);
                stack[sp++] = IdxPair(child0, child0);
                stack[sp++] = IdxPair(child0, child1);
                stack[sp++] = IdxPair(child1, child1);
            }
            continue;
        }

        if (nodeA->m_volume.overlaps(nodeB->m_volume))
        {
            numPairs++;
            if (isLeafA)
            {
                if (isLeafB)
                {
                    pairsOut->pushBack(pair);
                    numHits++;
                }
                else
                {
                    hkIdxType cb0 = nodeB->getChildIdx(0);
                    hkIdxType cb1 = nodeB->getChildIdx(1);
                    stack[sp++] = IdxPair(pair.m_a, cb0);
                    stack[sp++] = IdxPair(pair.m_a, cb1);
                }
            }
            else if (isLeafB)
            {
                hkIdxType childA0 = nodeA->getChildIdx(0);
                hkIdxType childA1 = nodeA->getChildIdx(1);
                stack[sp++] = IdxPair(childA0, pair.m_b);
                stack[sp++] = IdxPair(childA1, pair.m_b);
            }
            else
            {
                hkIdxType ca0 = nodeA->getChildIdx(0);
                hkIdxType ca1 = nodeA->getChildIdx(1);
                hkIdxType cb0 = nodeB->getChildIdx(0);
                hkIdxType cb1 = nodeB->getChildIdx(1);
                stack[sp++] = IdxPair(ca0, cb0);
                stack[sp++] = IdxPair(ca0, cb1);
                stack[sp++] = IdxPair(ca1, cb0);
                stack[sp++] = IdxPair(ca1, cb1);
            }
        }
    }

    return numHits;
}

template<class Aabb, class hkIdxType>
int hkAabbTreeQueryUtils<Aabb, hkIdxType>::queryTreeCollision(
    hkAabbTree<Aabb, hkIdxType> const * treeA,
    hkAabbTree<Aabb, hkIdxType> const * treeB,
    TreeTreeCollector * collector)
{
    typename hkAabbTree<Aabb, hkIdxType>::Node const * rootA = treeA->getRootNode();
    typename hkAabbTree<Aabb, hkIdxType>::Node const * rootB = treeB->getRootNode();

    if (rootA == HK_NULL || rootB == HK_NULL)
    {
        return 0;
    }

    int const defStackSize = 64;
    int maxSize = defStackSize;
    int sp = 0;
    hkInplaceArray<NodePair, 64> stack;
    stack.setSize(defStackSize);

    stack[sp++] = NodePair(const_cast<typename hkAabbTree<Aabb, hkIdxType>::Node *>(rootA), const_cast<typename hkAabbTree<Aabb, hkIdxType>::Node *>(rootB));

    int numHits = 0;
    int numPairs = 0;

    while (sp != 0)
    {
        NodePair pair = stack[--sp];

        if (sp > maxSize - 4)
        {
            maxSize *= 2;
            stack.setSize(maxSize);
        }

        int isLeafA = pair.m_a->isLeaf();
        int isLeafB = pair.m_b->isLeaf();

        if (pair.m_a == pair.m_b)
        {
            if (!isLeafA)
            {
                typename hkAabbTree<Aabb, hkIdxType>::Node * child0 = treeA->getChild(pair.m_a, 0);
                hkMath::prefetch128(child0);
                typename hkAabbTree<Aabb, hkIdxType>::Node * child1 = treeA->getChild(pair.m_a, 1);
                hkMath::prefetch128(child1);
                stack[sp++] = NodePair(child0, child0);
                stack[sp++] = NodePair(child0, child1);
                stack[sp++] = NodePair(child1, child1);
            }
            continue;
        }

        if (pair.m_a->m_volume.overlaps(pair.m_b->m_volume))
        {
            numPairs++;
            if (isLeafA)
            {
                if (isLeafB)
                {
                    if (collector->addHit(pair.m_a, pair.m_b))
                    {
                        return numHits;
                    }
                }
                else
                {
                    typename hkAabbTree<Aabb, hkIdxType>::Node * cb0 = treeB->getChild(pair.m_b, 0);
                    typename hkAabbTree<Aabb, hkIdxType>::Node * cb1 = treeB->getChild(pair.m_b, 1);
                    stack[sp++] = NodePair(pair.m_a, cb0);
                    hkMath::prefetch128(cb0);
                    stack[sp++] = NodePair(pair.m_a, cb1);
                    hkMath::prefetch128(cb1);
                }
            }
            else if (isLeafB)
            {
                typename hkAabbTree<Aabb, hkIdxType>::Node * childA0 = treeA->getChild(pair.m_a, 0);
                typename hkAabbTree<Aabb, hkIdxType>::Node * childA1 = treeA->getChild(pair.m_a, 1);
                stack[sp++] = NodePair(childA0, pair.m_b);
                hkMath::prefetch128(childA0);
                stack[sp++] = NodePair(childA1, pair.m_b);
                hkMath::prefetch128(childA1);
            }
            else
            {
                typename hkAabbTree<Aabb, hkIdxType>::Node * ca0 = treeA->getChild(pair.m_a, 0);
                hkMath::prefetch128(ca0);
                typename hkAabbTree<Aabb, hkIdxType>::Node * ca1 = treeA->getChild(pair.m_a, 1);
                hkMath::prefetch128(ca1);
                typename hkAabbTree<Aabb, hkIdxType>::Node * cb0 = treeB->getChild(pair.m_b, 0);
                hkMath::prefetch128(cb0);
                typename hkAabbTree<Aabb, hkIdxType>::Node * cb1 = treeB->getChild(pair.m_b, 1);
                hkMath::prefetch128(cb1);
                stack[sp++] = NodePair(ca0, cb0);
                stack[sp++] = NodePair(ca0, cb1);
                stack[sp++] = NodePair(ca1, cb0);
                stack[sp++] = NodePair(ca1, cb1);
            }
        }
    }

    return numHits;
}

template<class Aabb, class hkIdxType>
void hkAabbTreeQueryUtils<Aabb, hkIdxType>::queryClosestPoint(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    hkVector4 const & point,
    Collector * collector)
{
    typename hkAabbTree<Aabb, hkIdxType>::Node * root = tree->getRootNode();
    hkVector4 const & bitScaleInv = tree->m_invScale;
    hkVector4 const & bitOffsetLow = tree->m_offsetLow;

    if (root)
    {
        hkInplaceArray<typename hkAabbTree<Aabb, hkIdxType>::Node *, 128> stack;
        float minDistanceSq = HK_REAL_MAX;

        if (!root->isLeaf())
        {
            stack.pushBack(root);
            do
            {
                typename hkAabbTree<Aabb, hkIdxType>::Node * node = stack.back();
                stack.popBack();

                if (!node->isLeaf())
                {
                    hkAabb childVol0;
                    hkAabb childVol1;
                    typename hkAabbTree<Aabb, hkIdxType>::Node * c0 = tree->getChild(node, 0);
                    typename hkAabbTree<Aabb, hkIdxType>::Node * c1 = tree->getChild(node, 1);
                    Aabb::restoreAabb(c0->m_volume, bitScaleInv, bitOffsetLow, childVol0);
                    Aabb::restoreAabb(c1->m_volume, bitScaleInv, bitOffsetLow, childVol1);

                    float d0 = hkAabbUtil::distanceSquared(childVol0, point);
                    float d1 = hkAabbUtil::distanceSquared(childVol1, point);

                    int branch = (d0 < minDistanceSq ? 1 : 0) + (d1 < minDistanceSq ? 2 : 0);
                    switch (branch & 3)
                    {
                    case 0:
                        break;
                    case 1:
                        stack.pushBack(c0);
                        break;
                    case 2:
                        stack.pushBack(c1);
                        break;
                    case 3:
                        if (d0 < d1)
                        {
                            stack.pushBack(c1);
                            stack.pushBack(c0);
                        }
                        else
                        {
                            stack.pushBack(c0);
                            stack.pushBack(c1);
                        }
                        break;
                    }
                }
                else
                {
                    minDistanceSq = collector->addLeaf(node);
                    if (minDistanceSq == 0.0f)
                    {
                        break;
                    }
                }
            }
            while (stack.getSize());
        }
        else
        {
            collector->addLeaf(root);
        }
    }
}

template<class Aabb, class hkIdxType>
int hkAabbTreeQueryUtils<Aabb, hkIdxType>::queryAabbInternal(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    hkAabb const & aabb,
    Collector * collector,
    void *** hitArray,
    int hitCapacity)
{
    typename hkAabbTree<Aabb, hkIdxType>::Node const * root = tree->getRootNode();
    typename hkAabbTree<Aabb, hkIdxType>::Node const * node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(root, 0, true);
    if (!node)
    {
        return 0;
    }

    hkVector4 const & bitScaleInv = tree->m_invScale;
    hkVector4 const & bitOffsetLow = tree->m_offsetLow;

    int numHits = 0;
    int visited = 0;

    if (collector)
    {
        while (true)
        {
            hkAabbTreeData::hkAabbTreeAabb volume;
            Aabb::restoreAabb(node->m_volume, bitScaleInv, bitOffsetLow, volume);
            typename hkAabbTree<Aabb, hkIdxType>::Node const * skipNode = tree->getSkipNode(node);

            visited++;
            if (volume.overlaps(aabb))
            {
                if (!node->isLeaf())
                {
                    node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(tree->getChild(node, 0), 0, true);
                    continue;
                }
                if (collector->addLeaf(node) == 0.0f)
                {
                    break;
                }
                numHits++;
            }

            node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(skipNode, 0, true);
            if (node)
            {
                continue;
            }
            break;
        }
    }
    else if (hitArray)
    {
        while (true)
        {
            hkAabbTreeData::hkAabbTreeAabb volume;
            Aabb::restoreAabb(node->m_volume, bitScaleInv, bitOffsetLow, volume);
            typename hkAabbTree<Aabb, hkIdxType>::Node const * skipNode = tree->getSkipNode(node);

            visited++;
            if (volume.overlaps(aabb))
            {
                if (!node->isLeaf())
                {
                    node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(tree->getChild(node, 0), 0, true);
                    continue;
                }
                **hitArray = node->template getLeafData<void *>();
                (*hitArray)++;
                if (numHits >= hitCapacity)
                {
                    break;
                }
                numHits++;
            }

            node = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(skipNode, 0, true);
            if (node)
            {
                continue;
            }
            break;
        }
    }

    return numHits;
}

#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

/* ---------- explicit instantiations */

template struct hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned short>;
template struct hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>;
template struct hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned int>;
template struct hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>;
