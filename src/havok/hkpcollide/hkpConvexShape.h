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

    float getRadius() const;
    void getSupportingVertex(hkVector4 const & direction, hkpCdVertex & vertex) const;
    void convertVertexIdsToVertices(unsigned short const * ids, int count, hkpCdVertex * vertices) const;
    virtual ~hkpConvexShape();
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
    static hkInternalClassMember const Members[];

    hkpSingleShapeContainer m_childShape;
    int m_childShapeSize;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXSHAPE_H__

