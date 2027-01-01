/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpinternal\hkpWingedEdge.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMath.h"
#include "havok\hkbase\hkMathTypes.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Collide\\Gjk\\Penetration\\hkpWingedEdge.cpp"

/* ---------- constants */

#ifndef HK_REAL_MAX
#define HK_REAL_MAX 3.40282e+38f
#endif

#ifndef HK_REAL_EPSILON
#define HK_REAL_EPSILON 1.1920929e-7f
#endif

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpWingedEdge::codeBegin()
{
}

hkpWingedEdge::WingedEdgeStatus hkpWingedEdge::findVisibleTriangles(
    Triangle * t,
    hkVector4 const & viewPoint,
    hkPadSpu<int> & numBoundaryEdgesOut,
    hkPadSpu<Edge *> & oneEdgeOut)
{
    WingedEdgeStatus status = HK_WINGED_EDGE_OK;
    Triangle * tri = t;
    for (int i = 0; i < 3; i++)
    {
        Triangle * nt;
        Triangle::TriangleState tstate;
        Edge * inEdge = tri->m_edge[i].m_neighbour;
        nt = inEdge->m_triangle;
        tstate = nt->m_state;
        if (tstate == Triangle::HK_NOT_VISITED)
        {
            tstate = nt->calcStateAndUpdateTolerance(viewPoint, m_visibilityTolerance, m_minVisibilityDistance);
            nt->m_state = tstate;
            if (tstate == Triangle::HK_VISIBLE)
            {
                status = findVisibleTriangles(nt, viewPoint, numBoundaryEdgesOut, oneEdgeOut);
                if (status == HK_WINGED_EDGE_NO_FREE_TRIANGLES)
                {
                    break;
                }
            }
            else if (tstate == Triangle::HK_UNDECIDED)
            {
                status = HK_WINGED_EDGE_NO_FREE_TRIANGLES;
                break;
            }
        }
#line 60
        HK_ASSERT(0xf0435676, tstate == nt->m_state);
        if (tstate == Triangle::HK_BOUNDARY)
        {
            inEdge->m_vertex->m_edge = inEdge;
            numBoundaryEdgesOut = numBoundaryEdgesOut + 1;
            oneEdgeOut = inEdge;
        }
    }

    tri->m_distance = HK_REAL_MAX;
#line 74
    if (!(HK_WINGED_EDGE_TRIANGLE_LIMIT > m_numFreeTriangles) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x7910923c, "HK_WINGED_EDGE_TRIANGLE_LIMIT > m_numFreeTriangle", __FILE_HAVOK__, __LINE__)) { __debugbreak(); }
    if (m_numFreeTriangles >= HK_WINGED_EDGE_TRIANGLE_LIMIT)
    {
        return HK_WINGED_EDGE_NO_FREE_TRIANGLES;
    }
    m_freeTriangles[m_numFreeTriangles] = tri;
    m_numFreeTriangles = m_numFreeTriangles + 1;
    return status;
}

void hkpWingedEdge::allocateTriangles(int numTriangles, Triangle ** trianglesOut)
{
    int outIndex = 0;
    int freeIndex = m_numFreeTriangles - 1;
    while (numTriangles != 0 && freeIndex >= 0)
    {
        trianglesOut[outIndex] = m_freeTriangles[freeIndex];
        outIndex++;
        m_numFreeTriangles = m_numFreeTriangles - 1;
        numTriangles--;
        freeIndex--;
    }

    for (int i = 0; i < numTriangles; i++)
    {
#line 109
        HK_ASSERT(0x1e5cfafd, HK_WINGED_EDGE_TRIANGLE_LIMIT > m_numTriangles);
        Triangle * nt = &m_triangles[m_numTriangles];
        m_numTriangles = m_numTriangles + 1;
        trianglesOut[outIndex] = nt;
        outIndex++;
    }
}

