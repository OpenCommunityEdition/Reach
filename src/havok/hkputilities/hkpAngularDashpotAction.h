#pragma once
#ifndef __HKPANGULARDASHPOTACTION_H__
#define __HKPANGULARDASHPOTACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpBinaryAction.h"
#include "havok/hkbase/hkQuaternion.h"

class hkpRigidBody;
extern hkClass const hkpAngularDashpotActionClass;

class hkpAngularDashpotAction : public hkpBinaryAction
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    explicit hkpAngularDashpotAction(hkFinishLoadedObjectFlag flag) : hkpBinaryAction(flag) {}
    hkpAngularDashpotAction(hkpRigidBody * bodyA, hkpRigidBody * bodyB, unsigned long userData);
    virtual hkClass const * getClassType() const
    {
        return &hkpAngularDashpotActionClass;
    }
    virtual void applyAction(hkStepInfo const & step);
    virtual hkpAction * clone(hkArray<hkpEntity *> const & newEntities, hkArray<hkpPhantom *> const & newPhantoms) const;

    hkQuaternion m_rotation;
    float m_strength;
    float m_damping;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPANGULARDASHPOTACTION_H__

