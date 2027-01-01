#pragma once
#ifndef __HKPHINGECONSTRAINTDATACLASS_H__
#define __HKPHINGECONSTRAINTDATACLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpHingeConstraintData.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkpConstraintDataClass;
extern hkClass const hkpSetLocalTransformsConstraintAtomClass;
extern hkClass const hkp2dAngConstraintAtomClass;
extern hkClass const hkpBallSocketConstraintAtomClass;
extern hkClassEnum const * hkpHingeConstraintDataAtomsAxisEnum;
extern hkClass const hkpHingeConstraintDataAtomsClass;
extern hkTypeInfo const hkpHingeConstraintDataAtomsTypeInfo;
extern hkClass const hkpHingeConstraintDataClass;
extern hkTypeInfo const hkpHingeConstraintDataTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPHINGECONSTRAINTDATACLASS_H__

