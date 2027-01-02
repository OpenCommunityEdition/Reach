/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_CAPSULE_SHAPE_INTERNAL

#include "havok/hkpcollide/hkpCapsuleShape.h"
#include "havok/hkpcollide/hkpCapsuleShapeInternal.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkLineSegmentUtil.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

typedef float hkReal;

#define __FILE_HAVOK__ ".\\Shape\\Convex\\Capsule\\hkpCapsuleShape.cpp"

hkpCapsuleShape::hkpCapsuleShape(hkVector4 const & vertexA, hkVector4 const & vertexB, float radius)
    : hkpConvexShape(HK_SHAPE_CAPSULE, radius)
{
    m_vertexA = vertexA;
    m_vertexB = vertexB;
    m_vertexA(3) = radius;
    m_vertexB(3) = radius;

    hkVector4 diff;
    diff.setSub4(vertexB, vertexA);
#line 31
    HK_ASSERT2(0x0f010345, hkReal(diff.length3()) != 0.0f, "You are not allowed to create a capsule with identical vertices");
}

void hkpCapsuleShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const
{
    hkpCapsuleShape const * cs = this;
    hkVector4 diff;
    diff.setSub4(cs->m_vertexB, cs->m_vertexA);
    float d = diff.dot3(direction);
    int idx;
    if (d < 0.0f)
    {
        static_cast<hkVector4 &>(supportingVertexOut) = cs->m_vertexA;
        idx = 0;
    }
    else
    {
        static_cast<hkVector4 &>(supportingVertexOut) = cs->m_vertexB;
        idx = 16;
    }
    supportingVertexOut.setInt24W(idx);
}

void hkpCapsuleShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const
{
    hkpCapsuleShape const * obj = this;
    for (int i = numIds - 1; i >= 0; --i)
    {
        int id = ids[0];
        *static_cast<hkVector4 *>(verticesOut) = *hkAddByteOffsetConst(obj->getVertices(), id);
        verticesOut->setInt24W(id);
        ++verticesOut;
        ++ids;
    }
}

void hkpCapsuleShape::getCentreImpl(hkVector4 & centreOut) const
{
    hkpCapsuleShape const * obj = this;
    centreOut.setAdd4(obj->m_vertexA, obj->m_vertexB);
    hkSimdReal half(0.5f);
    centreOut.mul4(half);
}

void hkpCapsuleShape::getFirstVertex(hkVector4 & v) const
{
    v = getVertex(1);
}

int hkpCapsuleShape::getNumCollisionSpheresImpl() const
{
    return 2;
}

hkSphere const * hkpCapsuleShape::getCollisionSpheresImpl(hkSphere * sphereBuffer) const
{
    hkpCapsuleShape const * obj = this;
    sphereBuffer[0].setPositionAndRadius(obj->m_vertexA);
    sphereBuffer[1].setPositionAndRadius(obj->m_vertexB);
    return sphereBuffer;
}

void hkpCapsuleShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpCapsuleShape const * cs = this;
    hkVector4 exp;
    exp.setAll3(tolerance + cs->m_radius);
    hkVector4 transVertices[2];
    hkVector4Util::transformPoints(localToWorld, cs->getVertices(), 2, transVertices);
    out.m_min.setMin4(transVertices[0], transVertices[1]);
    out.m_min.sub4(exp);
    out.m_max.setMax4(transVertices[0], transVertices[1]);
    out.m_max.add4(exp);
}

void hkpCapsuleShape::closestInfLineSegInfLineSeg(hkVector4 const & A, hkVector4 const & dA, hkVector4 const & B, hkVector4 const & dB,
    float & distSquared, float & t, float & u, hkVector4 & p, hkVector4 & q)
{
    hkLineSegmentUtil::ClosestPointInfLineInfLineResult result;
    hkLineSegmentUtil::closestPointInfLineInfLine(A, dA, B, dB, result);
    p = result.m_closestPointA;
    q = result.m_closestPointB;
    t = result.m_t;
    u = result.m_u;
    distSquared = result.m_distanceSquared;
}

void hkpCapsuleShape::closestPointLineSeg(hkVector4 const & A, hkVector4 const & B, hkVector4 const & B2, hkVector4 & pt)
{
    hkVector4 toA;
    toA.setSub4(B, A);
    hkVector4 bMinusA;
    bMinusA.setSub4(B2, B);
    float dot = bMinusA.dot3(toA);
    float D2 = bMinusA.dot3(bMinusA);
#line 178
    HK_ASSERT2(0x58206027, D2 != 0.0f, "Length of segment B is zero");
    float scale = -dot;
    if (scale <= 0.0f)
    {
        pt = B;
        return;
    }
    else if (scale >= D2)
    {
        pt = B2;
        return;
    }
    else
    {
        scale /= D2;
        pt.setAddMul4(B, bMinusA, scale);
    }
}

