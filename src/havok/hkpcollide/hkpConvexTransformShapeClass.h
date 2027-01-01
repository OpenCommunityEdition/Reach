#pragma once
#ifndef __HKPCONVEXTRANSFORMSHAPECLASS_H__
#define __HKPCONVEXTRANSFORMSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConvexTransformShape : public hkpConvexTransformShapeBase
{
public:
    hkTransform const & getTransform() const;
    hkpConvexShape const * getChildShape() const;
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage);

    explicit hkpConvexTransformShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConvexTransformShape();
    virtual void getAabbImpl(hkTransform const &, float, hkAabb &) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const &, hkpShapeRayCastOutput &) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere *) const;
    virtual void getFirstVertex(hkVector4 &) const;
    virtual void getSupportingVertexImpl(hkVector4 const &, hkpCdVertex &) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const *, int, hkpCdVertex *) const;


    hkTransform m_transform;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexTransformShapeBaseClass;
extern hkClass const hkpConvexTransformShapeClass;
extern hkTypeInfo const hkpConvexTransformShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCONVEXTRANSFORMSHAPECLASS_H__

