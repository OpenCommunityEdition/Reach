#pragma once
#ifndef __HKPCONVEXPIECESHAPE_H__
#define __HKPCONVEXPIECESHAPE_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpConvexShape.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShapeCollection;

class hkpConvexPieceShape : public hkpConvexShape, public hkpShapeContainer
{
public:
    explicit hkpConvexPieceShape(float radius);
    virtual void getFirstVertex(hkVector4 & vertex) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & out) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere * buffer) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & vertex) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int count, hkpCdVertex * vertices) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual hkpShapeContainer const * getContainer() const;
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;

    hkVector4 * m_vertices;
    int m_numVertices;
    hkpShapeCollection const * m_displayMesh;
    hkpShapeKey const * m_displayShapeKeys;
    int m_numDisplayShapeKeys;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXPIECESHAPE_H__

