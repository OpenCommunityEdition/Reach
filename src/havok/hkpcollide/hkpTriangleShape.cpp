/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_HKPTRIANGLESHAPE_INTERNAL
#include "havok\hkpcollide\hkpTriangleShape.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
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
#include "havok/hkpcollide/hkpTriangleShapeInternal.h"
#include "havok/hkpinternal/hkpMoppRayBundleVirtualMachine.h"

extern __vector4 const hkQuadReal1111;

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Convex\\Triangle\\hkpTriangleShape.cpp"

/* ---------- definitions */

/* ---------- prototypes */

int getSingleEdgeBitcode(unsigned short weldingInfo, int edgeIndex);
void calcAntiClockwiseTriangleNormal(hkVector4 const & v0, hkVector4 const & v1, hkVector4 const & v2, hkVector4 & normalOut);
void diffCrossDiffDotNormal(hkVector4 const & a, hkVector4 const & b, hkVector4 const * c, hkVector4 const & normal, hkVector4 & result);

/* ---------- globals */

static hkPadSpu<int> mod3Table[6] = { 0, 1, 2, 0, 1, 2 };
static float extrusionScale[6] = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f };
static float weldingSign[5] = { 1.0f, 0.0f, 0.0f, 0.0f, -1.0f };

/* ---------- public code */

template<typename T>
inline hkPadSpu<T>::hkPadSpu(T value)
    : m_value(value)
{
}

inline hkVector4 const * hkpTriangleShape::getVertices() const
{
    return &m_vertexA;
}

inline hkBool hkMath::equal(float x, float y, float tolerance)
{
    return hkMath::fabs(x - y) < tolerance;
}

inline void hkVector4Comparison::setOr(hkVector4Comparison const & a, hkVector4Comparison const & b)
{
    m_mask = __vor(a.m_mask, b.m_mask);
}

inline void hkVector4Comparison::setNot(hkVector4Comparison const & a)
{
    m_mask = __vnor(a.m_mask, a.m_mask);
}

inline hkpWeldingUtility::SectorType hkpWeldingUtility::getSector(hkVector4 const & triangleNormal, hkVector4 const & collisionNormal, int edgeBitcode)
{
    float cosAngle = triangleNormal.dot3(collisionNormal);

    if (cosAngle >= m_sinCosTable[edgeBitcode].m_values[0])
    {
        return hkpWeldingUtility::ACCEPT_0;
    }
    else if (cosAngle >= m_sinCosTable[edgeBitcode].m_values[2])
    {
        return hkpWeldingUtility::SNAP_0;
    }
    else if (cosAngle >= m_sinCosTable[edgeBitcode].m_values[3])
    {
        return hkpWeldingUtility::REJECT;
    }
    else if (cosAngle >= m_sinCosTable[edgeBitcode].m_values[4])
    {
        return hkpWeldingUtility::SNAP_1;
    }

    return hkpWeldingUtility::ACCEPT_1;
}

inline hkBool hkpWeldingUtility::shouldSnapOneSided(hkpWeldingUtility::WeldingType weldingType, hkVector4 const & triangleNormal, hkVector4 const & collisionNormal, int edgeBitcode)
{
    float cosAngle = triangleNormal.dot3(collisionNormal);
    float * sinCosTableEntry = &m_sinCosTable[edgeBitcode].m_values[0];
    return (weldingType == hkpWeldingUtility::WELDING_TYPE_ANTICLOCKWISE) ? cosAngle < sinCosTableEntry[weldingType] : cosAngle > sinCosTableEntry[weldingType];
}

inline void hkpWeldingUtility::snapCollisionNormal(hkVector4 const & triangleNormal, hkVector4 const & edge, int edgeBitcode, SectorType sector, hkVector4 & collisionNormalInOut)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Util/Welding/hkpWeldingUtility.inl"
#line 68
    HK_ASSERT(0xf02345ef, sector == SNAP_0 || sector == SNAP_1);

    hkVector4 snapVector;
    calcSnapVector(triangleNormal, edge, edgeBitcode, sector, snapVector);

    hkSimdReal dot0 = snapVector.dot3(collisionNormalInOut);
    hkSimdReal dot1 = edge.dot3(collisionNormalInOut);

    {
        hkVector4 hVec0;
        hVec0.setMul4(dot0, snapVector);
        hkVector4 hVec1;
        hVec1.setMul4(dot1, edge);
        collisionNormalInOut.setAdd4(hVec0, hVec1);
        collisionNormalInOut.normalize3();
    }

