#pragma once
#ifndef __HKPPHANTOM_H__
#define __HKPPHANTOM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWorldObject.h"

class hkpCollidable;
class hkAabb;
enum hkpPhantomType;

class hkpPhantom : public hkpWorldObject
{
public:
    virtual hkpPhantomType getType() const = 0;
    virtual void calcAabb(hkAabb & aabb) = 0;
    virtual void addOverlappingCollidable(hkpCollidable * collidable) = 0;
    virtual hkBool isOverlappingCollidableAdded(hkpCollidable const * collidable) = 0;
    virtual void removeOverlappingCollidable(hkpCollidable * collidable) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHANTOM_H__

