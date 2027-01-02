/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SPHERE_SHAPE_INTERNAL
#include "havok\hkpcollide\hkpSphereShape.h"
#include "havok/hkpcollide/hkpSphereShapeInternal.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Shape\\Convex\\Sphere\\hkpSphereShape.cpp"

void hkpSphereShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpConvexShapeClass);
}

hkpSphereShape::hkpSphereShape(float radius)
    : hkpConvexShape(HK_SHAPE_SPHERE, radius)
{
}

void hkpSphereShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const
{
    supportingVertexOut.setZero4();
}

void hkpSphereShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const
{
    for (int i = numIds - 1; i >= 0; --i)
    {
        verticesOut->setZero4();
        ++verticesOut;
    }
}

void hkpSphereShape::getCentreImpl(hkVector4 & centreOut) const
{
    centreOut.setZero4();
}

void hkpSphereShape::getFirstVertex(hkVector4 & v) const
{
    v.setZero4();
}

void hkpSphereShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpSphereShape const * shape = this;
    hkVector4 radii;
    radii.setAll(tolerance + shape->m_radius);
    out.m_min.setSub4(localToWorld.getTranslation(), radii);
    out.m_max.setAdd4(localToWorld.getTranslation(), radii);
}

int hkpSphereShape::getNumCollisionSpheresImpl() const
{
    return 1;
}

hkSphere const * hkpSphereShape::getCollisionSpheresImpl(hkSphere * sphereBuffer) const
{
    hkpSphereShape const * shape = this;
    hkVector4 & vec = sphereBuffer->getPositionAndRadius();
    vec.setZero4();
    vec(3) = shape->m_radius;
    return sphereBuffer;
}

hkBool hkpSphereShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    hkpSphereShape const * obj = this;
    {
        HK_MONITOR_TIMER("TtrcSphere");
        hkBool ret = hkpSphereUtil::castRayUtil(obj->m_radius, input, results);
        HK_MONITOR_TIMER("Et");
        return ret;
    }
}

hkVector4Comparison hkpSphereShape::castRayBundleImpl(
    hkpShapeRayBundleCastInput const & input,
    hkpShapeRayBundleCastOutput & results,
    hkVector4Comparison const & mask) const
{
    hkpSphereShape const * shape = this;
#line 153
    HK_ASSERT2(0x29d49b87, mask.anyIsSet(), "Calling castRayBundle with no active rays!");
    HK_MONITOR_TIMER("TtrcSphereBundle");

    hkVector4Comparison activeMask = mask;
    {
        hkVector4 neg_b;
        hkVector4 B2;
        hkVector4 B;
        hkVector4 midPts[3];
        hkVector4 longT;
        hkVector4 maxB2;
        hkVector4 oneHundred;
        hkVector4 oneMinusOfs;

        hkVector4 radius;
        radius.setAll(shape->m_radius);
        hkVector4 radius2;
        radius2.setMul4(radius, radius);

        const __vector4 q100 = { 100.0f, 100.0f, 100.0f, 100.0f };
        oneHundred.getQuad() = q100;

        hkVector4 segZ;
        hkVector4 dx;
        hkVector4 diffY;
        dx.setSub4(input.m_to[0], input.m_from[0]);
        hkVector4 A;
        A.setMul4(dx, dx);
        B.setMul4(input.m_from[0], dx);

        diffY.setSub4(input.m_to[1], input.m_from[1]);
        A.addMul4(diffY, diffY);
        B.addMul4(input.m_from[1], diffY);

        segZ.setSub4(input.m_to[2], input.m_from[2]);
        A.addMul4(segZ, segZ);
        B.addMul4(input.m_from[2], segZ);

        maxB2.setMul4(A, radius2);
        maxB2.mul4(oneHundred);

        B2.setMul4(B, B);

        hkVector4Comparison isLong = B2.compareGreaterThan4(maxB2);

        hkVector4 zero;
        zero.setZero4();

        neg_b.select32(zero, B, isLong);
        neg_b.setNeg4(neg_b);

        B.select32(B, zero, isLong);
        B2.select32(B2, zero, isLong);

        hkVector4 invA;
        invA.setReciprocal4(A);

        longT.setMul4(neg_b, invA);

        hkVector4 one;
        static __vector4 const v1 = { 1.0f, 1.0f, 1.0f, 1.0f };
        one.getQuad() = v1;

        oneMinusOfs.setSub4(one, longT);

        hkVector4 C;
        C.setZero4();
        for (int i = 0; i < 3; ++i)
        {
            midPts[i].setMul4(input.m_from[i], oneMinusOfs);
            midPts[i].addMul4(input.m_to[i], longT);
            C.addMul4(midPts[i], midPts[i]);
        }
        C.sub4(radius2);

        hkVector4 det;
        det.setNeg4(A);
        det.mul4(C);
        det.add4(B2);

        hkVector4Comparison hasDet = det.compareGreaterThan4(zero);
        activeMask.setAnd(activeMask, hasDet);

        hkVector4 sqDet;
        sqDet.getQuad() = hkMath::quadReciprocalSquareRoot(det.getQuad());
        sqDet.mul4(det);
        sqDet.select32(zero, sqDet, hasDet);

        hkVector4 t;
        reinterpret_cast<__vector4 &>(t) = reinterpret_cast<__vector4 const &>(neg_b);
        t.sub4(B);
        t.sub4(sqDet);

        hkVector4 hitFrac;
        hitFrac.set(
            results.m_outputs[0].m_hitFraction,
            results.m_outputs[1].m_hitFraction,
            results.m_outputs[2].m_hitFraction,
            results.m_outputs[3].m_hitFraction);

        t.mul4(invA);

        hkVector4Comparison hitMask = t.compareLessThan4(hitFrac);
        hkVector4Comparison validT = t.compareGreaterThanEqual4(zero);
        activeMask.setAnd(activeMask, hitMask);
        activeMask.setAnd(activeMask, validT);

        hkVector4 invRadius;
        invRadius.setReciprocal4(radius);

        hkVector4 oneMinusT;
        oneMinusT.setSub4(one, t);

        hkVector4 normals[4];
        for (int i = 0; i < 3; ++i)
        {
            normals[i].setMul4(input.m_from[i], oneMinusT);
            normals[i].addMul4(input.m_to[i], t);
            normals[i].mul4(invRadius);
        }
        normals[3].setZero4();

        {
            __vector4 tmp0 = __vmrghw(normals[0], normals[2]);
            __vector4 tmp1 = __vmrghw(normals[1], normals[3]);
            __vector4 tmp2 = __vmrglw(normals[0], normals[2]);
            __vector4 tmp3 = __vmrglw(normals[1], normals[3]);
            normals[0] = __vmrghw(tmp0, tmp1);
            normals[1] = __vmrglw(tmp0, tmp1);
            normals[2] = __vmrghw(tmp2, tmp3);
            normals[3] = __vmrglw(tmp2, tmp3);
        }

        for (int i = 0; i < 4; ++i)
        {
            if (activeMask.anyIsSet(hkVector4Comparison::s_components[i]))
            {
                results.m_outputs[i].m_hitFraction = t(i);
                results.m_outputs[i].m_normal = normals[i];
                results.m_outputs[i].setKey(HK_INVALID_SHAPE_KEY);
            }
        }
    }
    HK_MONITOR_TIMER("Et");
    return activeMask;
}

