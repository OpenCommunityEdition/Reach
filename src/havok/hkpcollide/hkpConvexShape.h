#pragma once
#ifndef __HKPCONVEXSHAPE_H__
#define __HKPCONVEXSHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

class hkSphere;
class hkpCdVertex;

class hkpSphereRepShape : public hkpShape
{
public:
    explicit hkpSphereRepShape(hkpShapeType type);
    int getNumCollisionSpheres() const;
    hkSphere const * getCollisionSpheres(hkSphere * buffer) const;
    virtual ~hkpSphereRepShape();
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere * buffer) const;
};

class hkpConvexShape : public hkpSphereRepShape
{
public:
    enum WeldResult
    {
        WELD_RESULT_REJECT_CONTACT_POINT,
        WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED,
        WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED
    };

    static hkInternalClassMember const Members[];

    void setRadius(float radius);

    float getRadius() const;
    void getSupportingVertex(hkVector4 const & direction, hkpCdVertex & vertex) const;
    void convertVertexIdsToVertices(unsigned short const * ids, int count, hkpCdVertex * vertices) const;
    void getCentre(hkVector4 & centre) const;
    WeldResult weldContactPoint(unsigned short * ids, unsigned char & count, hkVector4 & point,
        hkTransform const * transform, hkpConvexShape const * other, hkTransform const * otherTransform,
        hkVector4 & normal) const;
    virtual ~hkpConvexShape();
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    explicit hkpConvexShape(hkFinishLoadedObjectFlag flag);
    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual bool isConvex() const;
    virtual void getFirstVertex(hkVector4 & vertex) const;
    virtual void getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & vertex) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const * ids, int count, hkpCdVertex * vertices) const;

protected:
    hkpConvexShape(hkpShapeType type, float radius);
    virtual int weldContactPointImpl(unsigned short * ids, unsigned char & count, hkVector4 & point,
        hkTransform const * transform, hkpConvexShape const * other, hkTransform const * otherTransform,
        hkVector4 & normal) const;
    virtual void getCentreImpl(hkVector4 & centre) const;

public:
    float m_radius;
};

class hkpConvexTransformShapeBase : public hkpConvexShape
{
public:
    hkpConvexTransformShapeBase(hkpShapeType type, float radius, hkpConvexShape const * child,
        hkpShapeContainer::ReferencePolicy policy);
    virtual ~hkpConvexTransformShapeBase();

    virtual void getAabbImpl(hkTransform const &, float, hkAabb &) const = 0;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const &, hkpShapeRayCastOutput &) const = 0;
    virtual int getNumCollisionSpheresImpl() const = 0;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere *) const = 0;
    virtual void getFirstVertex(hkVector4 &) const = 0;
    virtual void getSupportingVertexImpl(hkVector4 const &, hkpCdVertex &) const = 0;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const *, int, hkpCdVertex *) const = 0;
    static hkInternalClassMember const Members[];

    hkpSingleShapeContainer m_childShape;
    int m_childShapeSize;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXSHAPE_H__

