#pragma once
#ifndef __HKPCONVEXTRANSLATESHAPECLASS_H__
#define __HKPCONVEXTRANSLATESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConvexTranslateShape : public hkpConvexTransformShapeBase
{
public:
    hkVector4 const & getTranslation() const;
    hkpConvexShape const * getChildShape() const;
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage);

    explicit hkpConvexTranslateShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConvexTranslateShape();
    virtual void getAabbImpl(hkTransform const &, float, hkAabb &) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const &, hkpShapeRayCastOutput &) const;
    virtual int getNumCollisionSpheresImpl() const;
    virtual hkSphere const * getCollisionSpheresImpl(hkSphere *) const;
    virtual void getFirstVertex(hkVector4 &) const;
    virtual void getSupportingVertexImpl(hkVector4 const &, hkpCdVertex &) const;
    virtual void convertVertexIdsToVerticesImpl(unsigned short const *, int, hkpCdVertex *) const;


    hkVector4 m_translation;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexTransformShapeBaseClass;
extern hkClass const hkpConvexTranslateShapeClass;
extern hkTypeInfo const hkpConvexTranslateShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCONVEXTRANSLATESHAPECLASS_H__

