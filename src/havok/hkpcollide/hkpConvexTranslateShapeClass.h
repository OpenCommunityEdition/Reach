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
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage);

    explicit hkpConvexTranslateShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConvexTranslateShape();

    hkVector4 m_translation;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexTransformShapeBaseClass;
extern hkClass const hkpConvexTranslateShapeClass;
extern hkTypeInfo const hkpConvexTranslateShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCONVEXTRANSLATESHAPECLASS_H__

