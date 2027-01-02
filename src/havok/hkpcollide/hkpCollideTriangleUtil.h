#pragma once
#ifndef __HKPCOLLIDETRIANGLEUTIL_H__
#define __HKPCOLLIDETRIANGLEUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkMemoryRouter.h"

struct hkpFeatureOutput;

struct hkpFeatureOutput
{
    unsigned char numFeatures;
    unsigned short featureIds[3];
};

class hkpCollideTriangleUtil
{
public:
    enum ClosestPointTriangleStatus
    {
        HIT_TRIANGLE_FACE,
        HIT_TRIANGLE_EDGE
    };

    struct PointTriangleDistanceCache
    {
        float m_invEdgeLength[3];
        float m_invNormalLength;
        float m_normalLength;
    };

    struct ClosestPointTriangleCache
    {
        float m_qqInvDet;
        float m_rrInvDet;
        float m_qrInvDet;
        float m_invNormalLength;
    };

    struct ClosestPointTriangleResult
    {
        hkVector4 m_hitDirection;
        hkPadSpu<float> m_distance;
    };

    static void setupClosestPointTriangleCache(hkVector4 const * vertices, ClosestPointTriangleCache & cache);
    static ClosestPointTriangleStatus closestPointTriangle(hkVector4 const & point, hkVector4 const * vertices,
        ClosestPointTriangleCache const & cache, ClosestPointTriangleResult & result, hkpFeatureOutput * feature);
    static void calcBarycentricCoordinates(hkVector4 const & p, hkVector4 const & t0, hkVector4 const & t1,
        hkVector4 const & t2, hkPadSpu<float> result[3]);
    static void setupPointTriangleDistanceCache(hkVector4 const * vertices, PointTriangleDistanceCache & cache);
    static void calcTrianglePlaneDirections(hkVector4 const * vertices, PointTriangleDistanceCache const & cache,
        hkTransform & planeEquationsOut, hkVector4 & normalOut);
    static signed char const maskToIndex[];
    static signed char const vertexToEdgeLut[];
    static inline int getNextModulo3(int i) { return vertexToEdgeLut[i + 2]; }
    static inline int getPrevModulo3(int i) { return vertexToEdgeLut[i]; }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLIDETRIANGLEUTIL_H__

