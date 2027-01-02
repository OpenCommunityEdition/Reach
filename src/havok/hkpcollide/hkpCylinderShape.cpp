/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpCylinderShape.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCapsuleShape.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpConvexShapeClass.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Vector/Xbox360/hkXbox360Vector4.inl"

inline void hkVector4::zeroElement(int i)
{
    __vector4 zero = __vspltisw(0);
    if (i == 0)
    {
        reinterpret_cast<__vector4 &>(m_quad) = __vrlimi(reinterpret_cast<__vector4 &>(m_quad), zero, 8, 0);
    }
    else if (i == 1)
    {
        reinterpret_cast<__vector4 &>(m_quad) = __vrlimi(reinterpret_cast<__vector4 &>(m_quad), zero, 4, 0);
    }
    else if (i == 2)
    {
        reinterpret_cast<__vector4 &>(m_quad) = __vrlimi(reinterpret_cast<__vector4 &>(m_quad), zero, 2, 0);
    }
    else
    {
        reinterpret_cast<__vector4 &>(m_quad) = __vrlimi(reinterpret_cast<__vector4 &>(m_quad), zero, 1, 0);
    }
#line 109
    HK_ASSERT(0x3bc36625, i>=0 && i<4);
}

inline void hkVector4::fastNormalize3()
{
    __vector4 lenSquared = __vmsum3fp(reinterpret_cast<__vector4 const &>(m_quad), reinterpret_cast<__vector4 const &>(m_quad));
    __vector4 zero = __vspltisw(0);
    __vector4 isZero = __vcmpeqfp(zero, lenSquared);
    __vector4 invLen = hkMath::quadReciprocalSquareRoot(lenSquared);
    invLen = __vsel(invLen, zero, isZero);
    reinterpret_cast<__vector4 &>(m_quad) = __vmulfp(reinterpret_cast<__vector4 const &>(m_quad), invLen);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Convex\\Cylinder\\hkpCylinderShape.cpp"

/* ---------- definitions */

typedef float hkReal;

/* ---------- prototypes */

float minValueRoundedUpTo1();
void assertRoundUpThreshold(float intRoundUpThreshold);

/* ---------- globals */

float hkpCylinderShape::s_virtualTesselationParameter = (2.0f - 0.1f) / 0.707f;
float hkpCylinderShape::s_virtualTesselationParameterInv = 1.0f / ((2.0f - 0.1f) / 0.707f);
float hkpCylinderShape::s_intRoundUpThreshold = -1.0f;

/* ---------- public code */

hkpCylinderShape::hkpCylinderShape(hkVector4 const & vertexA, hkVector4 const & vertexB, float cylinderRadius, float paddingRadius)
    : hkpConvexShape(HK_SHAPE_CYLINDER, paddingRadius)
{
    initRoundUpThreshold();
    m_vertexA = vertexA;
    m_vertexB = vertexB;
    setCylinderRadius(cylinderRadius);
    presetPerpendicularVector();
    m_cylBaseRadiusFactorForHeightFieldCollisions = 0.8f;
}

float minValueRoundedUpTo1()
{
    for (float f = 0.0f; f < 1.1f; f += 0.01f)
    {
        int intValue = hkMath::hkToIntFast(f);
#line 25
        HK_ASSERT2(0xad564bb4, (intValue & ~1) == 0, "Fast float-to-int conversion doesn't work as needed.");
        if (intValue != 0)
        {
            return f;
        }
    }
#line 31
    HK_ASSERT2(0xad564bb4, false, "Fast float-to-int conversion doesn't work as needed.");
    return 1.0f;
}

hkpCylinderShape::hkpCylinderShape(hkFinishLoadedObjectFlag flag)
    : hkpConvexShape(flag)
{
    if (flag.m_finishing)
    {
        initRoundUpThreshold();
    }
    m_type = HK_SHAPE_CYLINDER;
}

void hkpCylinderShape::setNumberOfVirtualSideSegements(int numSegments)
{
#line 130
    HK_ASSERT2(0xad1bb4e3, numSegments >= 8 && numSegments <= 8*16, "hkpCylinderShape::setNumberOfVirtualSideSegements only accepts values between 8 and 128.");
    if (numSegments % 8 != 0)
    {
#line 133
        HK_WARN(0xad1bb4e3, "Number of cylinder side semgents rounded down to a multiple of 8.");
    }
    float param = (float(numSegments / 8) - 0.1f) / 0.707f;
    s_virtualTesselationParameter = param;
    s_virtualTesselationParameterInv = 1.0f / param;
}

void hkpCylinderShape::presetPerpendicularVector()
{
    hkVector4 axis;
    axis.setSub4(m_vertexB, m_vertexA);
    axis.normalize3();
    hkVector4Util::calculatePerpendicularVector(axis, m_perpendicular1);
    m_perpendicular1.normalize3();
    m_perpendicular2.setCross(axis, m_perpendicular1);
}

float hkpCylinderShape::getCylinderRadius() const
{
    return m_cylRadius;
}

void hkpCylinderShape::setCylinderRadius(float radius)
{
    m_cylRadius = radius;
    m_vertexA(3) = radius + m_radius;
    m_vertexB(3) = radius + m_radius;
}

void assertRoundUpThreshold(float intRoundUpThreshold)
{
#line 119
    HK_ASSERT2(0xad5674dd, hkMath::hkToIntFast(1 - intRoundUpThreshold) == 1, "hkpCylinderShape::s_intRoundUpThreshold is not set properly, most likely the FPU mode has been changed. Reset the mode or reinitialize the threshold again.");
#line 120
    HK_ASSERT2(0xad5674de, hkMath::hkToIntFast(1 - intRoundUpThreshold - 0.01f) == 0, "hkpCylinderShape::s_intRoundUpThreshold is not set properly, most likely the FPU mode has been changed. Reset the mode or reinitialize the threshold again.");
}

void hkpCylinderShape::initRoundUpThreshold()
{
    if (s_intRoundUpThreshold < 0.0f)
    {
        s_intRoundUpThreshold = 1.0f - minValueRoundedUpTo1();
    }
}

void hkpCylinderShape::decodeVertexId(unsigned short code, hkVector4 & result) const
{
    int firstBase = (code >> VERTEX_ID_ENCODING_IS_BASE_A_SHIFT) & 1;
    int sinSign = (code >> VERTEX_ID_ENCODING_SIN_SIGN_SHIFT) & 1;
    int cosPlus = (code >> VERTEX_ID_ENCODING_COS_SIGN_SHIFT) & 1;
    int isSinLesser = (code >> VERTEX_ID_ENCODING_IS_SIN_LESSER_SHIFT) & 1;

    float v1 = float(code & VERTEX_ID_ENCODING_VALUE_MASK);
    v1 += 0.5f;
    v1 *= s_virtualTesselationParameterInv;
    float v2 = hkMath::sqrt(1.0f - v1 * v1);

    float fCos, sinOut;
    if (isSinLesser)
    {
        fCos = v1;
        sinOut = v2;
    }
    else
    {
        sinOut = v1;
        fCos = v2;
    }

    if (!sinSign)
    {
        fCos = -fCos;
    }
    if (!cosPlus)
    {
        sinOut = -sinOut;
    }

    hkVector4 v1scaled;
    v1scaled.setMul4(sinOut, m_perpendicular1);
    hkVector4 p2Scaled;
    p2Scaled.setMul4(fCos, m_perpendicular2);
    hkVector4 radial;
    radial.setAdd4(v1scaled, p2Scaled);
    radial.mul4(m_cylRadius);
    result.setAdd4(getVertex(1 - firstBase), radial);
}

void hkpCylinderShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & supportingVertexOut) const
{
    float dot2;
    hkVector4 theAb;
    float value;
    int intValue;
    int bUseSin;
    int inBaseA;
    float invLenVal;
    float dp1Local;
    int posCosFlag;
    hkpCylinderShape const * pCyl;
    float lenSqCur;
    int sinSignFlag;
    int code;
    float magCos;
    float absSin;

    pCyl = this;
    theAb.setSub4(pCyl->m_vertexB, pCyl->m_vertexA);

    dp1Local = pCyl->m_perpendicular1.dot3(direction);
    dot2 = pCyl->m_perpendicular2.dot3(direction);
    lenSqCur = dot2 * dot2 + dp1Local * dp1Local;
    if (lenSqCur >= 1.4210854715202004e-14f)
    {
        invLenVal = hkMath::sqrtInverse(lenSqCur);
        dot2 *= invLenVal;
        dp1Local *= invLenVal;
    }
    else
    {
        dot2 = 0.0f;
        dp1Local = 1.0f;
    }

    sinSignFlag = (dot2 >= 0.0f) ? 1 : 0;
    posCosFlag = (dp1Local >= 0.0f) ? 1 : 0;
    absSin = hkMath::fabs(dot2);
    magCos = hkMath::fabs(dp1Local);
    bUseSin = (absSin <= magCos) ? 1 : 0;
    value = bUseSin ? absSin : magCos;
    inBaseA = (theAb.dot3(direction) <= 0.0f) ? 1 : 0;

    code = 0;
    code += inBaseA << VERTEX_ID_ENCODING_IS_BASE_A_SHIFT;
    code += sinSignFlag << VERTEX_ID_ENCODING_SIN_SIGN_SHIFT;
    code += posCosFlag << VERTEX_ID_ENCODING_COS_SIGN_SHIFT;
    code += bUseSin << VERTEX_ID_ENCODING_IS_SIN_LESSER_SHIFT;

#line 269
    HK_ASSERT(0xf02dfad4, code < 0x10000);
#line 272
    HK_ASSERT2(0x3bd0155e, value >= 0 && value < 0.708f, "Value used to encode support vertex for the cylinder is negative (and it cannot be).");

    assertRoundUpThreshold(s_intRoundUpThreshold);
    intValue = hkMath::hkToIntFast(value * s_virtualTesselationParameter - s_intRoundUpThreshold + 0.05f);
#line 279
    HK_ASSERT2(0x3bd0155f, intValue >= 0 && hkReal(intValue) < s_virtualTesselationParameter, "Fast float-to-int conversion returned an invalid value (in cylinder code).");
#line 280
    HK_ASSERT2(0x3bd0155e, (intValue & VERTEX_ID_ENCODING_VALUE_MASK) == intValue, "The vertexId's value being encoded doesn't fit. Possible cause -- hkpCylinderShape::s_virtualTesselationParameter too large (> 16).");

    code += intValue;
    pCyl->decodeVertexId(static_cast<unsigned short>(code), supportingVertexOut);
    supportingVertexOut.setInt24W(code);
}

void hkpCylinderShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int numIds, hkpCdVertex * verticesOut) const
{
    hkpCylinderShape const * cyl = this;
    for (int i = numIds - 1; i >= 0; --i, ++verticesOut, ++ids)
    {
        unsigned short id = *ids;
        cyl->decodeVertexId(id, *verticesOut);
        verticesOut->setInt24W(id);
    }
}

void hkpCylinderShape::getCentreImpl(hkVector4 & centreOut) const
{
    hkpCylinderShape const * cyl = this;
    centreOut.setAdd4(cyl->m_vertexA, cyl->m_vertexB);
    centreOut.mul4(0.5f);
}

void hkpCylinderShape::getFirstVertex(hkVector4 & v) const
{
    v = getVertex(1);
}

int hkpCylinderShape::getNumCollisionSpheresImpl() const
{
    return 18;
}

hkSphere const * hkpCylinderShape::getCollisionSpheresImpl(hkSphere * sphereBuffer) const
{
    hkSphere * s1;
    hkVector4 symmetryAxisVersor;
    hkVector4 symmetryAxis;
    hkSphere * sphereAPtr;
    hkVector4 centerCur;
    hkSphere * outCapSphere0;
    int loopJ;
    float axisLenSqComp;
    hkVector4 axisDiffLocal;
    float padRParam;
    hkVector4 diag2Comp;
    float cylRadiusNum;
    hkpCylinderShape const * cylinder;
    hkVector4 perp1Value;
    hkVector4 perp2Cur;
    hkVector4 diag1Value;
    float baseRadiusParam;
    float bigRVal;

    cylinder = this;
    cylRadiusNum = cylinder->m_cylRadius;
    baseRadiusParam = cylRadiusNum;
    bigRVal = 0.0f;

    axisDiffLocal.setSub4(cylinder->getVertex(1), cylinder->getVertex(0));
    axisLenSqComp = axisDiffLocal.lengthSquared3();
    if (axisLenSqComp >= 4.0f * cylRadiusNum * cylRadiusNum)
    {
        bigRVal = cylRadiusNum;
        baseRadiusParam = cylRadiusNum * cylinder->m_cylBaseRadiusFactorForHeightFieldCollisions;
    }

    diag1Value.setAdd4(cylinder->m_perpendicular1, cylinder->m_perpendicular2);
    diag1Value.mul4(0.7071067811865476f * baseRadiusParam);

    diag2Comp.setSub4(cylinder->m_perpendicular1, cylinder->m_perpendicular2);
    diag2Comp.mul4(0.7071067811865476f * baseRadiusParam);

    perp1Value.setMul4(baseRadiusParam, cylinder->m_perpendicular1);

    perp2Cur.setMul4(baseRadiusParam, cylinder->m_perpendicular2);

    perp1Value.zeroElement(3);
    perp2Cur.zeroElement(3);
    diag1Value.zeroElement(3);
    diag2Comp.zeroElement(3);

    padRParam = cylinder->m_radius;

    for (loopJ = 0; loopJ < 2; ++loopJ)
    {
        outCapSphere0 = sphereBuffer + loopJ * 8;
        reinterpret_cast<__vector4 &>(centerCur) = reinterpret_cast<__vector4 const &>(cylinder->getVertex(loopJ));
        centerCur(3) = padRParam;

        outCapSphere0[0].m_pos.setAdd4(centerCur, perp1Value);
        outCapSphere0[1].m_pos.setAdd4(centerCur, diag1Value);
        outCapSphere0[2].m_pos.setAdd4(centerCur, perp2Cur);
        outCapSphere0[3].m_pos.setSub4(centerCur, diag2Comp);
        outCapSphere0[4].m_pos.setSub4(centerCur, perp1Value);
        outCapSphere0[5].m_pos.setSub4(centerCur, diag1Value);
        outCapSphere0[6].m_pos.setSub4(centerCur, perp2Cur);
        outCapSphere0[7].m_pos.setAdd4(centerCur, diag2Comp);
    }

    sphereAPtr = sphereBuffer + 16;
    s1 = sphereBuffer + 17;

    symmetryAxisVersor.setCross(cylinder->m_perpendicular1, cylinder->m_perpendicular2);
    symmetryAxis.setSub4(cylinder->getVertex(1), cylinder->getVertex(0));
#line 375
    HK_ASSERT2(0x708e02c3, symmetryAxisVersor.dot3(symmetryAxis) > 0, "Internal error: wrong axis direction.");

    sphereAPtr->m_pos.setAddMul4(cylinder->getVertex(0), symmetryAxisVersor, bigRVal);
    s1->m_pos.setAddMul4(cylinder->getVertex(1), symmetryAxisVersor, -bigRVal);
    sphereAPtr->m_pos(3) = bigRVal + padRParam;
    s1->m_pos(3) = bigRVal + padRParam;

    return sphereBuffer;
}

void hkpCylinderShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpCylinderShape const * cylShape = this;
    hkVector4 vertices[2];
    hkVector4Util::transformPoints(localToWorld, cylShape->getVertices(), 2, vertices);

    hkVector4 extra;
    hkVector4 cylAxis;
    cylAxis.setSub4(vertices[1], vertices[0]);
    cylAxis.fastNormalize3();

    cylAxis(0) = hkMath::sqrt(1.01f - cylAxis(0) * cylAxis(0));
    cylAxis(1) = hkMath::sqrt(1.01f - cylAxis(1) * cylAxis(1));
    cylAxis(2) = hkMath::sqrt(1.01f - cylAxis(2) * cylAxis(2));
    cylAxis.mul4(cylShape->m_cylRadius);

    extra.setAll3(tolerance + cylShape->m_radius);
    extra.add4(cylAxis);

    out.m_min.setMin4(vertices[0], vertices[1]);
    out.m_min.sub4(extra);
    out.m_max.setMax4(vertices[0], vertices[1]);
    out.m_max.add4(extra);
}

hkBool hkpCylinderShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    float fRadius;
    hkVector4 upAxis;
    hkpCylinderShape const * cylACos;
    hkVector4 s0Ptr;
    hkVector4 newTopBase;

    cylACos = this;
    HK_MONITOR_TIMER("TtrcCylinder");

    upAxis.setCross(cylACos->m_perpendicular2, cylACos->m_perpendicular1);
    upAxis.mul4(cylACos->m_radius);

    s0Ptr.setAdd4(cylACos->getVertex(0), upAxis);
    newTopBase.setSub4(cylACos->getVertex(1), upAxis);

    fRadius = cylACos->m_radius + cylACos->m_cylRadius;

    {
        hkVector4 spineVal;
        hkVector4 curNormSq;
        hkVector4 proj2;
        hkVector4 inPerp2;
        float theAxisDelta;
        float dot2Res;
        float outLenSq;
        hkVector4 onTopBase;
        float localD2Vec;
        float d1VecRes;
        hkVector4 capA;
        hkVector4 absP1;
        float inS0;
        float cosProj;
        hkVector4 pt;
        float distSqCoord;
        float dotVRes;
        hkVector4 vDiffP;
        hkVector4 dir1Cur;
        float newLen2;
        hkVector4 cylDp2;
        float outP1;
        float rLenCur;
        float theS0;
        hkVector4 upAxisCur;
        hkVector4 rcpLenRes;
        hkVector4 outDir2;
        hkVector4 cylDp1;
        float dotXCur;

        hkpCapsuleShape::closestPointLineSeg(input.m_from, s0Ptr, newTopBase, rcpLenRes);
        vDiffP.setSub4(input.m_from, rcpLenRes);
        rLenCur = vDiffP.length3();

        if (rLenCur < fRadius)
        {
            absP1.setSub4(newTopBase, s0Ptr);
            capA.setSub4(input.m_from, s0Ptr);
            d1VecRes = absP1.dot3(capA);
            if (d1VecRes > 0.0f)
            {
                onTopBase.setSub4(input.m_from, newTopBase);
                localD2Vec = absP1.dot3(onTopBase);
                if (localD2Vec < 0.0f)
                {
                    goto noHit;
                }
            }
        }

        distSqCoord = 3.40282e38f;
        dir1Cur.setSub4(input.m_to, input.m_from);
        outDir2.setSub4(newTopBase, s0Ptr);

        hkpCapsuleShape::closestInfLineSegInfLineSeg(
            input.m_from, dir1Cur, s0Ptr, outDir2, distSqCoord, inS0, theS0, cylDp1, cylDp2);

        if (distSqCoord > fRadius * fRadius)
        {
            goto noHit;
        }

        upAxisCur = outDir2;
        outLenSq = upAxisCur.lengthSquared3();
        if (outLenSq > 1.1920928955078125e-07f)
        {
            newLen2 = upAxisCur.normalizeWithLength3();
        }
        else
        {
            goto noHit;
        }

        reinterpret_cast<__vector4 &>(inPerp2) = reinterpret_cast<__vector4 const &>(dir1Cur);
        dot2Res = inPerp2.dot3(upAxisCur);
        proj2.setAddMul4(inPerp2, upAxisCur, -dot2Res);

        theAxisDelta = hkMath::sqrt(fRadius * fRadius - distSqCoord);
        if (proj2.lengthSquared3() != 0.0f)
        {
            theAxisDelta *= proj2.lengthInverse3();
            outP1 = inS0 - theAxisDelta;
        }
        else
        {
            outP1 = -1.0f;
        }

        if (outP1 >= results.m_hitFraction)
        {
            goto noHit;
        }

        dotXCur = s0Ptr.dot3(upAxisCur);
        pt.setInterpolate4(input.m_from, input.m_to, outP1);
        dotVRes = pt.dot3(upAxisCur);
        cosProj = dotVRes - dotXCur;

        if (outP1 >= 0.0f && cosProj > 0.0f && cosProj < newLen2)
        {
            spineVal.setInterpolate4(s0Ptr, newTopBase, cosProj / newLen2);
            curNormSq.setSub4(pt, spineVal);
            curNormSq.normalize3();
            results.m_normal = curNormSq;
            results.m_hitFraction = outP1;
            results.setKey(0xffffffffu);
            HK_MONITOR_TIMER("Et");
            return true;
        }

        {
            hkVector4 vRadial1;
            float ab;
            hkVector4 inCapA;
            float abNum;
            hkVector4 iCapIdx;
            hkVector4 calcPt;
            float curRadius;
            float fDotX;
            float isSSign;

            fDotX = input.m_from.dot3(upAxisCur);
            if (fDotX < dotXCur)
            {
                isSSign = -1.0f;
                iCapIdx = s0Ptr;
            }
            else if (fDotX > dotXCur + newLen2)
            {
                isSSign = 1.0f;
                iCapIdx = newTopBase;
            }
            else
            {
                goto noHit;
            }

            inCapA.setSub4(iCapIdx, input.m_from);
            abNum = float(inCapA.dot3(upAxisCur)) * isSSign * -1.0f;
            if (abNum < 0.0f)
            {
                goto noHit;
            }

            ab = (isSSign * -1.0f) * float(dir1Cur.dot3(upAxisCur));
            if (abNum >= ab * results.m_hitFraction)
            {
                goto noHit;
            }

            abNum = abNum / ab;
            calcPt.setInterpolate4(input.m_from, input.m_to, abNum);
            vRadial1.setSub4(calcPt, iCapIdx);
            curRadius = vRadial1.lengthSquared3();
            if (curRadius > fRadius * fRadius)
            {
                goto noHit;
            }

            results.m_normal.setMul4(isSSign, upAxisCur);
            results.m_hitFraction = abNum;
            results.setKey(0xffffffffu);
            HK_MONITOR_TIMER("Et");
            return true;
        }
    }

noHit:
    HK_MONITOR_TIMER("Et");
    return false;
}

void hkpCylinderShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpConvexShapeClass);
}

int hkpCylinderShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    return sizeof(hkpCylinderShape);
}

/* ---------- private code */
