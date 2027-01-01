#pragma once
#ifndef __HKPCONSTRAINTINSTANCECLASS_H__
#define __HKPCONSTRAINTINSTANCECLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClassEnum const * hkpConstraintInstanceConstraintPriorityEnum;
extern hkClassEnum const * hkpConstraintInstanceInstanceTypeEnum;
extern hkClassEnum const * hkpConstraintInstanceAddReferencesEnum;
extern hkClassEnum const * hkpConstraintInstanceCloningModeEnum;
extern hkClassEnum const * hkpConstraintInstanceOnDestructionRemapInfoEnum;
extern hkTypeInfo const hkpConstraintInstanceSmallArraySerializeOverrideTypeTypeInfo;

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpConstraintDataClass;
extern hkClass const hkpModifierConstraintAtomClass;
extern hkClass const hkpEntityClass;
extern hkClass const hkpConstraintInstanceSmallArraySerializeOverrideTypeClass;
extern hkClass const hkpConstraintInstanceClass;
extern hkTypeInfo const hkpConstraintInstanceTypeInfo;


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTINSTANCECLASS_H__

