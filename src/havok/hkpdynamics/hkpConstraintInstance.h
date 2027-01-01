#pragma once
#ifndef __HKPCONSTRAINTINSTANCE_H__
#define __HKPCONSTRAINTINSTANCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkSmallArray.h"
#include "havok/hkbase/hkStringPtr.h"

class hkpConstraintOwner;
class hkpConstraintListener;
struct hkpModifierConstraintAtom;
struct hkConstraintInternal;

class hkpEntity;
class hkpWorld;
class hkpConstraintInstance;
struct hkpConstraintAtom;

// The solver keeps its callback requests alongside the atom stream.
struct hkConstraintInternal
{
    hkpConstraintInstance * m_constraint;
    hkpEntity * m_entities[2];
    hkpConstraintAtom const * m_atoms;
    hkUint16 m_atomsSize;
    hkUint8 m_callbackRequest;
    hkUint8 m_priority;
};

class hkpConstraintInstance : public hkReferencedObject
{
public:
    enum ConstraintPriority
    {
        PRIORITY_INVALID = 0,
        PRIORITY_PSI = 1,
        PRIORITY_SIMPLIFIED_TOI_UNUSED = 2,
        PRIORITY_TOI = 3,
        PRIORITY_TOI_HIGHER = 4,
        PRIORITY_TOI_FORCED = 5
    };

    enum InstanceType
    {
        TYPE_NORMAL = 0,
        TYPE_CHAIN = 1
    };

    enum AddReferences
    {
        DO_NOT_ADD_REFERENCES = 0,
        DO_ADD_REFERENCES = 1
    };

    enum CloningMode
    {
        CLONE_INSTANCES_ONLY = 0,
        CLONE_DATAS_WITH_MOTORS = 1,
        CLONE_FORCE_SHALLOW = 2
    };

    enum OnDestructionRemapInfo
    {
        ON_DESTRUCTION_REMAP = 0,
        ON_DESTRUCTION_REMOVE = 1,
        ON_DESTRUCTION_RESET_REMOVE = 2
    };

    struct SmallArraySerializeOverrideType
    {
        static hkClass const & staticClass();

        void * m_data;
        unsigned short m_size;
        unsigned short m_capacityAndFlags;
    };

    static hkClass const & staticClass();
    static struct hkInternalClassMember const Members[];

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpConstraintInstance * object = static_cast<hkpConstraintInstance *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpConstraintInstance(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_name(flag), m_uid(0xfffffff0)
    {
    }

protected:
    explicit hkpConstraintInstance(ConstraintPriority priority);

public:
    void * getRuntime() const;
    class hkpRigidBody * getRigidBodyA() const;
    class hkpRigidBody * getRigidBodyB() const;
    hkpConstraintData * getDataRw() const;
    static void * operator new(unsigned int size);
    hkpConstraintInstance(hkpEntity * a, hkpEntity * b, hkpConstraintData * data, ConstraintPriority priority);
    ConstraintPriority getPriority() const;
    char const * getName() const;
    void setName(char const * name);
    hkpConstraintOwner * getOwner() const;
    virtual ~hkpConstraintInstance();
    virtual void entityAddedCallback(hkpEntity * entity);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void entityDeletedCallback(hkpEntity * entity);

    virtual InstanceType getType() const
    {
        return TYPE_NORMAL;
    }

    hkpConstraintData const * getData() const;
    hkBool isConstrainedToWorld() const;
    hkpConstraintInstance * clone(hkpEntity * bodyA, hkpEntity * bodyB, CloningMode mode = CLONE_INSTANCES_ONLY) const;
    void transform(class hkTransform const & transform);
    hkpEntity * getOtherEntity(hkpEntity const * entity) const;
    hkpEntity * getEntityA() const;
    hkpEntity * getEntityB() const;

    hkpConstraintOwner * m_owner;
    hkpConstraintData * m_data;
    hkpModifierConstraintAtom * m_constraintModifiers;
    hkpEntity * m_entities[2];
    hkEnum<ConstraintPriority, unsigned char> m_priority;
    hkBool m_wantRuntime;
    hkEnum<OnDestructionRemapInfo, unsigned char> m_destructionRemapInfo;
    hkSmallArray<hkpConstraintListener *> m_listeners;
    hkStringPtr m_name;
    unsigned long m_userData;
    hkConstraintInternal * m_internal;
    unsigned int m_uid;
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

