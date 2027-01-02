#pragma once
#ifndef __HKPRIGIDBODYINTERNAL_H__
#define __HKPRIGIDBODYINTERNAL_H__

#ifdef HK_RIGIDBODY_INTERNAL

#include "havok/hkbase/hkReferencedObject.h"

class hkpRigidBody;
class hkpShape;

class hkdBreakableBody : public hkReferencedObject
{
public:
    virtual ~hkdBreakableBody() {}
    virtual hkdBreakableBody * cloneBreakableBody(hkpRigidBody * clonedRigidBody = HK_NULL) const = 0;
};

class hkpShapeDepthUtil
{
public:
    static unsigned char getShapeDepth(hkpShape const * shape);
};

#endif // HK_RIGIDBODY_INTERNAL

#endif // __HKPRIGIDBODYINTERNAL_H__
