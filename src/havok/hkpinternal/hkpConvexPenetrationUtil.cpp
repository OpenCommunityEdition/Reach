#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD

/* ---------- headers */

#include "havok\hkpinternal\hkpConvexPenetrationUtil.h"

#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCollideTriangleUtil.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkpinternal/hkpCvxCvxDistByHeuristicSampling.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Collide\\Gjk\\Penetration\\hkpConvexPenetrationUtil.cpp"

/* ---------- definitions */

/* ---------- prototypes */

float rand01(int seed);
void randomVector(int seed, float min, float max, hkVector4 & v);

/* ---------- globals */

/* ---------- public code */

void hkpConvexPenetrationUtil::codeBegin()
{
}

void hkpConvexPenetrationUtil::findBestProjection(
    hkVector4 const & direction, hkVector4 const & origin, hkpWingedEdge::Vertex & bestVertex, float & bestDistance)
{
    hkVector4 nDir;
    nDir.setNeg4(direction);

    hkpWingedEdge::Vertex vertexPos;
    getPointForSimplex(direction, vertexPos);

    hkpWingedEdge::Vertex * outV = &bestVertex;
    getPointForSimplex(nDir, *outV);

    hkVector4 d1;
    d1.setSub4(vertexPos.m_minkowski, origin);
    float lenPos = d1.dot3(direction);

    hkVector4 delta2;
    delta2.setSub4(outV->m_minkowski, origin);
    float dist2 = delta2.dot3(nDir);

    if (lenPos >= dist2)
    {
        bestVertex = vertexPos;
        bestDistance = lenPos;
    }
    else
    {
        bestDistance = dist2;
    }
}

void hkpConvexPenetrationUtil::getPointForSimplex(hkVector4 const & direction, hkpWingedEdge::Vertex & vertex)
{
    m_shapeA->getSupportingVertex(direction, vertex.m_a);

    hkVector4 negDir;
    negDir.setNeg4(direction);

    hkVector4 dirB;
    dirB._setRotatedInverseDir(m_aTb.getRotation(), negDir);

    m_shapeB->getSupportingVertex(dirB, vertex.m_b);

    hkVector4 bInA;
    bInA._setTransformedPos(m_aTb, vertex.m_b);

    vertex.m_minkowski.setSub4(vertex.m_a, bInA);
}

void hkpConvexPenetrationUtil::addPointToSimplex(hkpWingedEdge::Vertex const & vertex)
{
    int ss = m_simplexSize;
#line 261
    HK_ASSERT(0x18ba4cd1, ss < 4);
    m_simplex[ss] = vertex.m_minkowski;
    m_simplexA[ss] = vertex.m_a;
    m_simplexB[ss] = vertex.m_b;
    m_simplexSize = ss + 1;
}

hkResult hkpConvexPenetrationUtil::tryToExpandPolytope(
    hkpWingedEdge & edge, hkpWingedEdge::Triangle * triangle, hkpWingedEdge::Vertex * vertex, hkpGskStatus & status)
{
    hkVector4 test;
    {
        hkRotation basis;
        basis.getColumn(0).setSub4(vertex->m_minkowski, triangle->m_edge[0].m_vertex->m_minkowski);
        basis.getColumn(1).setSub4(vertex->m_minkowski, triangle->m_edge[1].m_vertex->m_minkowski);
        basis.getColumn(2).setSub4(vertex->m_minkowski, triangle->m_edge[2].m_vertex->m_minkowski);
        test.setRotatedInverseDir(basis, triangle->m_normal);
    }
    if (test.compareLessThan4(m_tolerance).anyIsSet(hkVector4Comparison::Mask(14)))
    {
        status = HK_GSK_OK;
        return HK_FAILURE;
    }
    {
        hkPadSpu<int> numEdges(0);
        {
            hkPadSpu<hkpWingedEdge::Edge *> firstEdge;
            hkpWingedEdge::WingedEdgeStatus findStatus = edge.findVisibilityBoundaryEdges(triangle, vertex->m_minkowski, numEdges, firstEdge);
            if (findStatus != hkpWingedEdge::HK_WINGED_EDGE_OK)
            {
                status = HK_GSK_DEGENERATE;
                return HK_FAILURE;
            }
            if (edge.numFreeTriangles() < numEdges)
            {
                status = HK_GSK_MAX_ITERATIONS_EXCEEDED;
                return HK_FAILURE;
            }
            hkpWingedEdge::WingedEdgeStatus patchStatus = edge.patchInBoundaryToPointOfViewExpansion(numEdges, firstEdge, vertex);
            if (patchStatus != hkpWingedEdge::HK_WINGED_EDGE_OK)
            {
                status = HK_GSK_DEGENERATE;
                return HK_FAILURE;
            }
        }
    }
    return HK_SUCCESS;
}

void hkpConvexPenetrationUtil::convertResultToFeature(
    hkpWingedEdge & edge, hkpWingedEdge::Triangle * triangle, hkpGskOut & out)
{
    hkPadSpu<float> bary[3];
    int i;
    for (i = 0; i < 10; ++i)
    {
        m_simplex[0] = triangle->m_edge[0].m_vertex->m_minkowski;
        m_simplex[1] = triangle->m_edge[1].m_vertex->m_minkowski;
        m_simplex[2] = triangle->m_edge[2].m_vertex->m_minkowski;

        hkpCollideTriangleUtil::calcBarycentricCoordinates(
            hkVector4::getZero(), m_simplex[0], m_simplex[1], m_simplex[2], bary);

        if (bary[0] < 0.0f || bary[1] < 0.0f || bary[2] < 0.0f)
        {
            triangle = edge.findTriangleNearestOrigin(triangle);
            continue;
        }
        break;
    }

    hkpWingedEdge::Vertex * v0 = triangle->m_edge[0].m_vertex;
    m_simplexA[0] = v0->m_a;
    m_simplexB[0] = v0->m_b;

    hkpWingedEdge::Vertex * v1 = triangle->m_edge[1].m_vertex;
    m_simplexA[1] = v1->m_a;
    m_simplexB[1] = v1->m_b;

    hkpWingedEdge::Vertex * v2 = triangle->m_edge[2].m_vertex;
    m_simplexA[2] = v2->m_a;
    m_simplexB[2] = v2->m_b;

    m_simplexSize = 3;
    {
        hkVector4 pointA;
        pointA.setMul4(bary[0].val(), m_simplexA[0]);
        pointA.addMul4(bary[1].val(), m_simplexA[1]);
        pointA.addMul4(bary[2].val(), m_simplexA[2]);

        out.m_pointA = pointA;
    }
    out.m_distance = -triangle->m_distance;
    out.m_normal.setNeg4(triangle->m_normal);
}

hkBool hkpConvexPenetrationUtil::case0To1(hkpGskOut & out)
{
    float distSq = m_aTb.getTranslation().lengthSquared3();
    hkVector4 dir;
    dir.setNeg4(m_aTb.getTranslation());
    if (distSq <= m_toleranceSquared)
    {
        dir = hkTransform::getIdentity().getColumn(1);
    }

    hkpWingedEdge::Vertex v;
    getPointForSimplex(dir, v);
    addPointToSimplex(v);

    if (m_simplex[0].lengthSquared3() <= m_toleranceSquared)
    {
        out.m_distance = m_simplex[0].length3();
        out.m_normal = dir;
        out.m_pointA = v.m_a;
        return true;
    }
    else
    {
        return false;
    }
}

void hkpConvexPenetrationUtil::case1To2()
{
    hkVector4 * p0 = &m_simplex[0];
    hkpWingedEdge::Vertex posVertex;
    getPointForSimplex(*p0, posVertex);

    hkVector4 vec1;
    vec1.setSub4(posVertex.m_minkowski, m_simplex[0]);
    float proj2 = vec1.lengthSquared3();

    hkVector4 negD;
    negD.setNeg4(*p0);
    hkpWingedEdge::Vertex p2;
    getPointForSimplex(negD, p2);

    hkVector4 diffB;
    diffB.setSub4(p2.m_minkowski, m_simplex[0]);
    float len2 = diffB.lengthSquared3();

    if (proj2 >= len2)
    {
        addPointToSimplex(posVertex);
    }
    else
    {
        addPointToSimplex(p2);
    }
}