hkpWingedEdge::WingedEdgeStatus hkpWingedEdge::initializePolytopeExpansion(
    Triangle ** triangles,
    int numTriangles,
    Edge * startEdge,
    Vertex *& newVertex)
{
    Edge * beginEdge = startEdge;
    Edge * currentEdge = startEdge;
    for (int i = 0; i < numTriangles; i++)
    {
        if (currentEdge == HK_NULL)
        {
#line 151
            HK_WARN(0x57333157, "Numerical instable problem detected, using backup algorithm");
            return HK_WINGED_EDGE_NO_FREE_TRIANGLES;
        }
        Triangle * curTri = triangles[i];
        Triangle * nt;
        if (i + 1 < numTriangles)
        {
            nt = triangles[i + 1];
        }
        else
        {
            nt = triangles[0];
        }

        curTri->m_edge[0].m_triangle = curTri;
        curTri->m_edge[0].m_next = &curTri->m_edge[1];
        curTri->m_edge[1].m_triangle = curTri;
        curTri->m_edge[1].m_next = &curTri->m_edge[2];
        curTri->m_edge[2].m_triangle = curTri;
        curTri->m_edge[2].m_next = &curTri->m_edge[0];

        Vertex * p0Ref = currentEdge->m_next->m_vertex;
        Vertex * newV1 = currentEdge->m_vertex;
        Vertex * vertex2 = newVertex;

        curTri->m_edge[0].m_vertex = p0Ref;
        curTri->m_edge[1].m_vertex = newV1;
        curTri->m_edge[2].m_vertex = vertex2;

        currentEdge->m_neighbour = &curTri->m_edge[0];
        curTri->m_edge[0].m_neighbour = currentEdge;

        nt->m_edge[1].m_neighbour = &curTri->m_edge[2];
        curTri->m_edge[2].m_neighbour = &nt->m_edge[1];

        if (curTri->calculateTriangleDataWithCheck(p0Ref->m_minkowski, newV1->m_minkowski, vertex2->m_minkowski) == HK_FAILURE)
        {
            return HK_WINGED_EDGE_NO_FREE_TRIANGLES;
        }

        Edge * nextEdge = currentEdge->m_next->m_vertex->m_edge;
        currentEdge->m_next->m_vertex->m_edge = HK_NULL;
        currentEdge = nextEdge;
    }

    resetTriangleAndVertexStates();
    if (beginEdge != currentEdge)
    {
#line 209
        HK_WARN(0x145de132, "Inconsistent boundary edge chain, using backup algorithm");
        return HK_WINGED_EDGE_NO_FREE_TRIANGLES;
    }
    return HK_WINGED_EDGE_OK;
}

hkpWingedEdge::WingedEdgeStatus hkpWingedEdge::patchInBoundaryToPointOfViewExpansion(
    int chainLength,
    Edge * startEdge,
    Vertex * newVertex)
{
    validate();
#line 219
    HK_ASSERT(0xf032dedf, chainLength <= HK_WINGED_EDGE_TRIANGLE_LIMIT);
    Triangle * triangles[HK_WINGED_EDGE_TRIANGLE_LIMIT];
    allocateTriangles(chainLength, triangles);
    WingedEdgeStatus status = initializePolytopeExpansion(triangles, chainLength, startEdge, newVertex);
    if (status == HK_WINGED_EDGE_OK)
    {
        validate();
    }
    return status;
}

void hkpWingedEdge::addTetrahedron()
{
    m_numTriangles = 4;
    hkUint8 const sv = sizeof(Vertex);
    hkUint8 const st = sizeof(Triangle);
    hkUint8 const se = sizeof(Edge);
    static int const initData[12 * 3] =
    {
        0 * sv, 2 * st, 2 * se,
        2 * sv, 3 * st, 0 * se,
        1 * sv, 1 * st, 0 * se,
        0 * sv, 0 * st, 2 * se,
        1 * sv, 3 * st, 2 * se,
        3 * sv, 2 * st, 0 * se,
        0 * sv, 1 * st, 2 * se,
        3 * sv, 3 * st, 1 * se,
        2 * sv, 0 * st, 0 * se,
        1 * sv, 0 * st, 1 * se,
        2 * sv, 2 * st, 1 * se,
        3 * sv, 1 * st, 1 * se
    };
    int const * data = initData;
    Triangle * triEnd = &m_triangles[m_numTriangles];
    for (Triangle * t = m_triangles; t != triEnd; t++)
    {
        t->m_state = Triangle::HK_NOT_VISITED;
        t->m_edge[0].m_next = &t->m_edge[1];
        t->m_edge[1].m_next = &t->m_edge[2];
        t->m_edge[2].m_next = &t->m_edge[0];
        for (Edge * e = t->m_edge; e < &t->m_edge[3]; e++)
        {
            e->m_triangle = t;
            e->m_vertex = hkAddByteOffset(m_vertices, data[0]);
            Triangle * ot = hkAddByteOffset(m_triangles, data[1]);
            e->m_neighbour = hkAddByteOffset(ot->m_edge, data[2]);
            data += 3;
        }
    }

    m_triangles[3].calculateTriangleData();
    hkVector4 vec;
    vec.setSub4(m_vertices[0].m_minkowski, m_vertices[1].m_minkowski);
    float dotN = vec.dot3(m_triangles[3].m_normal);
    {
        Triangle * face2;
        Triangle * secondFace;
        Triangle * curTri;
        Triangle * currTri;
        Triangle * nextTriangle;
        int k;
        Vertex * pt1;
        Vertex * vertexA;
        if (dotN > 0.0f)
        {
            currTri = &m_triangles[0];
            curTri = &m_triangles[1];
            face2 = &m_triangles[2];
            secondFace = &m_triangles[3];
            pt1 = &m_vertices[1];
            face2->m_edge[0].m_vertex = pt1;
            curTri->m_edge[0].m_vertex = pt1;
            currTri->m_edge[0].m_vertex = pt1;
            vertexA = &m_vertices[0];
            secondFace->m_edge[0].m_vertex = vertexA;
            curTri->m_edge[1].m_vertex = vertexA;
            currTri->m_edge[2].m_vertex = vertexA;
        }
        nextTriangle = m_triangles;
        for (k = 3; k >= 0; k--)
        {
            nextTriangle->calculateTriangleData();
            nextTriangle++;
        }
    }
    validate();
}

void hkpWingedEdge::Triangle::calculateTriangleData()
{
    hkVector4 const & originPt = m_edge[0].m_vertex->m_minkowski;
    hkVector4 const & ptOne = m_edge[1].m_vertex->m_minkowski;
    hkVector4 const & vertex2 = m_edge[2].m_vertex->m_minkowski;
    hkVector4 e0;
    e0.setSub4(originPt, ptOne);
    hkVector4 e1;
    e1.setSub4(ptOne, vertex2);
    m_normal.setCross(e0, e1);
    m_normal.normalize3();
    hkVector4 const & refV0 = m_edge[0].m_vertex->m_minkowski;
    hkVector4 const & n = m_normal;
    m_distance = n.dot3(refV0);
}

hkResult hkpWingedEdge::Triangle::calculateTriangleDataWithCheck(hkVector4 const & v0, hkVector4 const & v1, hkVector4 const & v2)
{
    hkVector4 e0;
    e0.setSub4(v0, v1);
    hkVector4 e1;
    e1.setSub4(v1, v2);
    hkVector4 c;
    c.setCross(e0, e1);
    float l2 = c.lengthSquared3();
    if (l2 == 0.0f)
    {
        return HK_FAILURE;
    }
    c.normalize3();
    m_distance = c.dot3(v0);
    m_normal = c;
    return HK_SUCCESS;
}

void hkpWingedEdge::codeEnd()
{
}

void hkpWingedEdge::resetTriangleAndVertexStates()
{
    for (int i = 0; i < m_numTriangles; i++)
    {
        m_triangles[i].m_state = Triangle::HK_NOT_VISITED;
    }
    for (int i = 0; i < m_numVertices; i++)
    {
        m_vertices[i].m_edge = HK_NULL;
    }
}

