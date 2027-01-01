#pragma once
#ifndef __HKPENTITYCLASS_H__
#define __HKPENTITYCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpMotionClass.h"

struct hkpEntityDefaultStruct
{
    int offsets[21];
    float damageMultiplier;
    unsigned int uid;
};

extern hkClass const hkpMaterialClass;
extern hkClass const hkpWorldObjectClass;
extern hkClass const hkpConstraintInstanceClass;
extern hkClass const hkLocalFrameClass;
extern hkClassEnum const * const hkpEntitySpuCollisionCallbackEventFilterEnum;
extern hkClass const hkpEntitySmallArraySerializeOverrideTypeClass;
extern hkTypeInfo const hkpEntitySmallArraySerializeOverrideTypeTypeInfo;
extern hkClass const hkpEntitySpuCollisionCallbackClass;
extern hkTypeInfo const hkpEntitySpuCollisionCallbackTypeInfo;
extern hkClass const hkpEntityExtendedListenersClass;
extern hkTypeInfo const hkpEntityExtendedListenersTypeInfo;
extern hkClass const hkpEntityClass;
extern hkTypeInfo const hkpEntityTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPENTITYCLASS_H__

