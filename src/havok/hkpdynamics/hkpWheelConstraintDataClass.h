#pragma once
#ifndef __HKPWHEELCONSTRAINTDATACLASS_H__
#define __HKPWHEELCONSTRAINTDATACLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWheelConstraintData.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkpConstraintDataClass;
extern hkClass const hkpSetLocalTransformsConstraintAtomClass;
extern hkClass const hkpLinLimitConstraintAtomClass;
extern hkClass const hkpLinSoftConstraintAtomClass;
extern hkClass const hkpLinConstraintAtomClass;
extern hkClass const hkpSetLocalRotationsConstraintAtomClass;
extern hkClass const hkp2dAngConstraintAtomClass;
extern hkClassEnum const * hkpWheelConstraintDataAtomsAxisEnum;
extern hkClass const hkpWheelConstraintDataAtomsClass;
extern hkTypeInfo const hkpWheelConstraintDataAtomsTypeInfo;
extern hkClass const hkpWheelConstraintDataClass;
extern hkTypeInfo const hkpWheelConstraintDataTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWHEELCONSTRAINTDATACLASS_H__