hkBool hkpCapsuleShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    HK_MONITOR_TIMER("TtrcCapsule");
    hkTimeFunctionHelper timer;
    hkpCapsuleShape const * cs = this;
    {
        hkVector4 closest;
        closestPointLineSeg(input.m_from, cs->getVertex(0), cs->getVertex(1), closest);
        hkVector4 fromToClosest;
        fromToClosest.setSub4(input.m_from, closest);
        float dist2 = fromToClosest.lengthSquared3();
        if (dist2 < cs->m_radius * cs->m_radius)
        {
            goto miss;
        }

        float bestD2 = 3.402820018375656e+38f;
        hkVector4 dRayTmp;
        dRayTmp.setSub4(input.m_to, input.m_from);
        hkVector4 dc;
        dc.setSub4(cs->getVertex(1), cs->getVertex(0));
        float tMin;
        float fracHit;
        hkVector4 lineB;
        hkVector4 closestB;
        closestInfLineSegInfLineSeg(input.m_from, dRayTmp, cs->getVertex(0), dc, bestD2, tMin, fracHit, lineB, closestB);
        if (bestD2 > cs->m_radius * cs->m_radius)
        {
            goto miss;
        }

        hkVector4 capNormal;
        capNormal = dc;
        float segLen2 = capNormal.lengthSquared3();
        float lenAxis;
        if (segLen2 > 1.1920928955078125e-07f)
        {
            lenAxis = capNormal.normalizeWithLength3();
        }
        else
        {
            lenAxis = 0.0f;
            capNormal.setZero4();
        }

        hkVector4 perp;
        reinterpret_cast<__vector4 &>(perp) = reinterpret_cast<__vector4 const &>(dRayTmp);
        hkSimdReal dDot = perp.dot3(capNormal);
        hkVector4 dRayPerp;
        dRayPerp.setAddMul4(perp, capNormal, -dDot);
        float orthoLenSq = dRayPerp.lengthSquared3();
        float time;
        if (orthoLenSq != 0.0f)
        {
            float dt = hkMath::sqrt((cs->m_radius * cs->m_radius - bestD2) / orthoLenSq);
            time = tMin - dt;
        }
        else
        {
            time = -1.0f;
        }

        if (time >= results.m_hitFraction)
        {
            goto miss;
        }

        float startDot = cs->getVertex(0).dot3(capNormal);
        hkVector4 hitCoordZ;
        hitCoordZ.setInterpolate4(input.m_from, input.m_to, time);
        float valDot = hitCoordZ.dot3(capNormal);
        float hProj = valDot - startDot;
        if (time >= 0.0f && hProj > 0.0f && hProj < lenAxis)
        {
            hkVector4 axisPt;
            axisPt.setInterpolate4(cs->getVertex(0), cs->getVertex(1), hProj / lenAxis);
            hkVector4 norm;
            norm.setSub4(hitCoordZ, axisPt);
            norm.normalize3();
            results.m_normal = norm;
            results.m_hitFraction = time;
            results.m_extraInfo = HIT_BODY;
            results.setKey(HK_INVALID_SHAPE_KEY);
            return true;
        }

        {
            float startDotF = input.m_from.dot3(capNormal);
            float fProj = startDotF - startDot;
            hkVector4 projPt;
            projPt.setInterpolate4(cs->getVertex(0), cs->getVertex(1), fProj / lenAxis);
            hkVector4 fToAxis;
            fToAxis.setSub4(input.m_from, projPt);
            if (time < 0.0f && fToAxis.lengthSquared3() > cs->m_radius * cs->m_radius)
            {
                goto miss;
            }

            hkpShapeRayCastInput subInput;
            int endIdx = (hProj <= 0.0f) ? 0 : 1;
            subInput.m_from.setSub4(input.m_from, cs->getVertex(endIdx));
            subInput.m_to.setSub4(input.m_to, cs->getVertex(endIdx));
            if (hkpSphereUtil::castRayUtil(cs->m_radius, subInput, results))
            {
                results.m_extraInfo = endIdx;
                return true;
            }
            return false;
        }
    }
miss:
    return false;
}

void hkpCapsuleShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpConvexShapeClass);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Vector/hkVector4Util.inl"

void hkVector4Util::transformPoints(hkTransform const & t, hkVector4 const * vectorsIn, int numVectors, hkVector4 * vectorsOut)
{
#line 184
    HK_ASSERT2(0xf0237abd, numVectors > 0, "At least one element required");
    hkVector4Util::checkRegisters(0xf0000000);
    hkTransform localTransform(t);
    int i = numVectors - 1;
    do
    {
        vectorsOut[i]._setTransformedPos(localTransform, vectorsIn[i]);
    } while (--i >= 0);
}

hkSimdReal hkVector4::normalizeWithLength3()
{
    __vector4 l2 = __vmsum3fp(reinterpret_cast<__vector4 const &>(*this), reinterpret_cast<__vector4 const &>(*this));
    __vector4 inv = lengthInverse3().getQuad();
    inv = __vspltw(inv, 0);
    reinterpret_cast<__vector4 &>(*this) = __vmulfp(reinterpret_cast<__vector4 const &>(*this), inv);
    hkSimdReal length;
    length.getQuad() = __vmulfp(inv, l2);
    return length;
}

void hkSphere::setPositionAndRadius(hkVector4 const & value)
{
    m_pos = value;
}

/* ---------- private code */

/* ---------- reverse engineering */
