#pragma once
#ifndef __HKPCONSTRAINTPIVOTSUTIL_H__
#define __HKPCONSTRAINTPIVOTSUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"

class hkpConstraintData;
class hkVector4;
class hkTransform;
class hkpWorld;
class hkpShape;

class hkpConstraintPivotsUtil
{
public:
    static hkBool constraintSupportsPivotGetSet(hkpConstraintData const * data);
    static hkVector4 const & getPivotA(hkpConstraintData const * data);
    static hkVector4 const & getPivotB(hkpConstraintData const * data);
    static void setPivot(hkpConstraintData * data, hkVector4 const & pivot, int index);
    static void setPivotTransform(hkpConstraintData * data, hkTransform const & transform, int index);
    static void getPivotTransform(hkpConstraintData const * data, int index, hkTransform & transform);
    static unsigned int findClosestShapeKey(hkpWorld const * world, hkpShape const * shape, hkVector4 const & pivot);
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTPIVOTSUTIL_H__

