#pragma once
#ifndef __HKGEOMETRYPROCESSING_H__
#define __HKGEOMETRYPROCESSING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"

class hkAabb;
struct hkGeometry;

struct hkGeometryProcessing
{
    struct TransposedVectors
    {
        hkVector4 m_x;
        hkVector4 m_y;
        hkVector4 m_z;
    };

    template<typename IN_TYPE, typename OUT_TYPE>
    struct IFunction
    {
        typedef IN_TYPE typeIn;
        typedef OUT_TYPE typeOut;

        virtual ~IFunction() {}
        virtual typeOut evaluate(typeIn const &) const = 0;
    };

    template<typename FUNCTION_TYPE>
    struct ConstFunction : FUNCTION_TYPE
    {
        ConstFunction(typename FUNCTION_TYPE::typeOut const & value) : m_value(value) {}
        typename FUNCTION_TYPE::typeOut evaluate(typename FUNCTION_TYPE::typeIn const &) const { return m_value; }
        typename FUNCTION_TYPE::typeOut m_value;
    };

    typedef IFunction<hkVector4, float> IFunction_4_1;

    static hkVector4 crossOffset(hkVector4 const & o, hkVector4 const & a, hkVector4 const & b);
    static hkVector4 planeEquation(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, bool normalized);

    static bool intersectPlanes(hkVector4 const & p0, hkVector4 const & p1, hkVector4 const & p2, hkVector4 & intersection);
    static bool intersectLineWithPlane(hkVector4 const & x0, hkVector4 const & x1, hkVector4 const & plane, float & toi);
    static float squaredDistanceFromPointToLine(hkVector4 const & p, hkVector4 const & p0, hkVector4 const & p1, float & toi);
    static float squaredDistanceFromPointToLine(hkVector4 const & p, hkVector4 const & p0, hkVector4 const & p1, hkVector4 & normalOut, float * baryOut = 0);
    static float squaredDistanceFromPointToTriangle(hkVector4 const & p, hkVector4 const & p0, hkVector4 const & p1, hkVector4 const & p2, hkVector4 & normalOut, hkVector4 * baryOut = 0);
    static float nearestDistanceBetweenLines(hkVector4 const & a0, hkVector4 const & a1, hkVector4 const & b0, hkVector4 const & b1, float & u, float & v);
    static bool checkPointInsideTriangle(hkVector4 const & p, hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, float epsilon = -1.192092896e-07f);
    static void buildTransposedArray(hkArray<hkVector4> const & vertices, hkArray<TransposedVectors> & output);
    static void getSupportingVertex(hkArray<TransposedVectors> const & transposedVertices, hkVector4 const & direction, hkVector4 & vertexOut);
    static bool generateRandomDistribution(hkGeometry const & geometry, int numPoints, hkArray<hkVector4> & points, int seed = 180673);
    static bool generateUniformDistribution(hkGeometry const & geometry, int numPoints, hkArray<hkVector4> & points, int maxIterations = 256, int seed = 180673, IFunction_4_1 const * densityFunction = 0);
    static void normalizeAspectRatio(hkAabb & box);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKGEOMETRYPROCESSING_H__

