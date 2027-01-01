#pragma once
#ifndef __HKPREORIENTACTION_H__
#define __HKPREORIENTACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpUnaryAction.h"
#include "havok/hkbase/hkVector4.h"

class hkpReorientAction : public hkpUnaryAction
{
public:
    hkpReorientAction();
    hkpReorientAction(class hkpRigidBody * body, hkVector4 const & rotationAxis,
        hkVector4 const & upAxis, float strength, float damping);
    static hkClass const & staticClass();

    explicit hkpReorientAction(hkFinishLoadedObjectFlag flag)
        : hkpUnaryAction(flag)
    {
    }

    virtual void applyAction(hkStepInfo const & step);
    virtual hkpAction * clone(hkArray<hkpEntity *> const & entities, hkArray<hkpPhantom *> const & phantoms) const;

    hkVector4 m_rotationAxis;
    hkVector4 m_upAxis;
    float m_strength;
    float m_damping;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPREORIENTACTION_H__

