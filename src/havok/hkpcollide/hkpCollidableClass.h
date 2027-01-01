#pragma once
#ifndef __HKPCOLLIDABLECLASS_H__
#define __HKPCOLLIDABLECLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClassEnum const * hkpCollidableForceCollideOntoPpuReasonsEnum;
extern hkTypeInfo const hkpCollidableBoundingVolumeDataTypeInfo;

extern hkClass const hkpTypedBroadPhaseHandleClass;
extern hkClass const hkpCollidableBoundingVolumeDataClass;
extern hkClass const hkpCollidableClass;
extern hkTypeInfo const hkpCollidableTypeInfo;


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLIDABLECLASS_H__

