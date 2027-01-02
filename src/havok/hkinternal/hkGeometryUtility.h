#pragma once
#ifndef __HKGEOMETRYUTILITY_H__
#define __HKGEOMETRYUTILITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkGeometryClass.h"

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
    static hkBool getAxesFromCovariance(hkMatrix3 & covariance, hkVector4 & axis0, hkVector4 & axis1, hkVector4 & axis2);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKGEOMETRYUTILITY_H__

