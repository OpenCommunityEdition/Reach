#pragma once
#ifndef __HKGEOMETRYPROCESSINGINTERNAL_H__
#define __HKGEOMETRYPROCESSINGINTERNAL_H__

#ifdef HK_GEOMETRY_PROCESSING_INTERNAL

#include "havok/hkbase/hkNew.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkinternal/hkAabbTree.h"
#include "havok/hkinternal/hkAabbTreeQueryUtils.h"
#include "havok/hkinternal/hkgpMesh.h"
#include "havok/hkinternal/hkGeometryProcessing.h"

#define HK_REAL_EPSILON 1.1920928955078125e-07f
#define HK_REAL_MAX 3.402820018375656e+38f

class hkPseudoRandomGenerator
{
public:
    hkPseudoRandomGenerator(int seed);
    void getRandomVector01(hkVector4 & vecOut);

private:
    hkUint32 m_seed;
    hkUint32 m_current;
};

struct hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy
        : public hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::ClosestPointCollector
    {
        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(NearestFeaturePolicy));
            }
        }

        NearestFeaturePolicy(hkVector4 const & point, float maxDistanceSquared)
            : hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::ClosestPointCollector(point, maxDistanceSquared)
            , m_leaf(0)
        {
        }

        virtual float addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf)
        {
            hkVector4 center;
            leaf->m_volume.getCenter(center);
            float distanceSquared = m_point.distanceToSquared3(center);
            if (distanceSquared < m_distanceSquared)
            {
                m_distanceSquared = distanceSquared;
                m_leaf = leaf;
            }
            return 1.0f;
        }

        hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * m_leaf;
    };

    static bool generateRandomDistribution(hkgpMesh const & mesh, int numPoints, hkArray<hkVector4> & points, hkPseudoRandomGenerator & prng);
};

#endif // HK_GEOMETRY_PROCESSING_INTERNAL

#endif // __HKGEOMETRYPROCESSINGINTERNAL_H__
