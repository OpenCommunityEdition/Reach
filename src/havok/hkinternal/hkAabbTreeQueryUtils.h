#pragma once
#ifndef __HKAABBTREEQUERYUTILS_H__
#define __HKAABBTREEQUERYUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#ifndef HK_SOURCE_ROOT
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#endif
#include "havok/hkinternal/hkAabbTree.h"

namespace hkAabbTreeData
{
    struct CastVolumeInput
    {
        hkVector4 m_from;
        hkVector4 m_to;
        hkVector4 m_halfExtents;
    };

    struct Bundle
    {
        hkVector4 m_data[3];
    };

    struct RayBundle
    {
        RayBundle() {}
        RayBundle(Bundle const & from, Bundle const & to, hkVector4Comparison::Mask mask = hkVector4Comparison::MASK_XYZW);
        Bundle m_from;
        Bundle m_invDir;
        hkVector4Comparison::Mask m_mask;
    };
}

struct hkAabbTreeQueryUtilsData
{
    static hkVector4Comparison::Mask s_numRaysToMask[5];

    static hkAabbTreeData::RayBundle bundleRays(hkVector4 const & from0, hkVector4 const & to0,
        hkVector4 const & from1, hkVector4 const & to1,
        hkVector4 const & from2, hkVector4 const & to2,
        hkVector4 const & from3, hkVector4 const & to3,
        hkVector4Comparison::Mask mask);
};

template<class Aabb, class hkIdxType>
struct hkAabbTreeQueryUtils
{
    struct NodePair
    {
        NodePair() {}
        NodePair(typename hkAabbTree<Aabb, hkIdxType>::Node * a, typename hkAabbTree<Aabb, hkIdxType>::Node * b) { m_a = a; m_b = b; }

        typename hkAabbTree<Aabb, hkIdxType>::Node * m_a;
        typename hkAabbTree<Aabb, hkIdxType>::Node * m_b;
    };

    struct IdxPair
    {
        hkIdxType m_a;
        hkIdxType m_b;
        IdxPair() {}
        IdxPair(hkIdxType a, hkIdxType b) : m_a(a), m_b(b) {}
    };

    struct TreeTreeCollector
    {
        virtual ~TreeTreeCollector() {}
        virtual bool addHit(typename hkAabbTree<Aabb, hkIdxType>::Node * leafA, typename hkAabbTree<Aabb, hkIdxType>::Node * leafB) = 0;
    };

    struct Collector
    {
        virtual ~Collector() {}
        virtual float addLeaf(typename hkAabbTree<Aabb, hkIdxType>::Node const * leaf) = 0;
    };

    struct ClosestPointCollector : public Collector
    {
        ClosestPointCollector(hkVector4 const & point, float initDistanceSquared)
        {
            reinterpret_cast<__vector4 &>(m_point) = reinterpret_cast<__vector4 const &>(point);
            m_distanceSquared = initDistanceSquared;
        }
        virtual ~ClosestPointCollector() {}
        virtual float addLeaf(typename hkAabbTree<Aabb, hkIdxType>::Node const * leaf) = 0;

        hkVector4 m_point;
        float m_distanceSquared;
    };

    struct TreeTreeNodePairCollector : public TreeTreeCollector
    {
        TreeTreeNodePairCollector(hkArray<NodePair> * resultBuffer) : m_resultBuffer(resultBuffer) {}
        virtual ~TreeTreeNodePairCollector() {}
        virtual bool addHit(typename hkAabbTree<Aabb, hkIdxType>::Node * leafA, typename hkAabbTree<Aabb, hkIdxType>::Node * leafB) { m_resultBuffer->pushBack(NodePair(leafA, leafB)); return false; }

        hkArray<NodePair> * m_resultBuffer;
    };

    struct AllHitsCollector : public Collector
    {
        AllHitsCollector() {}
        virtual ~AllHitsCollector() {}
        virtual float addLeaf(typename hkAabbTree<Aabb, hkIdxType>::Node const * leaf) { m_hits.pushBack(leaf->template getLeafData<void const *>()); return 1.0f; }

        hkInplaceArray<void const *, 128> m_hits;
    };

    struct AllHitsNodeCollector : public Collector
    {
        AllHitsNodeCollector(hkArray<typename hkAabbTree<Aabb, hkIdxType>::Node *> * buffer) : m_hits(buffer) {}
        virtual ~AllHitsNodeCollector() {}
        virtual float addLeaf(typename hkAabbTree<Aabb, hkIdxType>::Node const * leaf) { m_hits->pushBack(const_cast<typename hkAabbTree<Aabb, hkIdxType>::Node *>(leaf)); return 1.0f; }

        hkArray<typename hkAabbTree<Aabb, hkIdxType>::Node *> * m_hits;
    };

    static int castAabb(hkAabbTree<Aabb, hkIdxType> const * tree, hkAabb const & aabb,
        hkAabbTreeData::CastVolumeInput & input, Collector * collector,
        float earlyOutHitFraction, void ** hitLeaves, int maxNumHits);

    static void castRay(hkAabbTree<Aabb, hkIdxType> const * tree, hkVector4 const & from,
        hkVector4 const & to, Collector & collector, float earlyOutHitFraction = 1.0f);

    static void castRayBundle(hkAabbTree<Aabb, hkIdxType> const * tree, typename hkAabbTree<Aabb, hkIdxType>::Node const * node,
        typename hkAabbTree<Aabb, hkIdxType>::Node const * escapeNode, hkAabbTreeData::RayBundle const & rayBundle,
        Collector * collectors[4], float earlyHitFractions[4]);

    static void castRayBundleSpu(hkAabbTree<Aabb, hkIdxType> const * tree, typename hkAabbTree<Aabb, hkIdxType>::Node const * node,
        typename hkAabbTree<Aabb, hkIdxType>::Node const * escapeNode, hkAabbTreeData::RayBundle const & rayBundle,
        Collector * collectors[4], float earlyHitFractions[4]);

    static int queryAabb(hkAabbTree<Aabb, hkIdxType> const * tree, hkAabb const & aabb, Collector * collector);

    static int queryAabb(hkAabbTree<Aabb, hkIdxType> const * tree, hkAabb const & aabb, void *** hitArray, int hitCapacity);

    static int queryTreeCollision(hkAabbTree<Aabb, hkIdxType> const * treeA, hkAabbTree<Aabb, hkIdxType> const * treeB, TreeTreeCollector * collector);

    static int queryTreeCollision(hkAabbTree<Aabb, hkIdxType> const * treeA, hkAabbTree<Aabb, hkIdxType> const * treeB, hkArray<IdxPair> * pairsOut);

    static void queryClosestPoint(hkAabbTree<Aabb, hkIdxType> const * tree, hkVector4 const & point, Collector * collector);

private:
    static int queryAabbInternal(hkAabbTree<Aabb, hkIdxType> const * tree, hkAabb const & aabb,
        Collector * collector, void *** hitArray, int hitCapacity);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABBTREEQUERYUTILS_H__


