#pragma once
#ifndef __HKGPMESH_H__
#define __HKGPMESH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkAabb.h"

struct hkGeometry;

__declspec(align(16)) class hkgpMesh
{
public:
    hkgpMesh();
    virtual ~hkgpMesh();

    void appendFromGeometry(hkGeometry const & geometry);
    void assignVertexNormals();
    void rebuildTrianglesTree();
    hkAabb getBoundingBox() const;
    float squaredDistanceToPoint(hkVector4 const & point, hkVector4 & closestPointOut, bool * insideOut) const;

private:
    unsigned char m_data[0x7dc];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKGPMESH_H__

