#pragma once
#ifndef __HKPWINGEDEDGE_H__
#define __HKPWINGEDEDGE_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpCdVertex.h"

/* ---------- constants */

enum
{
    HK_WINGED_EDGE_VERTICIES_LIMIT = 55,
    HK_WINGED_EDGE_TRIANGLE_LIMIT = 100
};

/* ---------- definitions */

class hkpWingedEdge
{
public:
    struct Edge;
    struct Triangle;

    enum WingedEdgeStatus
    {
        HK_WINGED_EDGE_OK = 0,
        HK_WINGED_EDGE_ERROR = 1,
        HK_WINGED_EDGE_NO_FREE_TRIANGLES = 2
    };

    struct Vertex
    {
        Vertex() {}

        hkVector4 m_minkowski;
        hkpCdVertex m_a;
        hkpCdVertex m_b;
        hkPadSpu<Edge *> m_edge;
    };

    struct Edge
    {
        Vertex * m_vertex;
        Edge * m_next;
        Edge * m_neighbour;
        Triangle * m_triangle;
    };

    struct Triangle
    {
        enum TriangleState
        {
            HK_NOT_VISITED = 0,
            HK_VISIBLE = 1,
            HK_BOUNDARY = 2,
            HK_INVISIBLE = 3,
            HK_UNDECIDED = 4
        };

        void calculateTriangleData();
        hkResult calculateTriangleDataWithCheck(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c);
        float calculateDistanceToTriangle(hkVector4 const & point) const;
        TriangleState calcStateAndUpdateTolerance(hkVector4 const & point, hkPadSpu<float> & visibilityTolerance, hkPadSpu<float> & minVisibilityDistance) const;

        hkVector4 m_normal;
        Edge m_edge[3];
        float m_distance;
        TriangleState m_state;
    };

    hkpWingedEdge() {}

    static void codeBegin();
    static void codeEnd();

    void init(hkpCdVertex const * verticesA, hkpCdVertex const * verticesB, hkVector4 const * vertices);
    Vertex * allocateVertex();
    hkBool hasFreeVertex();
    int numFreeTriangles();
    Triangle * findTriangleOnNearestPlane();
    Triangle * findTriangleNearestOrigin(Triangle * triangle);
    void initialiseVibisilityTolerance();
    WingedEdgeStatus findVisibilityBoundaryEdges(Triangle * initialTriangle, hkVector4 const & point, hkPadSpu<int> & numEdges, hkPadSpu<Edge *> & firstEdge);
    WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(int chainLength, Edge * firstEdge, Vertex * vertex);
    static void find2ClosestMultiTriangles(hkpWingedEdge & edgeA, hkpWingedEdge & edgeB, hkVector4 & normal, Triangle * & triA, Triangle * & triB);

protected:
    WingedEdgeStatus findVisibleTriangles(Triangle * triangle, hkVector4 const & point, hkPadSpu<int> & numEdges, hkPadSpu<Edge *> & firstEdge);
    void addTetrahedron();
    void validate();
    void allocateTriangles(int numTriangles, Triangle ** triangles);
    WingedEdgeStatus initializePolytopeExpansion(Triangle ** triangles, int numTriangles, Edge * firstEdge, Vertex * & vertex);
    void resetTriangleAndVertexStates();

public:
    hkPadSpu<float> m_visibilityTolerance;
    hkPadSpu<float> m_minVisibilityDistance;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_numFreeTriangles;
    hkPadSpu<int> m_numTriangles;
    Vertex m_vertices[HK_WINGED_EDGE_VERTICIES_LIMIT];
    Triangle * m_freeTriangles[HK_WINGED_EDGE_TRIANGLE_LIMIT];
    Triangle m_triangles[HK_WINGED_EDGE_TRIANGLE_LIMIT];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void hkpWingedEdge::initialiseVibisilityTolerance()
{
    m_visibilityTolerance = 1e-7f;
    m_minVisibilityDistance = 3.40282e+38f;
}

inline int hkpWingedEdge::numFreeTriangles()
{
    int numFree = HK_WINGED_EDGE_TRIANGLE_LIMIT - m_numTriangles + m_numFreeTriangles;
    return numFree;
}

inline hkBool hkpWingedEdge::hasFreeVertex()
{
    return m_numVertices < HK_WINGED_EDGE_VERTICIES_LIMIT;
}

inline hkpWingedEdge::Vertex * hkpWingedEdge::allocateVertex()
{
    if (!(m_numVertices < HK_WINGED_EDGE_VERTICIES_LIMIT) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x2a3c4564, "m_numVertices < HK_WINGED_EDGE_VERTICIES_LIMIT",
        "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\Physics/Internal/Collide/Gjk/Penetration/hkpWingedEdge.inl", 179))
    {
        __debugbreak();
    }
    Vertex * vertex = &m_vertices[m_numVertices];
    m_numVertices = m_numVertices + 1;
    vertex->m_edge = HK_NULL;
    return vertex;
}

inline void hkpWingedEdge::init(hkpCdVertex const * verticesA, hkpCdVertex const * verticesB, hkVector4 const * vertices)
{
    m_numVertices = 4;
    Vertex * v = m_vertices;
    for (int i = 0; i < 4; ++i)
    {
        v->m_a = *verticesA++;
        v->m_b = *verticesB++;
        v->m_minkowski = *vertices++;
        v->m_edge = HK_NULL;
        v++;
    }
    addTetrahedron();
    m_numFreeTriangles = 0;
}

inline hkpWingedEdge::Triangle * hkpWingedEdge::findTriangleOnNearestPlane()
{
    Triangle * t = &m_triangles[0];
    Triangle * best = t;
    {
        float minDist = t->m_distance;
        for (int i = m_numTriangles - 2; i >= 0; --i)
        {
            t++;
            float d = t->m_distance;
            if (d < minDist)
            {
                minDist = d;
                best = t;
            }
        }
    }
    return best;
}

inline float hkpWingedEdge::Triangle::calculateDistanceToTriangle(hkVector4 const & point) const
{
    hkVector4 diff;
    diff.setSub4(point, m_edge[0].m_vertex->m_minkowski);
    return m_normal.dot3(diff);
}

inline hkpWingedEdge::Triangle::TriangleState hkpWingedEdge::Triangle::calcStateAndUpdateTolerance(
    hkVector4 const & point, hkPadSpu<float> & visibilityTolerance, hkPadSpu<float> & minVisibilityDistance) const
{
    float dist = calculateDistanceToTriangle(point);
    TriangleState state = HK_VISIBLE;
    if (dist > visibilityTolerance)
    {
        if (dist < minVisibilityDistance)
        {
            minVisibilityDistance = dist;
        }
    }
    else
    {
        if (dist + 1e-7f > visibilityTolerance)
        {
            visibilityTolerance = dist + 1e-7f;
        }
        state = HK_BOUNDARY;
    }
    if (visibilityTolerance >= minVisibilityDistance)
    {
        state = HK_UNDECIDED;
    }
    return state;
}

inline hkpWingedEdge::WingedEdgeStatus hkpWingedEdge::findVisibilityBoundaryEdges(
    Triangle * initialTriangle, hkVector4 const & point, hkPadSpu<int> & numEdges, hkPadSpu<Edge *> & firstEdge)
{
    WingedEdgeStatus status = HK_WINGED_EDGE_OK;
    firstEdge = HK_NULL;
    numEdges = 0;
    initialiseVibisilityTolerance();
    if (!(initialTriangle->m_state == Triangle::HK_NOT_VISITED) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x625c362d, "initialTriangle->m_state == Triangle::HK_NOT_VISITED",
        "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\Physics/Internal/Collide/Gjk/Penetration/hkpWingedEdge.inl", 71))
    {
        __debugbreak();
    }
    initialTriangle->m_state = initialTriangle->calcStateAndUpdateTolerance(point, m_visibilityTolerance, m_minVisibilityDistance);
    if (initialTriangle->m_state == Triangle::HK_VISIBLE)
    {
        status = findVisibleTriangles(initialTriangle, point, numEdges, firstEdge);
    }
    else
    {
        status = HK_WINGED_EDGE_NO_FREE_TRIANGLES;
    }
    return status;
}

#endif // __HKPWINGEDEDGE_H__