hkBool hkpSphereUtil::castRayUtil(float radius, hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results)
{
    float radius2 = radius * radius;
    hkVector4 dir;
    dir.setSub4(input.m_to, input.m_from);
    float B = float(dir.dot3(input.m_from));
    if (B >= 0.0f)
    {
        goto returnFalse;
    }

    float const A = dir.lengthSquared3();
    float offset;
    hkVector4 midPoint;
    if (B * B > A * radius2 * 100.0f)
    {
        if (A < radius2)
        {
            goto returnFalse;
        }
        offset = -B;
        midPoint.setInterpolate4(input.m_from, input.m_to, offset / A);
        B = 0.0f;
    }
    else
    {
        offset = 0.0f;
        midPoint = input.m_from;
    }

    float const C = float(midPoint.lengthSquared3()) - radius2;
    float const det = B * B - A * C;
    if (det <= 0.0f)
    {
        goto returnFalse;
    }

    float const sqDet = hkMath::sqrt(det);
    float const t2 = -B - sqDet;
    float t = t2 + offset;
    if (t >= (A * results.m_hitFraction))
    {
        goto returnFalse;
    }
    if (t < 0.0f)
    {
        goto returnFalse;
    }

    t = t / A;
    results.m_hitFraction = t;
    results.m_normal.setInterpolate4(input.m_from, input.m_to, t);
    results.m_normal.mul4(1.0f / radius);
    results.setKey(HK_INVALID_SHAPE_KEY);
    return true;

returnFalse:
    return false;
}

int hkVector4Comparison::anyIsSet() const
{
    unsigned int condition;
    __vcmpequwR(m_mask, __vspltisw(0), &condition);
    return (~condition) & 0x80;
}

hkVector4Comparison hkVector4::compareGreaterThan4(hkVector4 const & other) const
{
    return other.compareLessThan4(*this);
}

hkVector4Comparison hkVector4::compareGreaterThanEqual4(hkVector4 const & other) const
{
    return other.compareLessThanEqual4(*this);
}

void hkpShapeRayCastOutput::setKey(unsigned int key)
{
    m_shapeKeys[m_shapeKeyIndex] = key;
}

/* ---------- private code */
