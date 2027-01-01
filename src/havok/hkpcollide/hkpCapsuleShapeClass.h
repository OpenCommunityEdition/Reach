#pragma once
#ifndef __HKPCAPSULESHAPECLASS_H__
#define __HKPCAPSULESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkClassEnum.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCapsuleShape : public hkpConvexShape
{
public:
    enum RayHitType
    {
        HIT_CAP0,
        HIT_CAP1,
        HIT_BODY
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpCapsuleShape(hkVector4 const & a, hkVector4 const & b, float radius);
    explicit hkpCapsuleShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpCapsuleShape();
    hkVector4 const * getVertices() const;
    hkVector4 const & getVertex(int index) const;

    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * hkpCapsuleShapeRayHitTypeEnum;
extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpCapsuleShapeClass;
extern hkTypeInfo const hkpCapsuleShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCAPSULESHAPECLASS_H__

