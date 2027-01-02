#pragma once
#ifndef __HKGEOMETRYUTILITY_H__
#define __HKGEOMETRYUTILITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkGeometryClass.h"

class hkSphere;
class hkTransform;

enum hkGeomObbMode
{
    HK_GEOM_OBB_MODE_INVALID,
    HK_GEOM_OBB_MODE_DEFAULT,
    HK_GEOM_OBB_MODE_BETTER_FIT_BUT_SLOWER,
    HK_GEOM_OBB_MODE_MAX_ID
};

struct hkStridedVertices
{
    hkStridedVertices();
    hkStridedVertices(hkArray<hkVector4> const & vertices);
    void set(hkArray<hkVector4> const & vertices);
    template<typename T>
    void set(T const * vertices, int count)
    {
        m_vertices = reinterpret_cast<float const *>(vertices);
        m_numVertices = count;
        m_striding = sizeof(T);
    }
    float const * m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkGeometryUtility
{
public:
    static void createVerticesFromPlaneEquations(hkArray<hkVector4> const & planes, hkArray<hkVector4> & vertices);
    static void createConvexGeometry(hkStridedVertices const & vertices, hkGeometry & geometry);
    static void createConvexGeometry(hkStridedVertices const & stridedVertsIn, hkGeometry & geometryOut, hkArray<hkVector4> & planeEquationsOut);
    static void createGeometryFromPlaneEquations(hkArray<hkVector4> const & planeEquationsIn, hkGeometry & geometryOut);
    static void expandPlanes(hkArray<hkVector4> & planeEquations, float byDistance);
    static void calcObb(hkStridedVertices const & stridedVertsIn, hkVector4 & halfExtents, hkTransform & transform, hkGeomObbMode mode = HK_GEOM_OBB_MODE_DEFAULT);
    static hkSphere createMinBoundingSphere(hkStridedVertices const & stridedVertsIn, float radiusEpsilon = 1e-5f);
    static hkBool getAxesFromCovariance(hkMatrix3 & covariance, hkVector4 & axis0, hkVector4 & axis1, hkVector4 & axis2);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKGEOMETRYUTILITY_H__

