#pragma once
#ifndef __HKPCONSTRAINTINSTANCE_H__
#define __HKPCONSTRAINTINSTANCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"

class hkpEntity;
class hkpWorld;

class hkpConstraintInstance : public hkReferencedObject
{
public:
    hkpConstraintData const * getData() const;
    hkpEntity * getEntityA() const;
    hkpEntity * getEntityB() const;
};

struct hkpConstraintBrokenEvent
{
    hkpWorld * m_world;
    hkpConstraintInstance * m_constraintInstance;
};

struct hkpConstraintRepairedEvent
{
    hkpWorld * m_world;
    hkpConstraintInstance * m_constraintInstance;
};

class hkpConstraintListener
{
public:
    hkpConstraintListener();
    virtual ~hkpConstraintListener();
    virtual void constraintAddedCallback(hkpConstraintInstance * constraint);
    virtual void constraintRemovedCallback(hkpConstraintInstance * constraint);
    virtual void constraintDeletedCallback(hkpConstraintInstance * constraint);
    virtual void constraintBreakingCallback(hkpConstraintBrokenEvent const & event);
    virtual void constraintRepairedCallback(hkpConstraintRepairedEvent const & event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTINSTANCE_H__

