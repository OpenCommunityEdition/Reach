#pragma once
#ifndef __HKPCDBODYCLASS_H__
#define __HKPCDBODYCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"

extern hkClass const hkpShapeClass;
class hkpCollidable;
class hkpShape;

class hkpCdBody
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpCdBody() {}

    hkpCdBody const * getParent() const;
    unsigned int getShapeKey() const;
    hkpShape const * getShape() const;
    hkpCollidable const * getRootCollidable() const;

    hkpShape const * m_shape;
    unsigned int m_shapeKey;
    void const * m_motion;
    hkpCdBody const * m_parent;
};

extern hkClass const hkpCdBodyClass;
extern hkTypeInfo const hkpCdBodyTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCDBODYCLASS_H__

