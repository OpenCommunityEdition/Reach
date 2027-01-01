#pragma once
#ifndef __HKPRIGIDBODY_H__
#define __HKPRIGIDBODY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpEntity.h"

class hkpCollidable;
class hkpRigidBody : public hkpEntity
{
public:
    class hkMotionState * getMotionState();
};

hkpRigidBody * hkGetRigidBody(hkpCollidable const * collidable);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRIGIDBODY_H__

