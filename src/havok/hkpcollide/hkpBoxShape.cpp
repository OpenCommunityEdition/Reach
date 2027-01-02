/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpBoxShape.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpConvexShapeClass.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Convex\\Box\\hkpBoxShape.cpp"

__declspec(align(16)) static hkUint32 const g_boxVertices[8][4] =
{
    { 0x3f800000u, 0x3f800000u, 0x3f800000u, 0x3f800000u },
    { 0x3f800000u, 0x3f800000u, 0xbf800000u, 0x3f800000u },
    { 0x3f800000u, 0xbf800000u, 0x3f800000u, 0x3f800000u },
    { 0x3f800000u, 0xbf800000u, 0xbf800000u, 0x3f800000u },
    { 0xbf800000u, 0x3f800000u, 0x3f800000u, 0x3f800000u },
    { 0xbf800000u, 0x3f800000u, 0xbf800000u, 0x3f800000u },
    { 0xbf800000u, 0xbf800000u, 0x3f800000u, 0x3f800000u },
    { 0xbf800000u, 0xbf800000u, 0xbf800000u, 0x3f800000u }
};

/* ---------- definitions */

/* ---------- prototypes */

hkBool isPositive(hkVector4 const & v);

/* ---------- globals */

/* ---------- public code */

inline hkVector4Comparison hkVector4::compareLessThanZero4() const
{
    hkVector4Comparison result;
    result.m_mask = __vcmpgtfp(__vspltisw(0), reinterpret_cast<__vector4 const &>(m_quad));
    return result;
}

hkBool isPositive(hkVector4 const & v)
{
    return hkBool(v(0) > 0.0f && v(1) > 0.0f && v(2) > 0.0f);
}

hkpBoxShape::hkpBoxShape(hkVector4 const & halfExtents, float radius)
    : hkpConvexShape(HK_SHAPE_BOX, radius)
{
    reinterpret_cast<__vector4 &>(m_halfExtents) = reinterpret_cast<__vector4 const &>(halfExtents);
    m_halfExtents(3) = (m_halfExtents(0) < m_halfExtents(1)) ? m_halfExtents(0) : m_halfExtents(1);
    m_halfExtents(3) = (m_halfExtents(2) < m_halfExtents(3)) ? m_halfExtents(2) : m_halfExtents(3);
#line 37
    HK_ASSERT2(0x1cda850c, isPositive(m_halfExtents), "hkpBoxShape passed a NONPOSITIVE-valued extent");
}

hkpBoxShape::~hkpBoxShape()
{
}

void hkpBoxShape::setHalfExtents(hkVector4 const & halfExtents)
{
#line 46
    HK_ASSERT2(0x5e756678, isPositive(halfExtents), "hkpBoxShape passed a NONPOSITIVE-valued extent");
    m_halfExtents = halfExtents;
    m_halfExtents(3) = (m_halfExtents(0) < m_halfExtents(1)) ? m_halfExtents(0) : m_halfExtents(1);
    m_halfExtents(3) = (m_halfExtents(2) < m_halfExtents(3)) ? m_halfExtents(2) : m_halfExtents(3);
}

void hkpBoxShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpConvexShapeClass);
}

void hkpBoxShape::getFirstVertex(hkVector4 & v) const
{
    v = m_halfExtents;
}

void hkpBoxShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpBoxShape const * box = this;
    hkAabbUtil::calcAabb(localToWorld, box->m_halfExtents, tolerance + box->m_radius, out);
}

void hkpBoxShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const
{
    hkpBoxShape const * thisBox = this;
    hkVector4 support;
    reinterpret_cast<__vector4 &>(support) = reinterpret_cast<__vector4 const &>(thisBox->m_halfExtents);
    hkVector4Util::mulSigns4(support, direction);
    int vertexId = support.compareLessThanZero4().getMask(hkVector4Comparison::MASK_XYZ);
    support.setInt24W(vertexId);
    static_cast<hkVector4 &>(supportingVertexOut) = support;
}

void hkpBoxShape::getCentreImpl(hkVector4 & centreOut) const
{
    centreOut.setZero4();
}

void hkpBoxShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const
{
    hkpBoxShape const * box = this;
    for (int i = numIds - 1; i >= 0; --i)
    {
        int id = *ids;
        verticesOut->setMul4(box->m_halfExtents, *hkAddByteOffsetConst(reinterpret_cast<hkVector4 const *>(g_boxVertices), (hkVector4Comparison::MASK_XYZ == 7) ? (id << 4) : (id << 3)));
        verticesOut->setInt24W(id);
        ++verticesOut;
        ++ids;
    }
}

int hkpBoxShape::getNumCollisionSpheresImpl() const
{
    return 8;
}