hkpWingedEdge::Triangle * hkpWingedEdge::findTriangleNearestOrigin(Triangle * startTriangle)
{
    validate();
    resetTriangleAndVertexStates();
    Triangle * face = startTriangle;
    Edge * prevE = HK_NULL;
    hkBool atEnd = false;
    hkBool visited = false;
    while (!atEnd && !visited)
    {
        face->m_state = Triangle::HK_INVISIBLE;
        int i;
        for (i = 0; i < 3; i++)
        {
            if (&face->m_edge[i] != prevE)
            {
                hkVector4 const & vOff = face->m_edge[i].m_vertex->m_minkowski;
                hkVector4 const & vertexB = face->m_edge[i].m_next->m_vertex->m_minkowski;
                hkVector4 edgeVec0;
                edgeVec0.setSub4(vertexB, vOff);
                float dSquared = edgeVec0.lengthSquared3();
                hkVector4 nrm;
                nrm.setCross(edgeVec0, face->m_normal);
                float dot = nrm.dot3(vOff);
                static float const eps = 1e-5f;
                if (dot * hkMath::fabs(dot) < -eps * eps * dSquared)
                {
                    Triangle * nextTriangle = face->m_edge[i].m_neighbour->m_triangle;
                    if (startTriangle->m_distance > 0.0f && nextTriangle->m_distance < startTriangle->m_distance * 0.9f)
                    {
                        continue;
                    }
                    prevE = face->m_edge[i].m_neighbour;
                    face = nextTriangle;
                    visited = (nextTriangle->m_state == Triangle::HK_INVISIBLE);
                    break;
                }
            }
        }
        atEnd = (i == 3);
    }
    return face;
}

void hkpWingedEdge::find2ClosestMultiTriangles(
    hkpWingedEdge & weA,
    hkpWingedEdge & weB,
    hkVector4 & normalOut,
    Triangle *& triAOut,
    Triangle *& triBOut)
{
    float minDSq = HK_REAL_MAX;
    float sBest = 0.0f;
    float tBest = 0.0f;
    for (int i = weA.m_numTriangles - 1; i >= 0; i--)
    {
        Triangle * triA = &weA.m_triangles[i];
        if (triA->m_distance * triA->m_distance > minDSq)
        {
            continue;
        }
        for (int j = weB.m_numTriangles - 1; j >= 1; j--)
        {
            Triangle * curTriPtr = &weB.m_triangles[j];
            if (curTriPtr->m_distance * curTriPtr->m_distance > minDSq)
            {
                continue;
            }
            float nd = triA->m_normal.dot3(curTriPtr->m_normal);
            if (nd < -0.5f)
            {
                continue;
            }
            float candT = triA->m_distance;
            float refV0 = curTriPtr->m_distance;
            float subDet0 = candT - refV0 * nd;
            float subDet1 = refV0 - candT * nd;
            float scale1;
            float signedDist;
            float sqDist;
            if (subDet0 > HK_REAL_EPSILON)
            {
                if (subDet1 > HK_REAL_EPSILON)
                {
                    float compX;
                    float uy;
                    if (subDet0 > subDet1)
                    {
                        float r = subDet1 / subDet0;
                        scale1 = 1.0f / (1.0f + r * nd);
                        signedDist = r * scale1;
                        compX = candT / (1.0f + nd * r);
                        uy = r * compX;
                    }
                    else
                    {
                        float r = subDet0 / subDet1;
                        signedDist = 1.0f / (1.0f + r * nd);
                        scale1 = r * signedDist;
                        uy = refV0 / (1.0f + nd * r);
                        compX = r * uy;
                    }
                    compX = compX + uy * nd;
                    sqDist = compX * compX + (1.0f - nd * nd) * uy * uy;
                }
                else if (refV0 > 0.0f)
                {
                    scale1 = 1.0f;
                    signedDist = 0.0f;
                    sqDist = candT * candT;
                }
                else
                {
                    scale1 = 0.5f;
                    signedDist = 0.5f;
                    sqDist = -nd * nd;
                }
            }
            else if (candT > HK_REAL_EPSILON)
            {
                scale1 = 0.0f;
                signedDist = 1.0f;
                sqDist = refV0 * refV0;
            }
            else
            {
                scale1 = 0.5f;
                signedDist = 0.5f;
                sqDist = -nd * nd;
            }

            if (sqDist < minDSq)
            {
                sBest = scale1;
                tBest = signedDist;
                triAOut = triA;
                triBOut = curTriPtr;
                minDSq = sqDist;
            }
        }
    }

    hkSimdReal simdS(sBest);
    normalOut.setMul4(simdS, triAOut->m_normal);
    hkSimdReal simdTVal(tBest);
    normalOut.addMul4(simdTVal, triBOut->m_normal);
    normalOut.normalize3();
    normalOut(3) = hkMath::sqrt(hkMath::max2(0.0f, minDSq));
}

void hkpWingedEdge::validate()
{
}

/* ---------- private code */
