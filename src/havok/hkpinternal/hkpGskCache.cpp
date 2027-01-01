#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpinternal/hkpGskCache.h"

void hkpGskCache::initTriangle(hkpConvexShape const * shapeA, hkpTriangleShape const * shapeB, hkTransform const & aTb)
{
    if (shapeB->isExtruded())
    {
        init(shapeA, shapeB, aTb);
        return;
    }

    m_vertices[1] = 0;
    m_vertices[2] = 1;
    m_vertices[3] = 2;

    hkVector4 triangleVerts[3];
    hkVector4 edgeA, delta, normal;
    hkVector4 vertexA, sign;
    hkpCdVertex supportPointA;
    hkVector4Util::transformPoints(aTb, shapeB->getVertices(), 3, triangleVerts);
    edgeA.setSub4(triangleVerts[1], triangleVerts[0]);
    delta.setSub4(triangleVerts[2], triangleVerts[1]);
    normal.setCross(edgeA, delta);
    {
        hkpCdVertex firstVertex;
        shapeA->convertVertexIdsToVertices(&m_vertices[1], 1, &firstVertex);
        // Express the sample from A relative to the triangle origin.
        vertexA.setSub4(firstVertex, triangleVerts[0]);
    }
    hkSimdReal dot = vertexA.dot3(normal);
    sign.setAll(dot);
    hkVector4Util::mulSigns4(normal, sign);
    shapeA->getSupportingVertex(normal, supportPointA);

    m_vertices[0] = static_cast<unsigned short>(supportPointA.getId());
    m_dimA = 1;
    m_dimB = 3;
    int numVerticesA = shapeA->getNumCollisionSpheres();
    m_maxDimA = static_cast<unsigned char>(numVerticesA <= 3 ? numVerticesA : 15);
    m_maxDimB = 3;
    m_flags = 0;
}

void hkpGskCache::init(hkpConvexShape const * shapeA, hkpConvexShape const * shapeB, hkTransform const & aTb)
{
    unsigned short zero = 0;
    hkpCdVertex vertexB, supportingVertexA;
    hkVector4 separation;
    {
        hkpCdVertex pointA;
        hkVector4 vertexBInA;
        shapeA->convertVertexIdsToVertices(&zero, 1, &pointA);
        shapeB->convertVertexIdsToVertices(&zero, 1, &vertexB);
        vertexBInA._setTransformedPos(aTb, vertexB);
        separation.setSub4(vertexBInA, pointA);
        shapeA->getSupportingVertex(separation, supportingVertexA);
        separation.setSub4(vertexBInA, supportingVertexA);
    }
    {
        hkVector4 dirB;
        hkpCdVertex supportPointB;
        dirB._setRotatedInverseDir(aTb.getRotation(), separation);
        dirB.setNeg4(dirB);
        shapeB->getSupportingVertex(dirB, supportPointB);

        m_vertices[1] = static_cast<unsigned short>(supportPointB.getId());
    }
    m_vertices[0] = static_cast<unsigned short>(supportingVertexA.getId());
    m_vertices[2] = 0;
    m_vertices[3] = 0;
    m_dimA = 1;
    m_dimB = 1;
    int countA = shapeA->getNumCollisionSpheres();
    int countB = shapeB->getNumCollisionSpheres();
    m_maxDimA = static_cast<unsigned char>(countA <= 3 ? countA : 15);
    m_maxDimB = static_cast<unsigned char>(countB <= 3 ? countB : 15);
    m_flags = 0;
}
