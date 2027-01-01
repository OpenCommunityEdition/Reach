#pragma once
#ifndef __HKPPHYSICSSYSTEMCLASS_H__
#define __HKPPHYSICSSYSTEMCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpPhysicsSystem.h"

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpRigidBodyClass;
extern hkClass const hkpConstraintInstanceClass;
extern hkClass const hkpActionClass;
extern hkClass const hkpPhantomClass;
extern hkClass const hkpPhysicsSystemClass;
extern hkTypeInfo const hkpPhysicsSystemTypeInfo;

struct hkpPhysicsSystemDefaultStruct
{
    int offsets[7];
    bool active;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHYSICSSYSTEMCLASS_H__

