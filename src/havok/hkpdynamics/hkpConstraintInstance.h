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
struct hkpModifierConstraintAtom;
class hkpConstraintTrackerData;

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
    friend class hkpSimpleConstraintContactMgr;

public:
    void * getRuntime() const;
    class hkpRigidBody * getRigidBodyA() const;
    class hkpRigidBody * getRigidBodyB() const;
    hkpConstraintData * getDataRw() const;
    static void * operator new(unsigned int size);
    hkpConstraintInstance(hkpEntity * a, hkpEntity * b, hkpConstraintData * data, ConstraintPriority priority);
    ConstraintPriority getPriority() const;
    void setPriority(ConstraintPriority priority);
    char const * getName() const;
    void setName(char const * name);
    hkpConstraintOwner * getOwner() const;
    void setOwner(hkpConstraintOwner * owner);
    void setFixedRigidBodyPointersToZero(hkpWorld * world);
    void pointNullsToFixedRigidBody();
    class hkpSimulationIsland * getSimulationIsland();
    virtual ~hkpConstraintInstance();
    virtual void entityAddedCallback(hkpEntity * entity);
    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void entityDeletedCallback(hkpEntity * entity);

    virtual InstanceType getType() const
    {
        return TYPE_NORMAL;
    }

    void setUserData(unsigned long data) { m_userData = data; }
    hkpConstraintData const * getData() const;
    hkBool isConstrainedToWorld() const;
    hkpConstraintInstance * clone(hkpEntity * bodyA, hkpEntity * bodyB, CloningMode mode = CLONE_INSTANCES_ONLY) const;
    void transform(class hkTransform const & transform);
    void getPivotsInWorld(hkVector4 & pivotAinW, hkVector4 & pivotBinW) const;
    void addConstraintListener(hkpConstraintListener * listener);
    void removeConstraintListener(hkpConstraintListener * listener);
    void setVirtualMassInverse(hkVector4 const & invMassA, hkVector4 const & invMassB);
    void enable();
    void disable();
    void setEnabled(hkBool state);
    hkBool isEnabled();
    void replaceEntity(hkpEntity * oldEntity, hkpEntity * newEntity);
    hkpEntity * getOtherEntity(hkpEntity const * entity) const;
    hkpEntity * getEntityA() const;
    hkpEntity * getEntityB() const;
    hkpEntity * getMasterEntity() const;
    hkpEntity * getSlaveEntity() const;
    hkConstraintInternal * getInternal() { return m_internal; }

    hkpConstraintOwner * m_owner;
    hkpConstraintData * m_data;
    hkpModifierConstraintAtom * getConstraintModifiers() const;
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

// The solver keeps its callback requests alongside the atom stream.
struct __declspec(align(16)) hkConstraintInternal
{
    enum CallbackRequest
    {
        CALLBACK_REQUEST_NONE = 0,
        CALLBACK_REQUEST_NEW_CONTACT_POINT = 1,
        CALLBACK_REQUEST_SETUP_PPU_ONLY = 2,
        CALLBACK_REQUEST_SETUP_CALLBACK = 4,
        CALLBACK_REQUEST_CONTACT_POINT_CALLBACK = 8
    };

    hkConstraintInternal() {}
    void clearConstraintInfo()
    {
        m_numSolverResults = 0;
        m_numSolverElemTemps = 0;
        m_sizeOfSchemas = 0;
    }
    void getConstraintInfo(struct hkpConstraintInfo & info) const;
    void addConstraintInfo(struct hkpConstraintInfo const & info);
    void subConstraintInfo(struct hkpConstraintInfo const & info);
    hkpEntity * getMasterEntity() const;
    hkpEntity * getSlaveEntity() const;
    hkpEntity * getOtherEntity(hkpEntity const * entity) const;
    hkpConstraintAtom * getAtoms() const;
    hkUint16 getAtomsSize() const;

    hkpConstraintInstance * m_constraint;
    hkpEntity * m_entities[2];
    hkpConstraintAtom const * m_atoms;
    hkUint16 m_atomsSize;
    hkUint8 m_callbackRequest;
    hkEnum<hkpConstraintInstance::ConstraintPriority, hkUint8> m_priority;
    hkUint16 m_sizeOfSchemas;
    hkUint16 m_numSolverResults;
    hkUint16 m_numSolverElemTemps;
    hkUint8 m_whoIsMaster;
    hkBool m_isNormalType;
    void * m_runtime;
    hkUint16 m_runtimeSize;
    hkUint16 m_slaveIndex;
};

struct hkpConstraintBrokenEvent
{
    hkpConstraintBrokenEvent(
        hkpWorld * world,
        hkpConstraintInstance * constraintInstance,
        hkClass const * eventSource,
        hkpConstraintTrackerData * eventSourceDetails)
        : m_world(world),
          m_constraintInstance(constraintInstance),
          m_eventSource(eventSource),
          m_eventSourceDetails(eventSourceDetails),
          m_actualImpulse(0.0f),
          m_impulseLimit(0.0f)
    {
    }

    hkpWorld * m_world;
    hkpConstraintInstance * m_constraintInstance;
    hkClass const * m_eventSource;
    hkpConstraintTrackerData * m_eventSourceDetails;
    float m_actualImpulse;
    float m_impulseLimit;
};

struct hkpConstraintRepairedEvent
{
    hkpConstraintRepairedEvent(
        hkpWorld * world,
        hkpConstraintInstance * constraintInstance,
        hkClass const * eventSource,
        hkpConstraintTrackerData * eventSourceDetails)
        : m_world(world),
          m_constraintInstance(constraintInstance),
          m_eventSource(eventSource),
          m_eventSourceDetails(eventSourceDetails)
    {
    }

    hkpWorld * m_world;
    hkpConstraintInstance * m_constraintInstance;
    hkClass const * m_eventSource;
    hkpConstraintTrackerData * m_eventSourceDetails;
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

inline hkpEntity * hkConstraintInternal::getOtherEntity(hkpEntity const * entity) const
{
    unsigned int a = reinterpret_cast<unsigned int>(m_entities[0]);
    unsigned int b = reinterpret_cast<unsigned int>(m_entities[1]);
    unsigned int e = reinterpret_cast<unsigned int>(entity);
    return reinterpret_cast<hkpEntity *>((a ^ b) ^ e);
}

inline hkpEntity * hkpConstraintInstance::getSlaveEntity() const
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/hkpConstraintInstance.inl"
#line 56
    HK_ASSERT2(0xf056d145, m_internal, "You cannot access the slave entity, this constraint is not added to the world yet");
#pragma pop_macro("__FILE_HAVOK__")
    return m_internal->getSlaveEntity();
}

#endif // __HKPCONSTRAINTINSTANCE_H__