void hkpConvexPenetrationUtil::case2To3()
{
    hkVector4 segment;
    segment.setSub4(m_simplex[0], m_simplex[1]);

    hkVector4 a0;
    hkVector4Util::calculatePerpendicularVector(segment, a0);

    hkVector4 crossAxis;
    crossAxis.setCross(segment, a0);

    a0.normalize3();
    crossAxis.normalize3();

    hkpWingedEdge::Vertex v0;
    float dist1;
    findBestProjection(a0, m_simplex[0], v0, dist1);

    hkpWingedEdge::Vertex v1;
    float distB;
    findBestProjection(crossAxis, m_simplex[0], v1, distB);

    if (dist1 > distB)
    {
        addPointToSimplex(v0);
    }
    else
    {
        addPointToSimplex(v1);
    }
}

hkResult hkpConvexPenetrationUtil::case3To4(hkVector4 const & normal)
{
    float bestDist;
    {
        hkpWingedEdge::Vertex v;
        findBestProjection(normal, m_simplex[0], v, bestDist);

        if (bestDist < m_tolerance(0))
        {
            return HK_FAILURE;
        }

        addPointToSimplex(v);
        return HK_SUCCESS;
    }
}

hkResult hkpConvexPenetrationUtil::builtTetrahedron(hkpGskOut & out, hkpGskStatus & status)
{
    int lastStep = -1;
    hkVector4 planeN;
    switch (m_simplexSize)
    {
    case 0:
    case0:
        if (case0To1(out))
        {
            status = HK_GSK_OK;
            return HK_FAILURE;
        }
        lastStep = 0;

    case 1:
    case1:
        if (m_simplex[0].lengthSquared3() <= m_toleranceSquared)
        {
            if (lastStep < 0)
            {
                m_simplexSize = 0;
                goto case0;
            }
            status = HK_GSK_DEGENERATE;
            return HK_FAILURE;
        }
        lastStep = 1;
        case1To2();

    case 2:
    case2:
        {
            hkVector4 line;
            line.setSub4(m_simplex[0], m_simplex[1]);
            if (line.lengthSquared3() <= m_toleranceSquared)
            {
                if (lastStep < 1)
                {
                    m_simplexSize = 1;
                    goto case1;
                }
                else
                {
                    status = HK_GSK_DEGENERATE;
                    return HK_FAILURE;
                }
            }
        }
        lastStep = 2;
        case2To3();

    case 3:
    case3:
        {
            hkVector4 ab;
            ab.setSub4(m_simplex[0], m_simplex[1]);
            hkVector4 ed2;
            ed2.setSub4(m_simplex[1], m_simplex[2]);
            planeN.setCross(ab, ed2);
            if (planeN.lengthSquared3() == 0.0f)
            {
                if (lastStep < 2)
                {
                    m_simplexSize = 2;
                    goto case2;
                }
                else
                {
                    out.m_distance = 0.0f;
                    hkVector4 colEdge;
                    colEdge.setSub4(m_simplex[0], m_simplex[1]);
                    hkVector4Util::calculatePerpendicularVector(colEdge, out.m_normal);
                    out.m_normal.normalize3();

                    hkVector4 v0Abs;
                    v0Abs.setAbs4(m_simplex[0]);
                    hkVector4 absB;
                    absB.setAbs4(m_simplex[1]);
                    float sum0 = v0Abs.horizontalAdd3();
                    float dist1 = v0Abs.horizontalAdd3();
                    float lambda = sum0 / (sum0 + dist1 + 1.1920929e-7f);
                    out.m_pointA.setInterpolate4(m_simplexA[0], m_simplexA[1], lambda);
                    status = HK_GSK_OK;
                    return HK_FAILURE;
                }
            }
            lastStep = 3;
            planeN.normalize3();
            if (case3To4(planeN) == HK_FAILURE)
            {
                out.m_distance = 0.0f;
                out.m_normal = planeN;
                hkPadSpu<float> baryC[3];
                hkpCollideTriangleUtil::calcBarycentricCoordinates(
                    hkVector4::getZero(), m_simplex[0], m_simplex[1], m_simplex[2], baryC);
                hkVector4 ptOutA;
                ptOutA.setMul4(baryC[0].val(), m_simplexA[0]);
                ptOutA.addMul4(baryC[1].val(), m_simplexA[1]);
                ptOutA.addMul4(baryC[2].val(), m_simplexA[2]);
                out.m_pointA = ptOutA;
                status = HK_GSK_OK;
                return HK_FAILURE;
            }
        }

    case 4:
        {
            hkVector4 segA;
            segA.setSub4(m_simplex[0], m_simplex[1]);
            hkVector4 eC;
            eC.setSub4(m_simplex[1], m_simplex[2]);
            planeN.setCross(segA, eC);
            hkVector4 edge3;
            edge3.setSub4(m_simplex[3], m_simplex[0]);
            float nLenSq = planeN.lengthSquared3();
            float dotProd = edge3.dot3(planeN);
            if (dotProd * dotProd <= m_toleranceSquared * nLenSq)
            {
                if (lastStep < 3)
                {
                    m_simplexSize = 3;
                    goto case3;
                }
                else
                {
                    status = HK_GSK_DEGENERATE;
                    return HK_FAILURE;
                }
            }
            lastStep = 4;
        }
        break;

    default:
#line 559
        HK_ASSERT2(0x3bbe77d2, 0, "Invalid m_simplex, it is logically currupt, m_simplexSize must be less than 5!");
        status = HK_GSK_DEGENERATE;
        return HK_FAILURE;
    }

    status = HK_GSK_OK;
    return HK_SUCCESS;
}