hkSphere const * hkpBoxShape::getCollisionSpheresImpl(hkSphere * sphereBuffer) const
{
    hkpBoxShape const * box = this;
    hkSphere * s = sphereBuffer;
    hkVector4 ext;
    reinterpret_cast<__vector4 &>(ext) = reinterpret_cast<__vector4 const &>(box->m_halfExtents);
    ext(3) = box->m_radius;
    hkVector4 const * verts = reinterpret_cast<hkVector4 const *>(g_boxVertices);
    for (int i = 3; i >= 0; --i)
    {
        hkVector4 v0;
        hkVector4 v1;
        v0.setMul4(ext, verts[0]);
        v1.setMul4(ext, verts[1]);
        s[0].setPositionAndRadius(v0);
        s[1].setPositionAndRadius(v1);
        s += 2;
        verts += 2;
    }
    return sphereBuffer;
}

hkBool hkpBoxShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    hkpBoxShape const * shape = this;
    HK_MONITOR_TIMER("TtrcBox");

    hkVector4 radius;
    radius.setAll(shape->m_radius);
    hkVector4 max;
    max.setAdd4(shape->m_halfExtents, radius);
    hkVector4 min;
    min.setNeg4(max);

    int fromOutPos = max.compareLessThanEqual4(input.m_from).getMask(hkVector4Comparison::MASK_XYZ);
    int fromOutsideNeg = input.m_from.compareLessThanEqual4(min).getMask(hkVector4Comparison::MASK_XYZ);
    int toPos = max.compareLessThanEqual4(input.m_to).getMask(hkVector4Comparison::MASK_XYZ);
    int toOutsideNeg = input.m_to.compareLessThanEqual4(min).getMask(hkVector4Comparison::MASK_XYZ);

    if ((fromOutPos & toPos) == 0 && (fromOutsideNeg & toOutsideNeg) == 0 && (fromOutPos | fromOutsideNeg) != 0)
    {
        hkVector4Comparison::Mask bits[3] =
        {
            hkVector4Comparison::MASK_X,
            hkVector4Comparison::MASK_Y,
            hkVector4Comparison::MASK_Z
        };
        hkVector4Comparison::Mask axisMask;
        int testMask = fromOutPos | toPos;
        int inMask = fromOutPos;
        float tmin = 0.0f;
        float tmax = results.m_hitFraction;
        hkVector4 normal;
        float sign = 1.0f;
        for (int j = 1; j >= 0; sign = -1.0f, --j)
        {
            for (int i = 2; i >= 0; --i)
            {
                axisMask = bits[i];
                if (testMask & axisMask)
                {
                    float a = min(i);
                    float d0 = sign * input.m_from(i) + a;
                    float p = sign * input.m_to(i) + a;
                    float lambda = d0 / (d0 - p);
                    if (inMask & axisMask)
                    {
                        if (lambda >= tmin)
                        {
                            tmin = lambda;
                            normal.setZero4();
                            normal(i) = sign;
                        }
                    }
                    else
                    {
                        tmax = hkMath::min2(tmax, lambda);
                    }
                    if (tmax < tmin)
                    {
                        HK_MONITOR_TIMER("Et");
                        return false;
                    }
                }
            }
            testMask = fromOutsideNeg | toOutsideNeg;
            inMask = fromOutsideNeg;
        }
        results.m_normal = normal;
        results.m_hitFraction = tmin;
        results.setKey(0xffffffffu);
        HK_MONITOR_TIMER("Et");
        return true;
    }

    HK_MONITOR_TIMER("Et");
    return false;
}

void hkAabbUtil::calcAabb(hkTransform const & localToWorld, hkVector4 const & halfExtents, float extraRadius, hkAabb & aabbOut)
{
    hkVector4 he0;
    he0.setBroadcast3clobberW(halfExtents, 0);
    hkVector4 he1;
    he1.setBroadcast3clobberW(halfExtents, 1);
    hkVector4 he2;
    he2.setBroadcast3clobberW(halfExtents, 2);

    hkVector4 transformedX;
    transformedX.setMul4(he0, localToWorld.getRotation().getColumn(0));
    hkVector4 transformedY;
    transformedY.setMul4(he1, localToWorld.getRotation().getColumn(1));
    hkVector4 transformedZ;
    transformedZ.setMul4(he2, localToWorld.getRotation().getColumn(2));

    transformedX.setAbs4(transformedX);
    transformedY.setAbs4(transformedY);
    transformedZ.setAbs4(transformedZ);

    hkVector4 max;
    reinterpret_cast<__vector4 &>(max) = reinterpret_cast<__vector4 const &>(aabbOut.m_max);
    hkVector4 min;
    reinterpret_cast<__vector4 &>(min) = reinterpret_cast<__vector4 const &>(aabbOut.m_min);

    hkVector4 extra;
    extra.setAll3(extraRadius);
    transformedZ.add4(extra);
    max.setAdd4(transformedX, transformedY);
    max.add4(transformedZ);
    min.setNeg4(max);
    max.add4(localToWorld.getTranslation());
    min.add4(localToWorld.getTranslation());

    aabbOut.m_max = max;
    aabbOut.m_min = min;
}

/* ---------- private code */

/* ---------- reverse engineering */
