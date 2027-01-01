#pragma once
#ifndef __HKPBOXSHAPECLASS_H__
#define __HKPBOXSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpBoxShape : public hkpConvexShape
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpBoxShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpBoxShape();
    hkVector4 const & getHalfExtents() const;

    hkVector4 m_halfExtents;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpBoxShapeClass;
extern hkTypeInfo const hkpBoxShapeTypeInfo;

/* ---------- public code */

#endif // __HKPBOXSHAPECLASS_H__

