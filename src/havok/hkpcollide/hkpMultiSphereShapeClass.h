#pragma once
#ifndef __HKPMULTISPHERESHAPECLASS_H__
#define __HKPMULTISPHERESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMultiSphereShape : public hkpSphereRepShape
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpMultiSphereShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpMultiSphereShape();

    int getNumSpheres() const;
    hkVector4 const * getSpheres() const;

    int m_numSpheres;
    hkVector4 m_spheres[8];
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpSphereRepShapeClass;
extern hkClass const hkpMultiSphereShapeClass;
extern hkTypeInfo const hkpMultiSphereShapeTypeInfo;

/* ---------- public code */

#endif // __HKPMULTISPHERESHAPECLASS_H__

