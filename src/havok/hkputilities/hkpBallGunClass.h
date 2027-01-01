#pragma once
#ifndef __HKPBALLGUNCLASS_H__
#define __HKPBALLGUNCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkAttributesClass.h"
#include "havok/hkputilities/hkpBallGun.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpBallGunDefaults
{
    int offsets[7];
    float bulletRadius;
    float bulletVelocity;
    float bulletMass;
    float damageMultiplier;
    int maxBulletsInWorld;
    float bulletOffsetFromCenter[4];
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpFirstPersonGunClass;
extern hkClass const hkpBallGunClass;
extern hkTypeInfo const hkpBallGunTypeInfo;

/* ---------- public code */

#endif // __HKPBALLGUNCLASS_H__

