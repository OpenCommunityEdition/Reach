#pragma once
#ifndef __HKPWORLDCLASS_H__
#define __HKPWORLDCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClassEnum const * hkpUpdateCollisionFilterOnWorldModeEnum;
extern hkClassEnum const * hkpUpdateCollisionFilterOnEntityModeEnum;
extern hkClassEnum const * hkpEntityActivationEnum;
extern hkClassEnum const * hkpUpdateCollectionFilterModeEnum;
extern hkClassEnum const * hkpStepResultEnum;
extern hkClassEnum const * hkpWorldReintegrationRecollideModeEnum;
extern hkClassEnum const * hkpWorldMtAccessCheckingEnum;
extern hkClassEnum const * hkpWorldCachedAabbUpdateEnum;

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpSimulationClass;
extern hkClass const hkpRigidBodyClass;
extern hkClass const hkMultiThreadCheckClass;
extern hkClass const hkpPhantomClass;
extern hkClass const hkpWorldClass;
extern hkTypeInfo const hkpWorldTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDCLASS_H__

