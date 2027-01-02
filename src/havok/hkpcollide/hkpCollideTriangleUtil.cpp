/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpCollideTriangleUtil.h"
#include "havok\hkbase\hkVector4Util.h"
#include "havok\hkbase\hkTransform.h"
#include "havok\hkbase\hkAlgorithm.h"
#include "havok\hkbase\hkLineSegmentUtil.h"
#include "havok\hkbase\hkMath.h"
#include "havok\hkbase\hkMathTypes.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkPadSpuInline.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Util\\hkpCollideTriangleUtil.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

signed char const hkpCollideTriangleUtil::maskToIndex[] = {
    -1, -1, 2, -1, 1, -1, -8, -1, 0, -1, -7, -1, -6, -1, -1, -1
};

signed char const hkpCollideTriangleUtil::vertexToEdgeLut[] = {
    2, 0, 1, 2
};

/* ---------- public code */

void hkpCollideTriangleUtil::calcBarycentricCoordinates(
    hkVector4 const & pos,
    hkVector4 const & t0,
    hkVector4 const & t1,
    hkVector4 const & t2,
    hkPadSpu<float> result[3])
{
    hkVector4 Q;
    Q.setSub4(t0, t1);
    hkVector4 R;
    R.setSub4(t2, t1);
    hkVector4 S;

    float QQ = Q.lengthSquared3();
    float RR = R.lengthSquared3();
    float QR = R.dot3(Q);
    float QQRR = QQ * RR;
    float QRQR = QR * QR;
    float SS;
    float Det = QQRR - QRQR;

    if (Det > 0.0f)
    {
        float dInv = 1.0f / Det;
        hkVector4 p;
        p.setSub4(t1, pos);
        float pProjQ = p.dot3(Q);
        float pr = p.dot3(R);

        float u = pr * QR - RR * pProjQ;
        float U = pProjQ * QR - QQ * pr;

        result[0] = dInv * u;
        result[1] = dInv * (Det - u - U);
        result[2] = dInv * U;
    }
    else
    {
        S.setSub4(t0, t2);
        SS = S.lengthSquared3();

        if (QQ >= RR)
        {
            if (SS >= QQ)
            {
                result[1] = 0.0f;
                if (SS > 0.0f)
                {
                    hkVector4 P;
                    P.setSub4(pos, t2);
                    float pProjS = P.dot3(S);
                    result[0] = pProjS / SS;
                    result[2] = 1.0f - result[0];
                    return;
                }
                result[0] = 0.0f;
                result[2] = 0.0f;
                return;
            }
            else
            {
                hkVector4 P;
                P.setSub4(pos, t1);
                float pProjQ = P.dot3(Q);
                result[0] = pProjQ / QQ;
                result[1] = 1.0f - result[0];
                result[2] = 0.0f;
                return;
            }
        }
        else
        {
            if (SS >= RR)
            {
                hkVector4 P;
                P.setSub4(pos, t2);
                float pProjS = P.dot3(S);
                result[0] = pProjS / SS;
                result[1] = 0.0f;
                result[2] = 1.0f - result[0];
                return;
            }
            else
            {
                hkVector4 P;
                P.setSub4(pos, t1);
                float pProjR = P.dot3(R);
                result[0] = 0.0f;
                result[2] = pProjR / RR;
                result[1] = 1.0f - result[2];
            }
        }
    }
}

void hkpCollideTriangleUtil::setupClosestPointTriangleCache(
    hkVector4 const * triangle,
    ClosestPointTriangleCache & cache)
{
    hkVector4 Q;
    Q.setSub4(triangle[0], triangle[1]);
    hkVector4 R;
    R.setSub4(triangle[2], triangle[1]);

    float QQ = Q.lengthSquared3();
    float RR = R.lengthSquared3();
    float QR = R.dot3(Q);
    float QQRR = QQ * RR;
    float QRQR = QR * QR;
    float Det = QQRR - QRQR;
#line 122
    HK_ASSERT2(0x761ec287, Det != 0, "possible degenerate triangle encountered");

    float dInv = 1.0f / Det;
    cache.m_qqInvDet = QQ * dInv;
    cache.m_rrInvDet = RR * dInv;
    cache.m_qrInvDet = QR * dInv;

    hkVector4 triNormal;
    triNormal.setCross(Q, R);
    float len = triNormal.length3();
#line 132
    HK_ASSERT2(0x1693884c, len > 0, "Error: Not a valid triangle");
    cache.m_invNormalLength = 1.0f / len;
}

