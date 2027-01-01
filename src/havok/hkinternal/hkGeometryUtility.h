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
    float const * m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkGeometryUtility
{
public:
    static void createVerticesFromPlaneEquations(hkArray<hkVector4> const & planes, hkArray<hkVector4> & vertices);
    static void createConvexGeometry(hkStridedVertices const & vertices, hkGeometry & geometry);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKGEOMETRYUTILITY_H__

