/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkpcollide/hkpCollideCapsuleUtil.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkLineSegmentUtil.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCollideTriangleUtil.h"

/* ---------- constants */

static float const hkRealMax = 3.402820018375656e+38f;
static float const hkRealEps = 1.1920928955078125e-07f;

/* ---------- inline helpers */

inline void hkVector4::_setMul4xyz1(hkTransform const & transform, hkVector4 const & v)
{
    _setTransformedPos(transform, v);
}

inline void hkMatrix3::getRow(int row, hkVector4 & r) const
{
    r.set(getColumn(0)(row), getColumn(1)(row), getColumn(2)(row), 0.0f);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Vector/hkVector4Util.inl"
#line 221
void hkVector4Util::mul4xyz1Points(hkTransform const & t, hkVector4 const * vectorsIn, int numVectors, hkVector4 * vectorsOut)
{
    HK_ASSERT2(0xf0237abe, numVectors > 0, "At least one element required");
    checkRegisters(0xf0000000);
    hkTransform unaliased = t;
    int i = numVectors - 1;
    do
    {
        vectorsOut[i]._setMul4xyz1(unaliased, vectorsIn[i]);
    } while (--i >= 0);
}
#line 53

/* ---------- prototypes */

void hkCollideCapsuleUtil_calcTrianglePlaneDirections(hkVector4 const * tri, hkpCollideTriangleUtil::PointTriangleDistanceCache const & cache, hkTransform & planeEquationsOut, hkVector4 & normalOut);

/* ---------- public code */

extern "C" int hkCollideCapsuleUtilManifoldCapsVsCaps(hkVector4 const * capsA, float capsARadius, hkVector4 const * capsB, float capsBRadius, hkContactPoint * pointsOut)
{
    hkVector4 capsDir;
    capsDir.setSub4(capsA[1], capsA[0]);

    hkVector4 dB;
    dB.setSub4(capsB[1], capsB[0]);

    float crossVec = capsDir.dot3(dB);
    hkVector4 hitPoint[2];
    if (crossVec < 0.0f)
    {
        crossVec = -crossVec;
        capsDir.setNeg4(capsDir);
        hitPoint[0] = capsA[1];
        hitPoint[1] = capsA[0];
    }
    else
    {
        hitPoint[0] = capsA[0];
        hitPoint[1] = capsA[1];
    }

    hkVector4 const * vecA = hitPoint;
    hkVector4 const * deltaA = capsB;
    hkVector4 sepVec;
    sepVec.setSub4(*deltaA, *vecA);

    float edgeDir;
    float intersect;
    float bMinusA;

    float deltaB = capsDir.dot3(sepVec);
    float localA = dB.dot3(sepVec);
    float edgeA = capsDir.lengthSquared3();
    float contactPos = dB.lengthSquared3();

    float denom = hkMath::fabs(edgeA * contactPos - crossVec * crossVec);
    float dA = (hkMath::fabs(edgeA * contactPos) + crossVec * crossVec) * 9.5367431640625e-07f;

    float pA = deltaB * contactPos - localA * crossVec;
    int dirB;
    if (pA * denom >= denom * denom)
    {
        pA = 1.0f;
        dirB = hkLineSegmentUtil::CLOSEST_POINT_IS_A_END;
    }
    else if (pA <= 0.0f)
    {
        pA = 0.0f;
        dirB = hkLineSegmentUtil::CLOSEST_POINT_IS_A_START;
    }
    else if (denom > dA)
    {
        pA = pA / denom;
        dirB = 0;
    }
    else
    {
        pA = 1.0f;
        dirB = hkLineSegmentUtil::CLOSEST_POINT_IS_A_END;
    }

    float vecB = pA * crossVec - localA;
    if (vecB >= contactPos)
    {
        vecB = 1.0f;
        dirB = hkLineSegmentUtil::CLOSEST_POINT_IS_B_END;
    }
    else if (vecB <= 0.0f)
    {
        vecB = 0.0f;
        dirB = hkLineSegmentUtil::CLOSEST_POINT_IS_B_START;
    }
    else
    {
        vecB = vecB / contactPos;
        goto done_clamp;
    }

    pA = vecB * crossVec + deltaB;
    if (pA <= 0.0f)
    {
        pA = 0.0f;
        dirB |= hkLineSegmentUtil::CLOSEST_POINT_IS_A_START;
    }
    else if (pA >= edgeA)
    {
        pA = 1.0f;
        dirB |= hkLineSegmentUtil::CLOSEST_POINT_IS_A_END;
    }
    else
    {
        pA = pA / edgeA;
    }

done_clamp:
    hkVector4 ba;
    ba.setAddMul4(*vecA, capsDir, pA);
    hkVector4 sep;
    sep.setAddMul4(*deltaA, dB, vecB);
    hkVector4 negNorm;
    negNorm.setSub4(ba, sep);

    hkContactPoint * capsBDir = pointsOut;
    float zeroVec = capsARadius + capsBRadius;
    float segA = hkMath::max2(hkRealEps, capsBDir->getDistance());
    float delta = negNorm.length3();
    float dirA = 1.0f / delta;
    float capsADir = delta - zeroVec;
    capsBDir->getSeparatingNormal() = negNorm;

    if (capsADir < segA)
    {
        if (delta < hkRealEps)
        {
            delta = 0.0f;
            hkVector4Util::calculatePerpendicularVector(capsDir, capsBDir->getSeparatingNormal());
            capsBDir->getSeparatingNormal().normalize3();
        }
        else
        {
            capsBDir->getSeparatingNormal().mul4(dirA);
        }
        capsBDir->getPosition().setAddMul4(ba, capsBDir->getNormal(), capsBRadius - delta);
        capsBDir->setDistance(capsADir);
    }
    else
    {
        capsBDir->getSeparatingNormal().mul4(dirA);
        capsBDir->setDistance(capsADir);
        return dirB;
    }

    {
        float const dotB = 0.2f;
        if (denom > dotB * edgeA * contactPos)
        {
            return dirB;
        }

        edgeDir = 1.0f / (edgeA * contactPos);
        intersect = contactPos * edgeDir;
        bMinusA = edgeA * edgeDir;

        hkContactPoint * distSq = pointsOut + 1;
        hkVector4 i;
        reinterpret_cast<__vector4 &>(i) = reinterpret_cast<__vector4 const &>(hitPoint[0]);
        hkVector4 fB;
        reinterpret_cast<__vector4 &>(fB) = reinterpret_cast<__vector4 const &>(capsB[0]);
        float maxDist = -localA;
        float triEdge = deltaB;
        int projPt = 0;
        int normLenSq = hkLineSegmentUtil::CLOSEST_POINT_IS_A_START | hkLineSegmentUtil::CLOSEST_POINT_IS_B_START;

        while (true)
        {
            {
                if ((dirB & normLenSq) == 0)
                {
                    if (maxDist > 0.0f)
                    {
                        if (maxDist > contactPos)
                        {
                            goto next_end;
                        }
                        if (triEdge > 0.0f)
                        {
                            if (triEdge > edgeA)
                            {
                                goto next_end;
                            }
                            if (maxDist * maxDist * bMinusA > triEdge * triEdge * intersect)
                            {
                                i.addMul4(triEdge * intersect, capsDir);
                            }
                            else
                            {
                                fB.addMul4(maxDist * bMinusA, dB);
                            }
                        }
                        else
                        {
                            fB.addMul4(maxDist * bMinusA, dB);
                        }
                    }
                    else if (triEdge > 0.0f)
                    {
                        if (triEdge > edgeA)
                        {
                            goto next_end;
                        }
                        i.addMul4(triEdge * intersect, capsDir);
                    }

                    hkVector4 edgeVerts;
                    edgeVerts.setSub4(i, fB);
                    hkContactPoint * w = distSq;
                    float tolVec = capsARadius + capsBRadius;
                    float dot = tolVec + w->getDistance();
                    float lenSq = edgeVerts.lengthSquared3();
                    if (lenSq < dot * dot)
                    {
                        float vert1 = hkMath::sqrt(lenSq);
                        w->getSeparatingNormal() = edgeVerts;
                        if (lenSq > hkRealEps)
                        {
                            w->getSeparatingNormal().normalize3();
                        }
                        else
                        {
                            w->getSeparatingNormal() = pointsOut->getSeparatingNormal();
                        }
                        w->getPosition().setAddMul4(i, w->getNormal(), capsBRadius - vert1);
                        w->setDistance(vert1 - tolVec);
                    }
                }
            }

        next_end:
            if (projPt == 1)
            {
                break;
            }
            i = hitPoint[1];
            fB = capsB[1];
            maxDist = contactPos - maxDist - crossVec;
            triEdge = edgeA - triEdge - crossVec;
            capsDir.setNeg4(capsDir);
            dB.setNeg4(dB);
            distSq++;
            projPt++;
            normLenSq = hkLineSegmentUtil::CLOSEST_POINT_IS_A_END | hkLineSegmentUtil::CLOSEST_POINT_IS_B_END;
        }
    }

    return dirB;
}

extern "C" hkResult hkCollideCapsuleUtilClostestPointCapsVsCaps(hkVector4 const * capsA, float capsARadius, hkVector4 const * capsB, float capsBRadius, float collisionTolerance, hkContactPoint & pointOut)
{
    hkVector4 dA;
    dA.setSub4(capsA[1], capsA[0]);

    hkVector4 dB;
    dB.setSub4(capsB[1], capsB[0]);

    hkLineSegmentUtil::ClosestLineSegLineSegResult result;
    int hitStatus = hkLineSegmentUtil::closestLineSegLineSeg(capsA[0], dA, capsB[0], dB, result);

    float radiusSum = capsARadius + capsBRadius;
    float distLimit = collisionTolerance + radiusSum;
    if (result.m_distanceSquared > distLimit * distLimit)
    {
        return HK_FAILURE;
    }

    float dist = hkMath::sqrt(result.m_distanceSquared);
    while (true)
    {
        if (hitStatus != 0)
        {
            if (result.m_distanceSquared > 0.0f)
            {
                pointOut.getSeparatingNormal() = result.m_aMinusB;
                break;
            }
        }
        else
        {
            hkVector4 cross;
            cross.setCross(dA, dB);
            float len2 = cross.lengthSquared3();
            if (len2 > hkRealEps)
            {
                if (cross.dot3(result.m_aMinusB) < 0.0f)
                {
                    cross.setNeg4(cross);
                }
                pointOut.getSeparatingNormal() = cross;
                break;
            }
        }
        hkVector4Util::calculatePerpendicularVector(dA, pointOut.getSeparatingNormal());
        break;
    }

    pointOut.getSeparatingNormal().normalize3();
    pointOut.getPosition().setAddMul4(result.m_closestPointA, pointOut.getNormal(), capsBRadius - dist);
    pointOut.setDistance(dist - radiusSum);
    return HK_SUCCESS;
}

extern "C" void hkCollideCapsuleUtilCapsVsTri(hkVector4 const * capsAPoints, float capsARadius, hkVector4 const * triVertices, float triBRadius, hkpCollideTriangleUtil::PointTriangleDistanceCache const & cache, float collisionTolerance, int searchManifold, hkContactPoint * points, hkpFeatureOutput * featuresOut)
{
    int capsDir;
    if (featuresOut != 0)
    {
        for (capsDir = 0; capsDir < 3; capsDir++)
        {
            featuresOut[capsDir].numFeatures = 0;
        }
    }

    hkTransform planeEquations;
    hkVector4 deltaA;
    hkCollideCapsuleUtil_calcTrianglePlaneDirections(triVertices, cache, planeEquations, deltaA);

    hkVector4 intersect[2];
    intersect[0].setSub4(capsAPoints[0], triVertices[0]);
    intersect[1].setSub4(capsAPoints[1], triVertices[0]);
    hkVector4Util::mul4xyz1Points(planeEquations, intersect, 2, intersect);

    float deltaB = capsARadius + triBRadius;
    float edgeA = deltaB + collisionTolerance;
    float edgeDir = hkRealMax;
    points[0].setDistance(edgeDir);
    points[1].setDistance(edgeDir);
    points[2].setDistance(edgeDir);

    hkVector4 sepVec;
    sepVec.setAll(edgeA);

    hkVector4Comparison vecA = sepVec.compareLessThan4(intersect[0]);
    hkVector4Comparison dirB = sepVec.compareLessThan4(intersect[1]);
    hkVector4Comparison dA;
    dA.setAnd(vecA, dirB);
    if (dA.anyIsSet() || (intersect[0](3) < -edgeA && intersect[1](3) < -edgeA))
    {
        return;
    }

    hkPadSpu<int> hitPoint[2];
    hitPoint[0] = intersect[0].compareLessThanZero4().getMask();
    hitPoint[1] = intersect[1].compareLessThanZero4().getMask();

    if ((hitPoint[0] ^ hitPoint[1]) & 1)
    {
        float w = intersect[0](3) / (intersect[0](3) - intersect[1](3));
        hkVector4 dotB;
        dotB.setInterpolate4(intersect[0], intersect[1], w);
        if (dotB.allLessThan3(hkVector4::getZero()))
        {
            hkContactPoint * maxDist = points + 1;
            maxDist->setDistance(-3.402820018375656e+38f);
            for (int tolVec = 0; tolVec < 2; tolVec++)
            {
                if ((hitPoint[tolVec] & hkVector4Comparison::MASK_XYZ) == hkVector4Comparison::MASK_XYZ)
                {
                    float normLenSq = -hkMath::fabs(intersect[tolVec](3)) - deltaB;
                    if (normLenSq > maxDist->getDistance())
                    {
                        if (hitPoint[tolVec] & hkVector4Comparison::MASK_W)
                        {
                            maxDist->getSeparatingNormal() = deltaA;
                            maxDist->getPosition().setAddMul4(capsAPoints[tolVec], deltaA, triBRadius - intersect[tolVec](3));
                        }
                        else
                        {
                            maxDist->getSeparatingNormal().setNeg4(deltaA);
                            maxDist->getPosition().setAddMul4(capsAPoints[tolVec], deltaA, -triBRadius - intersect[tolVec](3));
                        }
                        maxDist->setDistance(normLenSq);
                    }
                }
            }

            hkVector4 projPt;
            projPt.setSub4(intersect[1], intersect[0]);
            for (int triEdge = 0; triEdge < 3; triEdge++)
            {
                float ab = projPt(3);
                float dE = projPt(triEdge);
                float endB = ab * ab + dE * dE;
                float closestB = 1.0f / endB;
                float axisA = dE * intersect[0](3) - ab * intersect[0](triEdge);
                float crossVec = axisA * axisA * closestB;
                float pA = maxDist->getDistance() + deltaB;
                if (crossVec < pA * pA)
                {
                    float cross = dE * intersect[0](triEdge) + ab * intersect[0](3);
                    cross *= -closestB;
                    if (cross > -9.999999747378752e-05f && cross < 1.000100016593933f)
                    {
                        hkVector4 capsBDir;
                        planeEquations.getRotation().getRow(triEdge, capsBDir);
                        if (ab < 0.0f)
                        {
                            ab = -ab;
                            dE = -dE;
                        }
                        capsBDir.mul4(ab);
                        maxDist->getSeparatingNormal().setAddMul4(capsBDir, deltaA, -dE);
                        maxDist->getSeparatingNormal().normalize3();
                        hkVector4 axisB;
                        axisB.setInterpolate4(capsAPoints[0], capsAPoints[1], cross);
                        float segA = -hkMath::sqrt(crossVec);
                        maxDist->getPosition().setAddMul4(axisB, maxDist->getNormal(), triBRadius - segA);
                        maxDist->setDistance(segA - deltaB);
                    }
                }
            }

            for (int dirA = 0; dirA < 3; dirA++)
            {
                if (featuresOut != 0)
                {
                    featuresOut[dirA].numFeatures = 3;
                    featuresOut[dirA].featureIds[0] = 0;
                    featuresOut[dirA].featureIds[1] = 1;
                    featuresOut[dirA].featureIds[2] = 2;
                }
            }
            return;
        }
    }

    int dB = 0;
    hkVector4 localA;
    localA.setSub4(capsAPoints[1], capsAPoints[0]);
    hkContactPoint * bMinusA = points;
    bool vecB = false;

    if (((hitPoint[0] | hitPoint[1]) & hkVector4Comparison::MASK_XYZ) != hkVector4Comparison::MASK_XYZ)
    {
        if (searchManifold)
        {
            hkVector4 dotB[2];
            int maxDist = hitPoint[0] | hitPoint[1];
            int projPt;
            float normLenSq = collisionTolerance;
            points[0].setDistance(normLenSq);
            points[1].setDistance(normLenSq);
            points[2].setDistance(normLenSq);
            hkContactPoint triEdge;
            triEdge.getSeparatingNormal()(3) = hkRealMax;

            int ab;
            for (projPt = hkVector4Comparison::MASK_X, ab = 0; ab < 3; projPt = (hkVector4Comparison::MASK_X < hkVector4Comparison::MASK_Z) ? (projPt << 1) : (projPt >> 1), ab++)
            {
                if (projPt & maxDist)
                {
                    continue;
                }
                int crossVec = hkpCollideTriangleUtil::getNextModulo3(ab);
                int edgeB = hkpCollideTriangleUtil::getPrevModulo3(ab);
                dotB[0] = triVertices[crossVec];
                dotB[1] = triVertices[edgeB];
                int axisA = hkCollideCapsuleUtilManifoldCapsVsCaps(capsAPoints, capsARadius, dotB, triBRadius, points);
                if (featuresOut != 0)
                {
                    for (int pA = 0; pA < 3; pA++)
                    {
                        featuresOut[pA].featureIds[0] = static_cast<unsigned short>(crossVec);
                        if (axisA & (hkLineSegmentUtil::CLOSEST_POINT_IS_B_START | hkLineSegmentUtil::CLOSEST_POINT_IS_B_END))
                        {
                            featuresOut[pA].numFeatures = 1;
                        }
                        else
                        {
                            featuresOut[pA].numFeatures = 2;
                            featuresOut[pA].featureIds[1] = static_cast<unsigned short>(edgeB);
                        }
                    }
                }
                if (points[0].getSeparatingNormal()(3) > triEdge.getSeparatingNormal()(3))
                {
                    points[0] = triEdge;
                }
                else
                {
                    triEdge = points[0];
                }
            }
            return;
        }
        else
        {
            vecB = true;
            goto edge_loop;
        }
    }

    for (; dB < 2; bMinusA++, dB++)
    {
        if ((hitPoint[dB] & hkVector4Comparison::MASK_XYZ) == hkVector4Comparison::MASK_XYZ)
        {
            if (hitPoint[dB] & hkVector4Comparison::MASK_W)
            {
                bMinusA->getPosition().setAddMul4(capsAPoints[dB], deltaA, -triBRadius - intersect[dB](3));
                bMinusA->getSeparatingNormal().setNeg4(deltaA);
                bMinusA->setDistance(-intersect[dB](3) - deltaB);
            }
            else
            {
                bMinusA->getPosition().setAddMul4(capsAPoints[dB], deltaA, triBRadius - intersect[dB](3));
                bMinusA->getSeparatingNormal() = deltaA;
                bMinusA->setDistance(intersect[dB](3) - deltaB);
            }
            if (featuresOut != 0)
            {
                featuresOut[dB].numFeatures = 3;
                featuresOut[dB].featureIds[0] = 0;
                featuresOut[dB].featureIds[1] = 1;
                featuresOut[dB].featureIds[2] = 2;
            }
        }
        else
        {
        edge_loop:
        for (int dotB = hkVector4Comparison::MASK_X, maxDist = 0; maxDist < 3; dotB = (hkVector4Comparison::MASK_X < hkVector4Comparison::MASK_Z) ? (dotB << 1) : (dotB >> 1), maxDist++)
        {
            if (!vecB)
            {
                if (hitPoint[dB] & dotB)
                {
                    continue;
                }
            }
            else
            {
                if ((hitPoint[0] & hitPoint[1]) & dotB)
                {
                    continue;
                }
            }

            int tolVec = hkpCollideTriangleUtil::getNextModulo3(maxDist);
            int fB = hkpCollideTriangleUtil::getPrevModulo3(maxDist);
            hkVector4 const & projPt = triVertices[tolVec];
            hkVector4 triEdge;
            triEdge.setSub4(triVertices[fB], projPt);

            hkLineSegmentUtil::ClosestLineSegLineSegResult segDir;
            int ab = hkLineSegmentUtil::closestLineSegLineSeg(capsAPoints[0], localA, projPt, triEdge, segDir);
            if (featuresOut != 0)
            {
                featuresOut[dB].featureIds[0] = static_cast<unsigned short>(tolVec);
                if (ab & (hkLineSegmentUtil::CLOSEST_POINT_IS_B_START | hkLineSegmentUtil::CLOSEST_POINT_IS_B_END))
                {
                    featuresOut[dB].numFeatures = 1;
                }
                else
                {
                    featuresOut[dB].numFeatures = 2;
                    featuresOut[dB].featureIds[1] = static_cast<unsigned short>(fB);
                }
            }

            float normLenSq = bMinusA->getDistance() + deltaB;
            if (segDir.m_distanceSquared < normLenSq * normLenSq)
            {
                if (ab & (1 << dB))
                {
                    if (vecB)
                    {
                        dB = 1;
                    }
                    else
                    {
                        continue;
                    }
                }

                hkVector4 crossVec;
                if (ab == 0)
                {
                    crossVec.setCross(localA, triEdge);
                }
                else if (segDir.m_distanceSquared <= 1.4210854715202004e-14f)
                {
                    planeEquations.getRotation().getRow(maxDist, segDir.m_aMinusB);
                    crossVec.setCross(localA, triEdge);
                    if (crossVec.lengthSquared3() <= 1.4210854715202004e-14f)
                    {
                        crossVec = segDir.m_aMinusB;
                    }
                }
                else
                {
                    crossVec = segDir.m_aMinusB;
                }

                crossVec.normalize3();
                float axisA = crossVec.dot3(segDir.m_aMinusB);
                if (axisA < 0.0f)
                {
                    axisA = -axisA;
                    crossVec.setNeg4(crossVec);
                }
                bMinusA->getPosition().setAddMul4(segDir.m_closestPointA, crossVec, triBRadius - axisA);
                bMinusA->getSeparatingNormal() = crossVec;
                bMinusA->setDistance(axisA - deltaB);
                continue;
            }
        }
        }
        if (vecB)
        {
            break;
        }
    }

done:
    return;
}

void hkCollideCapsuleUtil_calcTrianglePlaneDirections(hkVector4 const * tri, hkpCollideTriangleUtil::PointTriangleDistanceCache const & cache, hkTransform & planeEquationsOut, hkVector4 & normalOut)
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