void hkpCollideTriangleUtil::setupPointTriangleDistanceCache(
    hkVector4 const * triangle,
    PointTriangleDistanceCache & cache)
{
    hkVector4 edge_0, edge_1, edge_2, normal;
    edge_0.setSub4(triangle[2], triangle[1]);
    edge_1.setSub4(triangle[0], triangle[2]);
    edge_2.setSub4(triangle[1], triangle[0]);
    normal.setCross(edge_0, edge_1);

    hkVector4 lenSq, invLengths;
    hkVector4Util::dot3_4vs4(edge_0, edge_0, edge_1, edge_1, edge_2, edge_2, normal, normal, lenSq);
    invLengths.setSqrtInverse4(lenSq);
    cache.m_invEdgeLength[0] = invLengths(0);
    cache.m_invEdgeLength[1] = invLengths(1);
    cache.m_invEdgeLength[2] = invLengths(2);
    cache.m_invNormalLength = invLengths(3);
    cache.m_normalLength = invLengths(3) * lenSq(3);
}

void hkpCollideTriangleUtil::calcTrianglePlaneDirections(
    hkVector4 const * tri,
    PointTriangleDistanceCache const & cache,
    hkTransform & planeEquationsOut,
    hkVector4 & normalOut)
{
    hkVector4 edge_0, edge_1, edge_2, normal;
    edge_0.setSub4(tri[2], tri[1]);
    edge_1.setSub4(tri[0], tri[2]);
    edge_2.setSub4(tri[1], tri[0]);
    normal.setCross(edge_0, edge_1);

    normal.mul4(cache.m_invNormalLength);
    normalOut = normal;

    edge_0.mul4(cache.m_invEdgeLength[0]);
    edge_1.mul4(cache.m_invEdgeLength[1]);
    edge_2.mul4(cache.m_invEdgeLength[2]);

    planeEquationsOut.getColumn(0).setCross(edge_0, normal);
    planeEquationsOut.getColumn(1).setCross(edge_1, normal);
    planeEquationsOut.getColumn(2).setCross(edge_2, normal);

    hkTransform & planeOut = planeEquationsOut;
    hkAlgorithm::swap(planeOut(0, 1), planeOut(1, 0));
    hkAlgorithm::swap(planeOut(0, 2), planeOut(2, 0));
    hkAlgorithm::swap(planeOut(1, 2), planeOut(2, 1));

    planeOut(3, 0) = normalOut(0);
    planeOut(3, 1) = normalOut(1);
    planeOut(3, 2) = normalOut(2);

    planeOut.getColumn(3).setZero4();
    planeOut(0, 3) = -cache.m_invEdgeLength[0] * cache.m_normalLength;
}