#line 92
    HK_ASSERT2(0xf0f3eaad, hkMath::equal( collisionNormalInOut.lengthSquared3(), 1.0f, 0.01f), "CollisionNormal is not normalized");
#pragma pop_macro("__FILE_HAVOK__")
}

void hkpTriangleShape::getFirstVertex(hkVector4 & v) const
{
    v = getVertex(0);
}

void hkpTriangleShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpConvexShapeClass);
}

void hkpTriangleShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const
{
    hkpTriangleShape const * thisObj = this;
    hkVector4 const * pV = thisObj->getVertices();
    hkVector4 dot;
    dot._setRotatedInverseDir(*reinterpret_cast<hkRotation const *>(pV), direction);

    float dVal;
    int maxIdx;
    if (dot(2) > dot(1))
    {
        maxIdx = 2;
        dVal = dot(2);
    }
    else
    {
        maxIdx = 1;
        dVal = dot(1);
    }
    maxIdx = (dot(0) > dVal) ? 0 : maxIdx;

    static_cast<hkVector4 &>(supportingVertexOut) = *hkAddByteOffsetConst(thisObj->getVertices(), maxIdx << 4);
    if (direction.dot3(thisObj->m_extrusion) > 0.0f)
    {
        maxIdx += 3;
        supportingVertexOut.add4(thisObj->m_extrusion);
    }
    supportingVertexOut.setInt24W(maxIdx);
}

void hkpTriangleShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const
{
    hkpTriangleShape const * thisObj = this;
    for (int i = numIds - 1; i >= 0; --i)
    {
        static_cast<hkVector4 &>(*verticesOut) = *hkAddByteOffsetConst(thisObj->getVertices(), static_cast<int>(mod3Table[*ids]) << 4);
        verticesOut->addMul4(extrusionScale[*ids], thisObj->m_extrusion);
        verticesOut->setInt24W(*ids);
        ++verticesOut;
        ++ids;
    }
}

void hkpTriangleShape::getCentreImpl(hkVector4 & centreOut) const
{
    hkpTriangleShape const * thisObj = this;
    centreOut.setAdd4(thisObj->m_vertexA, thisObj->m_vertexB);
    centreOut.add4(thisObj->m_vertexC);
    hkSimdReal third(1.0f / 3.0f);
    centreOut.mul4(third);
}

