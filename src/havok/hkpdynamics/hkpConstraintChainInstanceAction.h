#pragma once
#ifndef __HKPCONSTRAINTCHAININSTANCEACTION_H__
#define __HKPCONSTRAINTCHAININSTANCEACTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpActionClass.h"

class hkpConstraintChainInstance;

class hkpConstraintChainInstanceAction : public hkpAction
{
protected:
    friend class hkpConstraintChainInstance;
    explicit hkpConstraintChainInstanceAction(hkpConstraintChainInstance * instance);
    static hkClass const & staticClass();

public:
    explicit hkpConstraintChainInstanceAction(hkFinishLoadedObjectFlag flag)
        : hkpAction(flag)
    {
    }

    virtual ~hkpConstraintChainInstanceAction()
    {
    }

    virtual void applyAction(hkStepInfo const & step);
    virtual void getEntities(hkArray<hkpEntity *> & entities);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual hkpAction * clone(hkArray<hkpEntity *> const & entities, hkArray<hkpPhantom *> const & phantoms) const;

    hkpConstraintChainInstance * getConstraintInstance();
    hkpConstraintChainInstance * m_constraintInstance;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTCHAININSTANCEACTION_H__

