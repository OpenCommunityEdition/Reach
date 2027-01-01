#pragma once
#ifndef __HKPMOUNTEDBALLGUNCLASS_H__
#define __HKPMOUNTEDBALLGUNCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkAttributesClass.h"
#include "havok/hkputilities/hkpMountedBallGun.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMountedBallGunDefaults
{
    int offsets[1];
    float position[4];
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpBallGunClass;
extern hkClass const hkpMountedBallGunClass;
extern hkTypeInfo const hkpMountedBallGunTypeInfo;

/* ---------- public code */

#endif // __HKPMOUNTEDBALLGUNCLASS_H__

