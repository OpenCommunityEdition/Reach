#pragma once
#ifndef __HKPUNARYACTION_H__
#define __HKPUNARYACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpActionClass.h"

extern hkClass const hkpUnaryActionClass;

class hkpUnaryAction : public hkpAction
{
public:
    static hkInternalClassMember const Members[];

    class hkpRigidBody * getRigidBody();
    hkpUnaryAction(hkpEntity * entity, unsigned long userData);
    void setEntity(hkpEntity * entity);
    hkpEntity * getEntity() { return m_entity; }

    explicit hkpUnaryAction(hkFinishLoadedObjectFlag flag)
        : hkpAction(flag)
    {
    }

    virtual ~hkpUnaryAction();
    virtual hkClass const * getClassType() const
    {
        return &hkpUnaryActionClass;
    }

    virtual void getEntities(hkArray<hkpEntity *> & entities);
    virtual void entityRemovedCallback(hkpEntity * entity);

    hkpEntity * m_entity;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPUNARYACTION_H__

