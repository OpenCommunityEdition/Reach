#pragma once
#ifndef __HKPPRISMATICCONSTRAINTDATACLASS_H__
#define __HKPPRISMATICCONSTRAINTDATACLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpPrismaticConstraintData.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkpConstraintDataClass;
extern hkClass const hkpSetLocalTransformsConstraintAtomClass;
extern hkClass const hkpLinMotorConstraintAtomClass;
extern hkClass const hkpLinFrictionConstraintAtomClass;
extern hkClass const hkpAngConstraintAtomClass;
extern hkClass const hkpLinConstraintAtomClass;
extern hkClass const hkpLinLimitConstraintAtomClass;
extern hkClassEnum const * hkpPrismaticConstraintDataAtomsAxisEnum;
extern hkClass const hkpPrismaticConstraintDataAtomsClass;
extern hkTypeInfo const hkpPrismaticConstraintDataAtomsTypeInfo;
extern hkClass const hkpPrismaticConstraintDataClass;
extern hkTypeInfo const hkpPrismaticConstraintDataTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPRISMATICCONSTRAINTDATACLASS_H__

