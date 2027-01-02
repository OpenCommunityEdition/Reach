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
    void setMotionState(class hkMotionState const * state) { m_motion = state; }
    hkpCdBody(hkpShape const * shape, class hkTransform const * transform);

    class hkTransform const & getTransform() const;
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    class hkMotionState const * getMotionState() const;

    hkpCdBody() {}
    hkpCdBody(hkpShape const * shape, hkMotionState const * motion);
    hkpCdBody(hkpCdBody const * parent, hkTransform const * transform);
    static void * operator new(unsigned int size, void * storage);
    hkpCdBody(hkpCdBody const * parent, hkMotionState const * motion);
    explicit hkpCdBody(hkpCdBody const * parent);
    void setShape(hkpShape const * shape, unsigned int key);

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


inline hkpCdBody::hkpCdBody(hkpShape const * shape, hkTransform const * transform)
    : m_shape(shape), m_motion(transform), m_parent(0)
{
    m_shapeKey = 0xffffffff;
}

inline hkpCdBody::hkpCdBody(hkpCdBody const * parent, hkTransform const * transform)
    : m_parent(parent)
{
    m_motion = transform;
}

inline void hkpCdBody::setShape(hkpShape const * shape, unsigned int key)
{
    m_shape = shape;
    m_shapeKey = key;
}

#endif // __HKPCDBODYCLASS_H__

