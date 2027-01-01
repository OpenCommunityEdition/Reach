#pragma once
#ifndef __HKPMOUSESPRINGACTION_H__
#define __HKPMOUSESPRINGACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpUnaryAction.h"
#include "havok/hkbase/hkVector4.h"

class hkpMouseSpringAction : public hkpUnaryAction
{
public:
    static hkClass const & staticClass();

    explicit hkpMouseSpringAction(hkFinishLoadedObjectFlag flag)
        : hkpUnaryAction(flag)
    {
    }

    virtual void applyAction(hkStepInfo const & step);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual hkpAction * clone(hkArray<hkpEntity *> const & entities, hkArray<hkpPhantom *> const & phantoms) const;

    typedef void (*ApplyCallback)(hkpMouseSpringAction *, hkStepInfo const &, hkVector4 const &);

    static char s_name[];

    hkpMouseSpringAction(class hkpRigidBody * rigidBody);
    hkpMouseSpringAction(hkVector4 const & localPosition, hkVector4 const & mousePosition,
        float springDamping, float springElasticity, float objectDamping, class hkpRigidBody * body,
        hkArray<ApplyCallback> const * callbacks = 0);
    void setMaxRelativeForce(float maxForce);
    void setMousePosition(hkVector4 const & position);

    hkVector4 m_positionInRbLocal;
    hkVector4 m_mousePositionInWorld;
    float m_springDamping;
    float m_springElasticity;
    float m_maxRelativeForce;
    float m_objectDamping;
    unsigned int m_shapeKey;
    hkArray<ApplyCallback> m_applyCallbacks;
};

template<>
struct hkIsPodType<hkpMouseSpringAction::ApplyCallback> : public hkTraitBool<true>
{
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOUSESPRINGACTION_H__