hkpGskStatus hkpConvexPenetrationUtil::calculatePenetrationDepth(hkpGskOut & out)
{
    hkpGskStatus status;
    while (1)
    {
        status = HK_GSK_OK;
        hkResult res = builtTetrahedron(out, status);
        if (res == HK_FAILURE)
        {
            if (status != HK_GSK_DEGENERATE)
            {
                return status;
            }
        }
        else
        {
            hkpWingedEdge edge;
            edge.init(m_simplexA, m_simplexB, m_simplex);
            hkpWingedEdge::Triangle * triangle;
            while (1)
            {
                triangle = edge.findTriangleOnNearestPlane();
                hkResult expandRes;
                {
                    hkpWingedEdge::Vertex * vertex = edge.allocateVertex();
                    getPointForSimplex(triangle->m_normal, *vertex);
                    expandRes = tryToExpandPolytope(edge, triangle, vertex, status);
                }
                if (expandRes == HK_FAILURE)
                {
                    break;
                }
                if (!edge.hasFreeVertex())
                {
                    status = HK_GSK_MAX_ITERATIONS_EXCEEDED;
                    break;
                }
            }
            if (status != HK_GSK_DEGENERATE)
            {
                convertResultToFeature(edge, triangle, out);
                return status;
            }
        }
        if (status == HK_GSK_DEGENERATE)
        {
            m_numAttempts = m_numAttempts + 1;
            if (m_numAttempts == 1)
            {
                m_simplexSize = 1;
            }
            else if (m_numAttempts < 20)
            {
                m_simplexSize = 0;
                hkVector4 offset;
                randomVector(m_numAttempts, -1e-4f, 1e-4f, offset);
                offset.add4(m_aTb.getTranslation());
                m_aTb.setTranslation(offset);
            }
            else
            {
                return status;
            }
        }
    }
}

void randomVector(int seed, float min, float max, hkVector4 & v)
{
    v(0) = (rand01(seed) + min) * (max - min);
    v(1) = (rand01(seed) + min) * (max - min);
    v(2) = (rand01(seed) + min) * (max - min);
}

float rand01(int seed)
{
    int const a = 1103515245;
    int const c = 12345;
    int const m = 2147483647;
    seed = (a * seed + c) & m;
    return float(seed) / 2147483648.0f;
}

void hkpConvexPenetrationUtil::codeEnd()
{
}

hkpGskStatus hkCalculatePenetrationDepth(
    hkpConvexShape const * shapeA,
    hkpConvexShape const * shapeB,
    hkTransform const & aTb,
    float tolerance,
    hkpCdVertex * simplexA,
    hkpCdVertex * simplexB,
    hkVector4 * simplex,
    int simplexSize,
    hkpGskOut & out)
{
    HK_MONITOR_TIMER("TtPenetration");
    hkTimeFunctionHelper timer;

    hkpConvexPenetrationUtil util;
    util.init(shapeA, shapeB, aTb, tolerance, simplexA, simplexB, simplex, simplexSize);
    hkpGskStatus status = util.calculatePenetrationDepth(out);
    if (status == HK_GSK_DEGENERATE)
    {
        hkCvxCvxDistByHeuristicSampling(shapeA, shapeB, aTb, simplexA, simplexB, out);
        status = HK_GSK_FAILED;
    }
    return status;
}

