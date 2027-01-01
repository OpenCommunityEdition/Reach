/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

#include "havok\hkpcollide\hkpPlaneShape.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\HeightField\\Plane\\hkpPlaneShape.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpPlaneShape::hkpPlaneShape(hkVector4 const & direction, hkAabb const & aabb)
    : hkpHeightFieldShape(HK_SHAPE_PLANE)
{
    m_plane = direction;
    aabb.getCenter(m_aabbCenter);
    aabb.getHalfExtents(m_aabbHalfExtents);
}

hkpPlaneShape::hkpPlaneShape(hkVector4 const & direction, hkVector4 const & center, hkVector4 const & halfExtents)
    : hkpHeightFieldShape(HK_SHAPE_PLANE)
{
    m_plane = direction;
    m_plane(3) = -float(direction.dot3(center));
    m_aabbCenter = center;
    m_aabbHalfExtents = halfExtents;
}

void hkpPlaneShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkAabbUtil::calcAabb(localToWorld, m_aabbHalfExtents, m_aabbCenter, tolerance, out);
}

hkBool hkpPlaneShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    HK_MONITOR_TIMER("TtrcPlane");
    hkTimeFunctionHelper timer;
    {
        float d0 = m_plane.dot4xyz1(input.m_from);
        float d1 = m_plane.dot4xyz1(input.m_to);

        if (d0 >= 0.0f && d1 < 0.0f)
        {
            float fraction = d0 / (d0 - d1);
            hkVector4 point;
            point.setInterpolate4(input.m_from, input.m_to, fraction);
            point.sub4(m_aabbCenter);
            point.setAbs4(point);
            if (point.compareLessThanEqual4(m_aabbHalfExtents).allAreSet(hkVector4Comparison::MASK_XYZ))
            {
                results.m_hitFraction = fraction;
                results.m_normal = m_plane;
                results.setKey(0xffffffff);
                return true;
            }
        }
    }
    return false;
}

void hkpPlaneShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
#line 73
    HK_ASSERT2(0x7f1d0d08, cdBody.getShape() == this, "inconsistent cdBody, shapePointer is wrong");
    hkpShapeRayCastOutput output;
    output.m_hitFraction = collector.m_earlyOutHitFraction;
    if (castRay(input, output))
    {
        output.m_normal.setMul3(cdBody.getTransform().getRotation(), output.m_normal);
        collector.addRayHit(cdBody, output);
    }
}

void hkpPlaneShape::castSphere(hkpSphereCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    float radius = input.m_radius;
    float distFrom = m_plane.dot4xyz1(input.m_from);
    distFrom -= radius;
    float distTo = m_plane.dot4xyz1(input.m_to);
    distTo -= radius;

    if (distTo >= 0.0f)
    {
        return;
    }
    if (distFrom - distTo < input.m_maxExtraRadius)
    {
        return;
    }
    float hitFraction = (distFrom <= 0.0f) ? 0.0f : (distFrom / (distFrom - distTo));
    hkVector4 point;
    point.setInterpolate4(input.m_from, input.m_to, hitFraction);
    point.sub4(m_aabbCenter);
    point.setAbs4(point);
    if (point.compareLessThanEqual4(m_aabbHalfExtents).allAreSet(hkVector4Comparison::MASK_XYZ))
    {
        hkpShapeRayCastOutput output;
        output.m_hitFraction = hitFraction;
        output.m_normal = m_plane;
        output.setKey(0xffffffff);
        collector.addRayHit(cdBody, output);
    }
}

void hkpPlaneShape::collideSpheres(CollideSpheresInput const & input, hkVector4 * outputArray) const
{
    hkVector4 * output = outputArray;
    hkSphere const * spheres = input.m_spheres;
    for (int i = input.m_numSpheres - 1; i >= 0; --i)
    {
        *output = m_plane;
        float distance = m_plane.dot4xyz1(spheres->getPosition());
        distance -= spheres->getRadius();
        (*output)(3) = distance;
        ++output;
        ++spheres;
    }
}

void hkpPlaneShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpHeightFieldShapeClass);
}