int hkpTriangleShape::weldContactPointImpl(unsigned short * featurePoints, unsigned char & numFeaturePoints, hkVector4 & contactPointWs,
    hkTransform const * thisObjTransform, hkpConvexShape const * collidingShape, hkTransform const * collidingShapeTransform,
    hkVector4 & separatingNormalInOutWs) const
{
    hkpTriangleShape const * thisObj = this;
    hkpWeldingUtility::WeldingType weldingType = thisObj->m_weldingType;
    if (weldingType == hkpWeldingUtility::WELDING_TYPE_NONE)
    {
        return hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED;
    }

    int hits = mod3Table[featurePoints[0]];
    int isCloser;
    if (numFeaturePoints > 1)
    {
        isCloser = mod3Table[featurePoints[1]];
        if (numFeaturePoints == 3)
        {
            if (featurePoints[0] + featurePoints[1] + featurePoints[2] == 3)
            {
                return hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED;
            }
            if (isCloser == hits)
            {
                isCloser = mod3Table[featurePoints[2]];
            }
            numFeaturePoints = 2;
            featurePoints[0] = static_cast<unsigned short>(hits);
            featurePoints[1] = static_cast<unsigned short>(isCloser);
        }
        if (mod3Table[hits + 1] != isCloser)
        {
            hits = isCloser;
        }
    }
    isCloser = mod3Table[hits + 1];

    hkVector4 intersect;
    reinterpret_cast<__vector4 &>(intersect) = reinterpret_cast<__vector4 const &>(separatingNormalInOutWs);
    hkVector4 hitPoint;
    hitPoint._setRotatedInverseDir(thisObjTransform->getRotation(), intersect);

    hkVector4 triangleNormal;
    calcAntiClockwiseTriangleNormal(thisObj->m_vertexA, thisObj->m_vertexB, thisObj->m_vertexC, triangleNormal);

    float mask0 = hkMath::fabs(hitPoint.dot3(triangleNormal));
    float localC = intersect(3);
    localC *= mask0;

    hkVector4 localContact;
    localContact.setSub4(thisObj->getVertex(isCloser), thisObj->getVertex(hits));
    localContact.normalize3();

    int edgeBitcode = getSingleEdgeBitcode(thisObj->m_weldingInfo, hits);

    if (weldingType != hkpWeldingUtility::WELDING_TYPE_TWO_SIDED)
    {
#line 237
        HK_ASSERT2(0xf0233212, weldingType == hkpWeldingUtility::WELDING_TYPE_CLOCKWISE || weldingType == hkpWeldingUtility::WELDING_TYPE_ANTICLOCKWISE, "hkTriangle::m_weldingType is not set, this will crash the engine");
        if (!hkpWeldingUtility::shouldSnapOneSided(weldingType, triangleNormal, hitPoint, edgeBitcode))
        {
            return hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED;
        }
        hkpWeldingUtility::calcSnapVectorOneSided(triangleNormal, localContact, edgeBitcode, weldingType, intersect);
        intersect.setRotatedDir(thisObjTransform->getRotation(), intersect);
        if (thisObj->m_isExtruded)
        {
            triangleNormal.mul4(weldingSign[weldingType]);
#line 262
            HK_ASSERT2(0x509fea65, triangleNormal.dot3(thisObj->m_extrusion) < 0, "Inconsistent triangle extrusion / winding found");
            hkVector4 cLocal;
            cLocal.setTransformedInversePos(*thisObjTransform, contactPointWs);
            hkVector4 fromV0;
            fromV0.setSub4(cLocal, thisObj->getVertex(0));
            float diff0 = fromV0.dot3(triangleNormal);
            localC = hkMath::min2(diff0, localC);
        acceptModified:
            separatingNormalInOutWs = intersect;
            separatingNormalInOutWs(3) = localC;
            return hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED;
        }
        else
        {
            hkVector4 centre;
            collidingShape->getCentre(centre);
            centre.setTransformedPos(*collidingShapeTransform, centre);
            hkVector4 diff;
            diff.setSub4(contactPointWs, centre);
            if (hkMath::isNegative(diff.dot3(intersect)))
            {
                goto acceptModified;
            }
            return hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT;
        }
    }
    else
    {
        hkpWeldingUtility::SectorType sector = hkpWeldingUtility::getSector(triangleNormal, hitPoint, edgeBitcode);
        switch (sector)
        {
        case hkpWeldingUtility::REJECT:
            return hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT;
        case hkpWeldingUtility::SNAP_0:
        case hkpWeldingUtility::SNAP_1:
            if (numFeaturePoints == 1)
            {
                return hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT;
            }
            hkpWeldingUtility::snapCollisionNormal(triangleNormal, localContact, edgeBitcode, sector, hitPoint);
            intersect.setRotatedDir(thisObjTransform->getRotation(), hitPoint);
            goto acceptModified;
        default:
            break;
        }
    }

    return hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED;
}

int getSingleEdgeBitcode(unsigned short weldingInfo, int edgeIndex)
{
    int bitcode = (weldingInfo >> (edgeIndex * 5)) & 0x1f;
    return bitcode;
}

void calcAntiClockwiseTriangleNormal(hkVector4 const & v0, hkVector4 const & v1, hkVector4 const & v2, hkVector4 & normalOut)
{
    hkVector4 edges[2];
    edges[0].setSub4(v1, v0);
    edges[1].setSub4(v2, v1);
    normalOut.setCross(edges[0], edges[1]);
    normalOut.normalize3();
}

void hkpTriangleShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpTriangleShape const * thisObj = this;
    hkVector4 radius;
    radius.setAll(tolerance + thisObj->m_radius);

    hkVector4 xt0;
    xt0.setTransformedPos(localToWorld, thisObj->getVertex(0));
    hkVector4 v1;
    v1.setTransformedPos(localToWorld, thisObj->getVertex(1));
    hkVector4 wv2;
    wv2.setTransformedPos(localToWorld, thisObj->getVertex(2));

    out.m_min.setMin4(xt0, v1);
    out.m_max.setMax4(xt0, v1);
    out.m_min.setMin4(out.m_min, wv2);
    out.m_max.setMax4(out.m_max, wv2);

    hkVector4 minExt;
    minExt.setAdd4(out.m_min, thisObj->m_extrusion);
    out.m_min.setMin4(out.m_min, minExt);

    hkVector4 aabbMaxExt;
    aabbMaxExt.setAdd4(out.m_max, thisObj->m_extrusion);
    out.m_max.setMax4(out.m_max, aabbMaxExt);

    out.m_min.sub4(radius);
    out.m_max.add4(radius);
}

int hkpTriangleShape::getNumCollisionSpheresImpl() const
{
    hkpTriangleShape const * thisObj = this;
    return thisObj->m_isExtruded * 3 + 3;
}

hkSphere const * hkpTriangleShape::getCollisionSpheresImpl(hkSphere * sphereBuffer) const
{
    hkpTriangleShape const * thisObj = this;
    hkSphere * s = sphereBuffer;

    s->setPositionAndRadius(thisObj->getVertex(0));
    s->setRadius(thisObj->m_radius);
    ++s;

    s->setPositionAndRadius(thisObj->getVertex(1));
    s->setRadius(thisObj->m_radius);
    ++s;

    s->setPositionAndRadius(thisObj->getVertex(2));
    s->setRadius(thisObj->m_radius);
    ++s;

    if (thisObj->m_isExtruded)
    {
        {
            hkVector4 & p0 = s->getPositionAndRadius();
            p0.setAdd4(thisObj->getVertex(0), thisObj->m_extrusion);
            p0(3) = thisObj->m_radius;
            ++s;
        }
        {
            hkVector4 & p1 = s->getPositionAndRadius();
            p1.setAdd4(thisObj->getVertex(1), thisObj->m_extrusion);
            p1(3) = thisObj->m_radius;
            ++s;
        }
        {
            hkVector4 & p2 = s->getPositionAndRadius();
            p2.setAdd4(thisObj->getVertex(2), thisObj->m_extrusion);
            p2(3) = thisObj->m_radius;
            ++s;
        }
    }

    return sphereBuffer;
}

hkBool hkpTriangleShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    hkpTriangleShape const * m0 = this;
    HK_MONITOR_TIMER("TtrcTriangle");

    hkVector4 const & localPt = m0->getVertex(0);
    hkVector4 const & hits = m0->getVertex(1);
    hkVector4 const & mMask = m0->getVertex(2);

    hkVector4 hitPoint;
    hitPoint.setSub4(hits, localPt);
    hkVector4 mNotMiss;
    mNotMiss.setSub4(mMask, localPt);

    hkVector4 locPt;
    locPt.setCross(hitPoint, mNotMiss);

    float mZero0 = localPt.dot3(locPt);
    float mMiss = locPt.dot3(input.m_from);
    mMiss -= mZero0;
    float intersect = locPt.dot3(input.m_to);
    intersect -= mZero0;

    if (mMiss * intersect >= 0.0f && (mMiss != 0.0f || intersect == 0.0f))
    {
        HK_MONITOR_TIMER("Et");
        return false;
    }

    float localC = mMiss - intersect;
    float mask1 = mMiss / localC;

    if (mask1 < results.m_hitFraction)
    {
        float fromV0 = locPt.lengthSquared3();
        fromV0 *= -0.0001f;

        hkVector4 hitPts;
        hitPts.setInterpolate4(input.m_from, input.m_to, mask1);

        hkVector4 g0;
        g0.setSub4(localPt, hitPts);
        hkVector4 lenSq;
        lenSq.setSub4(hits, hitPts);
        hkVector4 ge0;
        ge0.setCross(g0, lenSq);
        if (ge0.dot3(locPt) >= fromV0)
        {
            hkVector4 i1;
            i1.setSub4(mMask, hitPts);
            hkVector4 k0;
            k0.setCross(lenSq, i1);
            if (k0.dot3(locPt) >= fromV0)
            {
                hkVector4 mZero1;
                mZero1.setCross(i1, g0);
                if (mZero1.dot3(locPt) >= fromV0)
                {
                    results.m_hitFraction = mask1;
                    if (mMiss > 0.0f)
                    {
                        results.m_normal = locPt;
                    }
                    else
                    {
                        results.m_normal.setNeg4(locPt);
                    }
                    results.m_normal.normalize3();
                    results.setKey(0xffffffffu);
                    HK_MONITOR_TIMER("Et");
                    return true;
                }
            }
        }
    }

    HK_MONITOR_TIMER("Et");
    return false;
}

