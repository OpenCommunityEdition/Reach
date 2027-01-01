#pragma once
#ifndef __HKPCONSTRAINEDSYSTEMFILTER_H__
#define __HKPCONSTRAINEDSYSTEMFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

#include "havok/hkpdynamics/hkpConstraintInstance.h"

// Default listener callbacks are empty in the retail reflection unit.
inline hkpConstraintListener::hkpConstraintListener() {}
inline hkpConstraintListener::~hkpConstraintListener() {}
inline void hkpConstraintListener::constraintAddedCallback(hkpConstraintInstance *) {}
inline void hkpConstraintListener::constraintRemovedCallback(hkpConstraintInstance *) {}
inline void hkpConstraintListener::constraintDeletedCallback(hkpConstraintInstance *) {}
inline void hkpConstraintListener::constraintBreakingCallback(hkpConstraintBrokenEvent const &) {}
inline void hkpConstraintListener::constraintRepairedCallback(hkpConstraintRepairedEvent const &) {}

extern hkClass const hkpConstrainedSystemFilterClass;

class hkpConstrainedSystemFilter : public hkpCollisionFilter, public hkpConstraintListener
{
public:
    static hkClass const & staticClass();

    explicit hkpConstrainedSystemFilter(hkFinishLoadedObjectFlag flag)
        : hkpCollisionFilter(flag)
    {
    }

    explicit hkpConstrainedSystemFilter(hkpCollisionFilter const * otherFilter);
    virtual ~hkpConstrainedSystemFilter();
    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const;
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const;

    virtual void constraintAddedCallback(hkpConstraintInstance * constraint);
    virtual void constraintRemovedCallback(hkpConstraintInstance * constraint);
    virtual hkClass const * getClassType() const
    {
        return &hkpConstrainedSystemFilterClass;
    }

    static hkInternalClassMember const Members[];
    hkpCollisionFilter * m_otherFilter;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINEDSYSTEMFILTER_H__

