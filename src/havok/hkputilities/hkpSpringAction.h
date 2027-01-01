#pragma once
#ifndef __HKPSPRINGACTION_H__
#define __HKPSPRINGACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpBinaryAction.h"
#include "havok/hkbase/hkVector4.h"

class hkpRigidBody;
class hkpSpringAction : public hkpBinaryAction
{
public:
    static hkClass const & staticClass();
    explicit hkpSpringAction(hkFinishLoadedObjectFlag flag);

    hkpSpringAction(hkpRigidBody * bodyA, hkpRigidBody * bodyB, unsigned long userData);
    void setPositionsInWorldSpace(hkVector4 const & pivotA, hkVector4 const & pivotB);
    void setPositionsInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB);
    virtual void applyAction(hkStepInfo const & step);
    virtual hkpAction * clone(hkArray<hkpEntity *> const & newEntities, hkArray<hkpPhantom *> const & newPhantoms) const;

    hkVector4 m_lastForce;
    hkVector4 m_positionAinA;
    hkVector4 m_positionBinB;
    float m_restLength;
    float m_strength;
    float m_damping;
    hkBool m_onCompression;
    hkBool m_onExtension;
};



/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSPRINGACTION_H__

