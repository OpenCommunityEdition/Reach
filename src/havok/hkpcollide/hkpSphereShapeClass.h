#pragma once
#ifndef __HKPSPHERESHAPECLASS_H__
#define __HKPSPHERESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSphereShape : public hkpConvexShape
{
public:
    explicit hkpSphereShape(float radius);

    static hkClass const & staticClass();

    explicit hkpSphereShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpSphereShape();

    unsigned int m_pad16[3];
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpSphereShapeClass;
extern hkTypeInfo const hkpSphereShapeTypeInfo;

/* ---------- public code */

#endif // __HKPSPHERESHAPECLASS_H__