hkpCollideTriangleUtil::ClosestPointTriangleStatus hkpCollideTriangleUtil::closestPointTriangle(
    hkVector4 const & position,
    hkVector4 const * tri,
    ClosestPointTriangleCache const & cache,
    ClosestPointTriangleResult & result,
    hkpFeatureOutput * featureOutput)
{
    if (featureOutput)
    {
        featureOutput->numFeatures = 0;
    }

    hkVector4 vP;
    vP.setSub4(tri[1], position);
    hkVector4 q0;
    q0.setSub4(tri[0], tri[1]);
    float pq = vP.dot3(q0);
    hkVector4 r;
    r.setSub4(tri[2], tri[1]);
    float pDotR = vP.dot3(r);

    float r0 = pDotR * cache.m_qrInvDet - cache.m_rrInvDet * pq;
    float w2 = pq * cache.m_qrInvDet - cache.m_qqInvDet * pDotR;

    float epsVal = 0.001f;
    hkVector4 bary_coords;
    bary_coords(0) = r0 + epsVal;
    bary_coords(1) = (1.0f + epsVal) - r0 - w2;
    bary_coords(2) = w2 + epsVal;
    bary_coords(3) = epsVal;

    hkVector4Comparison cOut = hkVector4::getZero().compareLessThan4(bary_coords);
    if (cOut.allAreSet(hkVector4Comparison::MASK_XYZ))
    {
        result.m_hitDirection.setCross(q0, r);
        result.m_hitDirection.mul4(cache.m_invNormalLength);
        result.m_distance = result.m_hitDirection.dot3(vP);
        if (result.m_distance > 0.0f)
        {
            result.m_hitDirection.setNeg4(result.m_hitDirection);
        }
        else
        {
            result.m_distance = -result.m_distance;
        }

        if (featureOutput)
        {
            featureOutput->numFeatures = 3;
            featureOutput->featureIds[0] = 0;
            featureOutput->featureIds[1] = 1;
            featureOutput->featureIds[2] = 2;
        }
        return HIT_TRIANGLE_FACE;
    }

    int index = maskToIndex[cOut.getMask(hkVector4Comparison::MASK_XYZ)];
    if (index < 0)
    {
        index += 8;
#line 293
        HK_ASSERT2(0x53fe2ebc, index >=0 && index < 3, "Degenerate case found in point - triangle collision detection algorithm. This can result from a degenerate input triangle");
        hkLineSegmentUtil::ClosestPointLineSegResult edgeRes;
        int status = hkLineSegmentUtil::closestPointLineSeg(
            position, tri[vertexToEdgeLut[index + 2]], tri[vertexToEdgeLut[index]], edgeRes);
        if (featureOutput)
        {
            if (status == hkLineSegmentUtil::CLOSEST_POINT_IS_B_END)
            {
                featureOutput->featureIds[0] = (unsigned short)vertexToEdgeLut[index];
                featureOutput->numFeatures = 1;
            }
            else if (status == hkLineSegmentUtil::CLOSEST_POINT_IS_B_START)
            {
                featureOutput->featureIds[0] = (unsigned short)vertexToEdgeLut[index + 2];
                featureOutput->numFeatures = 1;
            }
            else
            {
                featureOutput->featureIds[0] = (unsigned short)vertexToEdgeLut[index];
                featureOutput->featureIds[1] = (unsigned short)vertexToEdgeLut[index + 2];
                featureOutput->numFeatures = 2;
            }
        }
        result.m_hitDirection.setSub4(position, edgeRes.m_point);
        result.m_distance = result.m_hitDirection.normalizeWithLength3();
    }
    else
    {
#line 324
        HK_ASSERT(0x5a25e14d, index >=0 && index < 3);
        hkLineSegmentUtil::ClosestPointLineSegResult edgeOut1;
        int res1_s = hkLineSegmentUtil::closestPointLineSeg(
            position, tri[index], tri[vertexToEdgeLut[index + 2]], edgeOut1);
        hkLineSegmentUtil::ClosestPointLineSegResult segRes2;
        int e2Stat = hkLineSegmentUtil::closestPointLineSeg(
            position, tri[vertexToEdgeLut[index]], tri[index], segRes2);

        hkVector4 disp1;
        disp1.setSub4(position, edgeOut1.m_point);
        hkVector4 d2Vec;
        d2Vec.setSub4(position, segRes2.m_point);
        float len1Sq = disp1.lengthSquared3();
        float d2 = d2Vec.lengthSquared3();

        if (len1Sq < d2)
        {
            float invDist = hkMath::sqrtInverse(len1Sq);
            if (featureOutput)
            {
                if (res1_s == hkLineSegmentUtil::CLOSEST_POINT_IS_B_END)
                {
                    featureOutput->numFeatures = 1;
                    featureOutput->featureIds[0] = (unsigned short)index;
                }
                else if (res1_s == hkLineSegmentUtil::CLOSEST_POINT_IS_B_START)
                {
                    featureOutput->numFeatures = 1;
                    featureOutput->featureIds[0] = (unsigned short)vertexToEdgeLut[index + 2];
                }
                else
                {
                    featureOutput->numFeatures = 2;
                    featureOutput->featureIds[0] = (unsigned short)index;
                    featureOutput->featureIds[1] = (unsigned short)vertexToEdgeLut[index + 2];
                }
            }
            result.m_distance = len1Sq * invDist;
            result.m_hitDirection.setMul4(invDist, disp1);
        }
        else
        {
            float invDist = hkMath::sqrtInverse(d2);
            if (featureOutput)
            {
                if (e2Stat == hkLineSegmentUtil::CLOSEST_POINT_IS_B_END)
                {
                    featureOutput->numFeatures = 1;
                    featureOutput->featureIds[0] = (unsigned short)index;
                }
                else if (e2Stat == hkLineSegmentUtil::CLOSEST_POINT_IS_B_START)
                {
                    featureOutput->numFeatures = 1;
                    featureOutput->featureIds[0] = (unsigned short)vertexToEdgeLut[index];
                }
                else
                {
                    featureOutput->numFeatures = 2;
                    featureOutput->featureIds[0] = (unsigned short)index;
                    featureOutput->featureIds[1] = (unsigned short)vertexToEdgeLut[index];
                }
            }
            result.m_distance = d2 * invDist;
            result.m_hitDirection.setMul4(invDist, d2Vec);
        }
    }

    return HIT_TRIANGLE_EDGE;
}

void hkVector4Util::dot3_4vs4(
    hkVector4 const & a0, hkVector4 const & b0,
    hkVector4 const & a1, hkVector4 const & b1,
    hkVector4 const & a2, hkVector4 const & b2,
    hkVector4 const & a3, hkVector4 const & b3,
    hkVector4 & dotsOut)
{
    dotsOut.getQuad() = __vrlimi(__vmsum3fp(a0, b0), __vmsum3fp(a1, b1), 4, 0);
    dotsOut.getQuad() = __vrlimi(dotsOut.getQuad(), __vmsum3fp(a2, b2), 2, 0);
    dotsOut.getQuad() = __vrlimi(dotsOut.getQuad(), __vmsum3fp(a3, b3), 1, 0);
}

/* ---------- private code */
