/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpMultiSphereShape.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Deprecated\\MultiSphere\\hkpMultiSphereShape.cpp"

/* ---------- definitions */

/* ---------- prototypes */

int castRayInternal(hkpShapeRayCastInput const & input, hkVector4 const * spheres, int numSpheres, float * hitFractions, int * hitIndices);
int getBestHit(hkVector4 const * spheres, int numSpheres, float * hitFractions, int * hitIndices, int numHits, hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output);

/* ---------- globals */

/* ---------- public code */

hkpMultiSphereShape::hkpMultiSphereShape(hkVector4 const * spheres, int numSpheres)
    : hkpSphereRepShape(HK_SHAPE_MULTI_SPHERE)
{
#line 21
    HK_WARN(0x758787be, "Use of hkpMultiSphereShape is deprecated. Please use another shape.");
#line 28
    HK_ASSERT2(0x6d7430b4, numSpheres <= hkpMultiSphereShape::MAX_SPHERES, "the hkpMultiSphereShape does not support so many spheres");
    for (int i = 0; i < numSpheres; ++i)
    {
        m_spheres[i] = spheres[i];
    }
    m_numSpheres = numSpheres;
}

void hkpMultiSphereShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
#line 39
    HK_WARN_ONCE(0x758787be, "Use of hkpMultiSphereShape is deprecated. Please use another shape.");
    hkVector4 worldSpheres[MAX_SPHERES];
    hkVector4Util::transformPoints(localToWorld, m_spheres, getNumSpheres(), worldSpheres);

    hkVector4 vecMin;
    vecMin.setAll3(3.40282e+38f);
    hkVector4 vecMax;
    vecMax.setAll3(-3.40282e+38f);

    for (int i = 0; i < m_numSpheres; ++i)
    {
        hkVector4 r;
        r.setBroadcast3clobberW(m_spheres[i], 3);
        hkVector4 smin;
        smin.setSub4(worldSpheres[i], r);
        hkVector4 smax;
        smax.setAdd4(worldSpheres[i], r);
        vecMin.setMin4(vecMin, smin);
        vecMax.setMax4(vecMax, smax);
    }

    hkVector4 expansion;
    expansion.setAll3(tolerance);
    out.m_min.setSub4(vecMin, expansion);
    out.m_max.setAdd4(vecMax, expansion);
}

int hkpMultiSphereShape::getNumCollisionSpheresImpl() const
{
    return getNumSpheres();
}

hkSphere const * hkpMultiSphereShape::getCollisionSpheresImpl(hkSphere * sphereBuffer) const
{
    for (int i = 0; i < getNumSpheres(); ++i)
    {
        sphereBuffer[i] = reinterpret_cast<hkSphere const &>(m_spheres[i]);
    }
    return sphereBuffer;
}

hkBool hkpMultiSphereShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    float fractions[MAX_SPHERES];
    int indices[MAX_SPHERES];
    int numHits = castRayInternal(input, m_spheres, m_numSpheres, fractions, indices);
    return getBestHit(m_spheres, m_numSpheres, fractions, indices, numHits, input, output) != -1;
}

int castRayInternal(hkpShapeRayCastInput const & input, hkVector4 const * spheres, int numSpheres, float * hitFractions, int * hitIndices)
{
    HK_MONITOR_TIMER("TtrcMultiSpher");
    int numHits = 0;
    for (int i = 0; i < numSpheres; ++i)
    {
        float rSq = spheres[i](3) * spheres[i](3);
        hkVector4 localTo;
        reinterpret_cast<__vector4 &>(localTo) = reinterpret_cast<__vector4 const &>(input.m_to);
        localTo.sub4(spheres[i]);
        hkVector4 localFrom;
        reinterpret_cast<__vector4 &>(localFrom) = reinterpret_cast<__vector4 const &>(input.m_from);
        localFrom.sub4(spheres[i]);
        hkVector4 dir;
        dir.setSub4(localTo, localFrom);

        float coeffC = static_cast<float>(localFrom.lengthSquared3()) - rSq;
        float coeffB = 2.0f * static_cast<float>(dir.dot3(localFrom));
        if (coeffB >= 0.0f)
        {
            continue;
        }
        float dirLen2 = dir.lengthSquared3();
        float disc = coeffB * coeffB - 4.0f * dirLen2 * coeffC;
        if (disc <= 0.0f)
        {
            continue;
        }
        float sqrtD = hkMath::sqrt(disc);
        float t = -coeffB - sqrtD;
        t *= 0.5f;
        if (t >= dirLen2)
        {
            continue;
        }
        if (t < 0.0f)
        {
            continue;
        }
        t /= dirLen2;
        hitFractions[numHits] = t;
        hitIndices[numHits] = i;
        ++numHits;
    }
    HK_MONITOR_TIMER("Et");
    return numHits;
}

int getBestHit(hkVector4 const * spheres, int numSpheres, float * hitFractions, int * hitIndices, int numHits, hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output)
{
    float bestFraction = output.m_hitFraction;
    int bestHitIndex = -1;
    for (int i = 0; i < numHits; ++i)
    {
        if (hitFractions[i] < bestFraction)
        {
            bestFraction = hitFractions[i];
            bestHitIndex = i;
        }
    }
    if (bestHitIndex != -1)
    {
        output.setKey(0xffffffffu);
        int sphereIndex = hitIndices[bestHitIndex];
        output.m_hitFraction = bestFraction;
        hkVector4 localTo;
        localTo.setSub4(input.m_to, spheres[sphereIndex]);
        hkVector4 localFrom;
        localFrom.setSub4(input.m_from, spheres[sphereIndex]);
        output.m_normal.setInterpolate4(localFrom, localTo, bestFraction);
        output.m_normal.mul4(1.0f / spheres[sphereIndex](3));
        output.m_extraInfo = sphereIndex;
        return bestHitIndex;
    }
    return -1;
}

void hkpMultiSphereShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
#line 203
    HK_ASSERT2(0x4033ce56, cdBody.getShape() == this, "inconsistent cdBody, shapePointer is wrong");
    float fractions[MAX_SPHERES];
    int indices[MAX_SPHERES];
    int numHits = castRayInternal(input, m_spheres, m_numSpheres, fractions, indices);
    hkpShapeRayCastOutput results;
    while (numHits != 0)
    {
        results.reset();
        int bestHitIndex = getBestHit(m_spheres, m_numSpheres, fractions, indices, numHits, input, results);
        results.m_normal._setMul3(cdBody.getTransform().getRotation(), results.m_normal);
        collector.addRayHit(cdBody, results);
        --numHits;
        fractions[bestHitIndex] = fractions[numHits];
        indices[bestHitIndex] = indices[numHits];
    }
}

void hkpMultiSphereShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpShapeClass);
}

/* ---------- private code */

/* ---------- reverse engineering */