hkResult hkCalcMultiPenetrationDepth(
    hkTransform const & worldFromA,
    hkpConvexShape const * shapeA,
    hkpConvexShape const ** shapesB,
    int numShapesB,
    hkTransform const & aTb,
    hkContactPoint ** contactPoints)
{
    hkLocalBuffer<hkCalcMultiPenetrationDepthWork> workBuf(numShapesB, HK_NULL);

    int validCount = 0;
    for (int i = 0; i < numShapesB; ++i)
    {
        hkCalcMultiPenetrationDepthWork & slot = workBuf[validCount];
        slot.m_shapeB = shapesB[i];
        slot.m_contactPoint = contactPoints[i];
        slot.m_util.init(shapeA, shapesB[i], aTb, 1e-4f, slot.m_simplexA, slot.m_simplexB, slot.m_simplex, 0);

        hkpGskOut tmpOut;
        hkpGskStatus stat;
        hkResult ret = slot.m_util.builtTetrahedron(tmpOut, stat);
        if (ret == HK_FAILURE)
        {
            --numShapesB;
            continue;
        }
        else
        {
            ++validCount;
        }
        slot.m_edge.init(slot.m_simplexA, slot.m_simplexB, slot.m_simplex);
    }

    if (numShapesB > 2)
    {
        numShapesB = 2;
    }

    if (numShapesB < 2)
    {
        return HK_FAILURE;
    }

    hkpGskStatus pairStatus[2] = { HK_GSK_OK, HK_GSK_OK };
    hkVector4 norm;

    while (1)
    {
        hkpWingedEdge::find2ClosestMultiTriangles(
            workBuf[0].m_edge, workBuf[1].m_edge, norm, workBuf[0].m_closestTriangle, workBuf[1].m_closestTriangle);

        bool changed = false;
        for (int idx = 0; idx < numShapesB; ++idx)
        {
            hkCalcMultiPenetrationDepthWork & wItem = workBuf[idx];
            if (pairStatus[idx] == HK_GSK_MAX_ITERATIONS_EXCEEDED || wItem.m_edge.hasFreeVertex())
            {
                continue;
            }

            hkpWingedEdge::Vertex * allocVert = wItem.m_edge.allocateVertex();
            wItem.m_util.getPointForSimplex(wItem.m_closestTriangle->m_normal, *allocVert);
            hkResult tryRes = wItem.m_util.tryToExpandPolytope(wItem.m_edge, wItem.m_closestTriangle, allocVert, pairStatus[idx]);
            if (tryRes == HK_FAILURE)
            {
                if (pairStatus[idx] == HK_GSK_DEGENERATE)
                {
                    return HK_FAILURE;
                }
                continue;
            }
            changed = true;
        }
        if (!changed)
        {
            break;
        }
    }

    {
        hkVector4 invNormal;
        invNormal.setNeg4(norm);
        float multiDist = -norm(3);
        float fRadA = shapeA->getRadius();

        for (int index = 0; index < numShapesB; ++index)
        {
            hkCalcMultiPenetrationDepthWork & wCur = workBuf[index];
            hkpGskOut tmpOut;
            wCur.m_util.convertResultToFeature(wCur.m_edge, wCur.m_closestTriangle, tmpOut);
            wCur.m_contactPoint->getSeparatingNormal()._setRotatedDir(worldFromA.getRotation(), invNormal);
            hkVector4 worldPos;
            worldPos._setTransformedPos(worldFromA, tmpOut.m_pointA);
            float shapeBRadius = wCur.m_shapeB->getRadius();
            wCur.m_contactPoint->setPosition(worldPos);
            wCur.m_contactPoint->setDistance((multiDist - fRadA) - shapeBRadius);
        }
    }

    return HK_SUCCESS;
}

/* ---------- private code */

/* ---------- reverse engineering */
