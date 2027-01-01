#pragma once
#ifndef __HKPRAGDOLLCONSTRAINTDATACLASS_H__
#define __HKPRAGDOLLCONSTRAINTDATACLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpRagdollConstraintData.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkpConstraintDataClass;
extern hkClass const hkpSetLocalTransformsConstraintAtomClass;
extern hkClass const hkpRagdollMotorConstraintAtomClass;
extern hkClass const hkpAngFrictionConstraintAtomClass;
extern hkClass const hkpTwistLimitConstraintAtomClass;
extern hkClass const hkpConeLimitConstraintAtomClass;
extern hkClass const hkpBallSocketConstraintAtomClass;
extern hkClassEnum const * hkpRagdollConstraintDataMotorIndexEnum;
extern hkClassEnum const * hkpRagdollConstraintDataAtomsAxisEnum;
extern hkClass const hkpRagdollConstraintDataAtomsClass;
extern hkTypeInfo const hkpRagdollConstraintDataAtomsTypeInfo;
extern hkClass const hkpRagdollConstraintDataClass;
extern hkTypeInfo const hkpRagdollConstraintDataTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAGDOLLCONSTRAINTDATACLASS_H__

