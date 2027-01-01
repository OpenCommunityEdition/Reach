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
}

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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABBTREEQUERYUTILS_H__

