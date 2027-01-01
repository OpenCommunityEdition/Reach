#pragma once
#ifndef __HKPLANEEQUATIONUTIL_H__
#define __HKPLANEEQUATIONUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkResult.h"

class hkPlaneEquationUtil
{
public:
    struct IntersectionPoint
    {
        void sort();
        hkVector4 m_position;
        int m_a;
        int m_b;
        int m_c;
    };

    struct hkpPlaneEqnIndexPair
    {
        hkBool operator==(hkpPlaneEqnIndexPair const & other);
        int m_a;
        int m_b;
    };

    struct VisitedEdge
    {
        hkBool operator==(VisitedEdge const & other);
        int m_a;
        int m_b;
        hkVector4 * m_point;
        hkVector4 m_direction;
    };

    static hkResult findTriPlaneIntersectionPoint(hkArray<hkVector4> const & planes, int a, int b, int c, IntersectionPoint & point);
    static hkResult findPlanarIntersections(hkVector4 const & direction, hkArray<hkVector4> const & planes, int a, int b, IntersectionPoint & start, IntersectionPoint & end);
    static hkBool isNextIntersectionPoint(hkVector4 const & direction, hkArray<hkVector4> const & planes, int a, int b, hkVector4 & point, hkArray<IntersectionPoint> & hits);
    static hkResult getStartingPoint(hkArray<hkVector4> const & planes, int & a, int & b, IntersectionPoint & start, IntersectionPoint & end);
    static hkResult getConvexVerticesFromPlaneEquations(hkArray<hkVector4> const & planes, hkArray<hkVector4> & vertices);
    static void calculateIntersectionLine(hkArray<hkVector4> const & planes, int a, int b, int c, hkVector4 & direction);
    static void walkAlongEdge(VisitedEdge & edge, hkArray<hkVector4> const & planes, hkArray<VisitedEdge> & visited, hkArray<hkVector4> & vertices);

private:
    static void weldXsortedVertices(float tolerance, hkArray<hkVector4> & vertices, int & count);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLANEEQUATIONUTIL_H__

