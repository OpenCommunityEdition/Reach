#pragma once
#ifndef __HKPDASHPOTACTION_H__
#define __HKPDASHPOTACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpBinaryAction.h"
#include "havok/hkbase/hkVector4.h"

class hkpRigidBody;
extern hkClass const hkpDashpotActionClass;

class hkpDashpotAction : public hkpBinaryAction
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    explicit hkpDashpotAction(hkFinishLoadedObjectFlag flag) : hkpBinaryAction(flag) {}
    hkpDashpotAction(hkpRigidBody * bodyA, hkpRigidBody * bodyB, unsigned long userData);
    virtual hkClass const * getClassType() const
    {
        return &hkpDashpotActionClass;
    }
    virtual void applyAction(hkStepInfo const & step);
    virtual hkpAction * clone(hkArray<hkpEntity *> const & newEntities, hkArray<hkpPhantom *> const & newPhantoms) const;

    hkVector4 m_point[2];
    float m_strength;
    float m_damping;
    hkVector4 m_impulse;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDASHPOTACTION_H__

