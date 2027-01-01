#pragma once
#ifndef __HKPCONSTRAINTCOLLISIONFILTER_H__
#define __HKPCONSTRAINTCOLLISIONFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpPairCollisionFilter.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"

class hkpConstraintCollisionFilter : public hkpPairCollisionFilter, public hkpConstraintListener
{
public:
    explicit hkpConstraintCollisionFilter(hkpCollisionFilter const * childFilter);
    virtual ~hkpConstraintCollisionFilter();
    void updateFromWorld(hkpWorld * world);
    virtual void constraintAddedCallback(hkpConstraintInstance * constraint);
    virtual void constraintRemovedCallback(hkpConstraintInstance * constraint);
    void _constraintBreakingCallbackImmediate(hkpConstraintInstance * constraint, hkBool broken);
    virtual void constraintBreakingCallback(hkpConstraintBrokenEvent const & event);
    virtual void constraintRepairedCallback(hkpConstraintRepairedEvent const & event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTCOLLISIONFILTER_H__

