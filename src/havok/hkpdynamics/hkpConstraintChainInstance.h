#pragma once
#ifndef __HKPCONSTRAINTCHAININSTANCE_H__
#define __HKPCONSTRAINTCHAININSTANCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkClass.h"

class hkpConstraintChainData : public hkpConstraintData
{
public:
    virtual int getNumConstraintInfos() = 0;
};

class hkpConstraintChainInstanceAction;

class hkpConstraintChainInstance : public hkpConstraintInstance
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * object)
    {
        hkReferencedObject * referenced = static_cast<hkReferencedObject *>(object);
        hkMemoryRouter::getInstance().heap().blockFree(object, referenced->m_memSizeAndFlags);
    }

    explicit hkpConstraintChainInstance(hkFinishLoadedObjectFlag flag)
        : hkpConstraintInstance(flag), m_chainedEntities(flag)
    {
    }

    explicit hkpConstraintChainInstance(hkpConstraintChainData * data);
    void addEntity(hkpEntity * entity);
    virtual ~hkpConstraintChainInstance();
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual InstanceType getType() const
    {
        return TYPE_CHAIN;
    }

    hkArray<hkpEntity *> m_chainedEntities;
    hkpConstraintChainInstanceAction * m_action;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTCHAININSTANCE_H__

