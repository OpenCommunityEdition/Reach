#pragma once
#ifndef __HKPGRAVITYGUNCLASS_H__
#define __HKPGRAVITYGUNCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkAttributesClass.h"
#include "havok/hkputilities/hkpGravityGun.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpGravityGunDefaults
{
    int offsets[8];
    int maxNumObjectsPicked;
    float maxMassOfObjectPicked;
    float maxDistOfObjectPicked;
    float impulseAppliedWhenObjectNotPicked;
    float throwVelocity;
    float capturedObjectPosition[4];
    float capturedObjectsOffset[4];
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpFirstPersonGunClass;
extern hkClass const hkpGravityGunClass;
extern hkTypeInfo const hkpGravityGunTypeInfo;

/* ---------- public code */

#endif // __HKPGRAVITYGUNCLASS_H__

