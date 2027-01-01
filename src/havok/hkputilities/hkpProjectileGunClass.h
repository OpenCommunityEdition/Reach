#pragma once
#ifndef __HKPPROJECTILEGUNCLASS_H__
#define __HKPPROJECTILEGUNCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkAttributes.h"
#include "havok/hkputilities/hkpProjectileGun.h"

extern hkClass const hkUiAttributeClass;
extern hkClass const hkRangeInt32AttributeClass;
extern hkClass const hkRangeRealAttributeClass;
extern hkClass const hkpFirstPersonGunClass;
extern hkClass const hkpProjectileGunClass;
extern hkTypeInfo const hkpProjectileGunTypeInfo;

struct hkpProjectileGunDefaults
{
    int offsets[6];
    int maxProjectiles;
    float reloadTime;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPROJECTILEGUNCLASS_H__

