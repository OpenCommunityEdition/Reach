#pragma once
#ifndef __HKPCONSTRAINTUTILS_H__
#define __HKPCONSTRAINTUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkResult.h"

class hkpConstraintInstance;
class hkpConstraintData;
class hkpConstraintMotor;
class hkVector4;

class hkpConstraintUtils
{
public:
    static hkpConstraintInstance * convertToPowered(hkpConstraintInstance const * constraint,
        hkpConstraintMotor * motor, hkBool active);
    static hkpConstraintInstance * convertToLimits(hkpConstraintInstance * constraint);
    static hkResult getConstraintPivots(hkpConstraintInstance const * constraint, hkVector4 & pivotA, hkVector4 & pivotB);
    static hkResult getConstraintMotors(hkpConstraintData const * data, hkpConstraintMotor * & twist,
        hkpConstraintMotor * & cone, hkpConstraintMotor * & plane);
    static hkBool checkAndFixConstraint(hkpConstraintInstance const * constraint, float maxDistance, float factor);
    static void setHingePivotToOptimalPosition(hkpConstraintInstance * constraint);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTUTILS_H__

