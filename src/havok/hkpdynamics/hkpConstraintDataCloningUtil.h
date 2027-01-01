#pragma once
#ifndef __HKPCONSTRAINTDATACLONINGUTIL_H__
#define __HKPCONSTRAINTDATACLONINGUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpConstraintData;

class hkpConstraintDataCloningUtil
{
public:
    static hkpConstraintData * cloneIfCanHaveMotors(hkpConstraintData const * data);
    static hkpConstraintData * deepClone(hkpConstraintData const * data);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTDATACLONINGUTIL_H__

