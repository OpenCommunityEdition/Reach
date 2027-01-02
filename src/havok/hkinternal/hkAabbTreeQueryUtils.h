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
    struct Collector
    {
        virtual ~Collector() {}
        virtual float addLeaf(typename hkAabbTree<Aabb, hkIdxType>::Node const * leaf) = 0;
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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABBTREEQUERYUTILS_H__


