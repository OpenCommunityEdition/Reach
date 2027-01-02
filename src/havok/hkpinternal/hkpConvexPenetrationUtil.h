#pragma once
#ifndef __HKPCONVEXPENETRATIONUTIL_H__
#define __HKPCONVEXPENETRATIONUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpinternal/hkpWingedEdge.h"

/* ---------- constants */

/* ---------- definitions */

class hkContactPoint;
class hkpConvexShape;

struct hkCalcMultiPenetrationDepthWork;

enum hkpGskStatus
{
    HK_GSK_OK = 0,
    HK_GSK_FAILED = 1,
    HK_GSK_MAX_ITERATIONS_EXCEEDED = 2,
    HK_GSK_DEGENERATE = 3
};

struct hkpGskOut
{
    hkpGskOut() {}

    hkVector4 m_normal;
    hkVector4 m_pointA;
    hkPadSpu<float> m_distance;
};

struct hkpExtendedGskOut : public hkpGskOut
{
    hkVector4 m_pointBinB;
    hkVector4 m_normalInWorld;
};

class hkpConvexPenetrationUtil
{
public:
    hkpConvexPenetrationUtil() {}

    void init(hkpConvexShape const * shapeA, hkpConvexShape const * shapeB, hkTransform const & aTb,
        float tolerance, hkpCdVertex * simplexA, hkpCdVertex * simplexB, hkVector4 * simplex, int simplexSize);

    static void codeBegin();
    static void codeEnd();

    void findBestProjection(hkVector4 const & direction, hkVector4 const & origin, hkpWingedEdge::Vertex & bestVertex, float & bestDistance);
    void getPointForSimplex(hkVector4 const & direction, hkpWingedEdge::Vertex & vertex);
    void addPointToSimplex(hkpWingedEdge::Vertex const & vertex);
    hkResult tryToExpandPolytope(hkpWingedEdge & edge, hkpWingedEdge::Triangle * triangle, hkpWingedEdge::Vertex * vertex, hkpGskStatus & status);
    void convertResultToFeature(hkpWingedEdge & edge, hkpWingedEdge::Triangle * triangle, hkpGskOut & out);
    hkResult builtTetrahedron(hkpGskOut & out, hkpGskStatus & status);
    hkpGskStatus calculatePenetrationDepth(hkpGskOut & out);

protected:
    hkBool case0To1(hkpGskOut & out);
    void case1To2();
    void case2To3();
    hkResult case3To4(hkVector4 const & normal);

public:
    hkTransform m_aTb;
    hkVector4 m_tolerance;
    hkPadSpu<float> m_toleranceSquared;
    hkPadSpu<hkpConvexShape const *> m_shapeA;
    hkPadSpu<hkpConvexShape const *> m_shapeB;
    hkPadSpu<int> m_numAttempts;
    hkPadSpu<hkpCdVertex *> m_simplexA;
    hkPadSpu<hkpCdVertex *> m_simplexB;
    hkPadSpu<hkVector4 *> m_simplex;
    hkPadSpu<int> m_simplexSize;
};

struct hkCalcMultiPenetrationDepthWork
{
    hkpConvexPenetrationUtil m_util;
    hkpCdVertex m_simplexA[4];
    hkpCdVertex m_simplexB[4];
    hkVector4 m_simplex[4];
    hkpConvexShape const * m_shapeB;
    hkContactPoint * m_contactPoint;
    hkpWingedEdge m_edge;
    hkpWingedEdge::Triangle * m_closestTriangle;
};

/* ---------- prototypes */

hkpGskStatus hkCalculatePenetrationDepth(hkpConvexShape const * shapeA, hkpConvexShape const * shapeB,
    hkTransform const & aTb, float tolerance, hkpCdVertex * simplexA, hkpCdVertex * simplexB,
    hkVector4 * simplex, int simplexSize, hkpGskOut & out);

hkResult hkCalcMultiPenetrationDepth(hkTransform const & worldFromA, hkpConvexShape const * shapeA,
    hkpConvexShape const ** shapesB, int numShapesB, hkTransform const & aTb, hkContactPoint ** contactPoints);

/* ---------- globals */

/* ---------- public code */

inline void hkpConvexPenetrationUtil::init(hkpConvexShape const * shapeA, hkpConvexShape const * shapeB,
    hkTransform const & aTb, float tolerance, hkpCdVertex * simplexA, hkpCdVertex * simplexB,
    hkVector4 * simplex, int simplexSize)
{
    m_aTb = aTb;
    m_shapeA = shapeA;
    m_shapeB = shapeB;
    m_tolerance.setAll3(tolerance);
    m_toleranceSquared = tolerance * tolerance;
    m_simplexA = simplexA;
    m_simplexB = simplexB;
    m_numAttempts = 0;
    m_simplex = simplex;
    m_simplexSize = simplexSize;
}

#endif // __HKPCONVEXPENETRATIONUTIL_H__

