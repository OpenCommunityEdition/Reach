#pragma once
#ifndef __HKPCONSTRAINTCHAININSTANCE_H__
#define __HKPCONSTRAINTCHAININSTANCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkClass.h"

#include "havok/hkpdynamics/hkpConstraintChainDataClass.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpdynamics/hkpEntity.h"

class hkpConstraintChainInstanceAction;

class hkpConstraintChainInstance : public hkpConstraintInstance
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int size);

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
    inline hkpConstraintChainData * getData() const
    {
        return static_cast<hkpConstraintChainData *>(m_data);
    }
    void addEntity(hkpEntity * entity);

    inline void insertEntityAtFront(hkpEntity * entity)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Chain/hkpConstraintChainInstance.h"
#line 76
        HK_ASSERT2(0xad6d5d44, m_owner == HK_NULL, "Cannot add entities when constraint chain is added to the world");
#line 77
        HK_ASSERT2(0xad7877dd, m_chainedEntities.getSize() <= getData()->getNumConstraintInfos(), "Cannot add anymore entities to the chain -- pivots not specified.");
#pragma pop_macro("__FILE_HAVOK__")
        m_chainedEntities.insertAt(0, entity);
        entity->addReference();
    }

    inline int getNumConstraints()
    {
        return hkMath::max2(0, m_chainedEntities.getSize() - 1);
    }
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

