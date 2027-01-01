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
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage);

    explicit hkpConvexTransformShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConvexTransformShape();

    hkTransform m_transform;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexTransformShapeBaseClass;
extern hkClass const hkpConvexTransformShapeClass;
extern hkTypeInfo const hkpConvexTransformShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCONVEXTRANSFORMSHAPECLASS_H__