hkVector4Comparison hkpTriangleShape::castRayBundleImpl(hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const
{
    hkpTriangleShape const * ge1 = this;
    HK_MONITOR_TIMER("TtrayBundleTriangle");
    hkTimeFunctionHelper timer;

#line 546
    HK_ASSERT2(0x313fbf5a, mask.anyIsSet(), "Calling castRayBundle with no active rays!");

    hkVector4Comparison mNotMiss = mask;

    hkVector4 const & isCloser = ge1->getVertex(0);
    hkVector4 const & e10v = ge1->getVertex(1);
    hkVector4 const & idx1 = ge1->getVertex(2);

    hkVector4 finalDist;
    finalDist.setSub4(e10v, isCloser);
    hkVector4 lNormal;
    lNormal.setSub4(idx1, isCloser);

    hkVector4 localNormal;
    localNormal.setCross(finalDist, lNormal);

    hkVector4 mask2;
    mask2.setAll(isCloser.dot3(localNormal));

    hkVector4 mNotZero1;
    mNotZero1.setZero4();
    hkVector4 hitPts;
    hitPts.setZero4();

    mNotZero1.addMul4(localNormal.getSimdAt(0), input.m_from[0]);
    hitPts.addMul4(localNormal.getSimdAt(0), input.m_to[0]);
    mNotZero1.addMul4(localNormal.getSimdAt(1), input.m_from[1]);
    hitPts.addMul4(localNormal.getSimdAt(1), input.m_to[1]);
    mNotZero1.addMul4(localNormal.getSimdAt(2), input.m_from[2]);
    hitPts.addMul4(localNormal.getSimdAt(2), input.m_to[2]);

    mNotZero1.sub4(mask2);
    hitPts.sub4(mask2);

    hkVector4Comparison hitLs;
    hkVector4 hits;
    hkVector4 in0;
    hkVector4 mask0;
    hkVector4 mask1;

    {
        hkVector4 dist0;
        dist0.setMul4(mNotZero1, hitPts);
        hkVector4 mMask;
        mMask.setZero4();

        hkVector4Comparison fracLtEarly = dist0.compareGreaterThanEqual4(mMask);
        hkVector4Comparison fromV0 = mNotZero1.compareEqual4(mMask);
        hkVector4Comparison dot = hitPts.compareEqual4(mMask);
        hkVector4Comparison mZero0;
        mZero0.setNot(dot);
        fromV0.setOr(fromV0, mZero0);
        fracLtEarly.setAnd(fracLtEarly, fromV0);

        hitLs.setNot(fracLtEarly);
        mNotMiss.setAnd(mNotMiss, hitLs);

        hits.setSub4(mNotZero1, hitPts);
        in0.setReciprocal4(hits);
        in0.mul4(mNotZero1);

        mask0.getQuad() = hkQuadReal1111;
        mask0.sub4(in0);
    }

    __vector4 g0 = { -0.0001f, -0.0001f, -0.0001f, -0.0001f };
    mask1.getQuad() = g0;
    mask1.mul4(localNormal.lengthSquared3());

    {
        hkVector4 locPt;
        locPt.set(output.m_outputs[0].m_hitFraction, output.m_outputs[1].m_hitFraction, output.m_outputs[2].m_hitFraction, output.m_outputs[3].m_hitFraction);
        hkVector4Comparison mMiss = in0.compareLessThan4(locPt);
        mNotMiss.setAnd(mNotMiss, mMiss);
    }

    hkVector4 intersect[3];
    intersect[0].setMul4(mask0, input.m_from[0]);
    intersect[0].addMul4(in0, input.m_to[0]);
    intersect[1].setMul4(mask0, input.m_from[1]);
    intersect[1].addMul4(in0, input.m_to[1]);
    intersect[2].setMul4(mask0, input.m_from[2]);
    intersect[2].addMul4(in0, input.m_to[2]);

    hkVector4 lt0;
    diffCrossDiffDotNormal(isCloser, e10v, intersect, localNormal, lt0);
    hkVector4Comparison mCloser = lt0.compareGreaterThanEqual4(mask1);
    mNotMiss.setAnd(mNotMiss, mCloser);

    hkVector4 localContact;
    diffCrossDiffDotNormal(e10v, idx1, intersect, localNormal, localContact);
    hkVector4Comparison localC = localContact.compareGreaterThanEqual4(mask1);
    mNotMiss.setAnd(mNotMiss, localC);

    hkVector4 invDenom;
    diffCrossDiffDotNormal(idx1, isCloser, intersect, localNormal, invDenom);
    hkVector4Comparison hitPoint = invDenom.compareGreaterThanEqual4(mask1);
    mNotMiss.setAnd(mNotMiss, hitPoint);

    for (int i = 0; i < 4; ++i)
    {
        if (mNotMiss.anyIsSet(hkVector4Comparison::s_components[i]))
        {
            localNormal.normalize3();
            output.m_outputs[i].m_hitFraction = in0(i);
            hkVector4 outN;
            outN.setBroadcast(mNotZero1, i);
            hkVector4 sgn;
            sgn = localNormal;
            hkVector4Util::mulSigns4(sgn, outN);
            output.m_outputs[i].m_normal = sgn;
            output.m_outputs[i].setKey(0xffffffffu);
        }
    }

    return mNotMiss;
}

void diffCrossDiffDotNormal(hkVector4 const & a, hkVector4 const & b, hkVector4 const * c, hkVector4 const & normal, hkVector4 & result)
{
    hkVector4 dAc[3];
    dAc[0].setBroadcast(a, 0);
    dAc[0].sub4(c[0]);
    dAc[1].setBroadcast(a, 1);
    dAc[1].sub4(c[1]);
    dAc[2].setBroadcast(a, 2);
    dAc[2].sub4(c[2]);

    hkVector4 bcArr[3];
    bcArr[0].setBroadcast(b, 0);
    bcArr[0].sub4(c[0]);
    bcArr[1].setBroadcast(b, 1);
    bcArr[1].sub4(c[1]);
    bcArr[2].setBroadcast(b, 2);
    bcArr[2].sub4(c[2]);

    hkVector4 dots;
    dots.setZero4();

    hkVector4 prod0;
    hkVector4 cr1;
    prod0.setMul4(dAc[1], bcArr[2]);
    cr1.setMul4(dAc[2], bcArr[1]);
    prod0.sub4(cr1);
    dots.addMul4(normal.getSimdAt(0), prod0);

    prod0.setMul4(dAc[2], bcArr[0]);
    cr1.setMul4(dAc[0], bcArr[2]);
    prod0.sub4(cr1);
    dots.addMul4(normal.getSimdAt(1), prod0);

    prod0.setMul4(dAc[0], bcArr[1]);
    cr1.setMul4(dAc[1], bcArr[0]);
    prod0.sub4(cr1);
    dots.addMul4(normal.getSimdAt(2), prod0);

    result = dots;
}

/* ---------- private code */

/* ---------- reverse engineering */
