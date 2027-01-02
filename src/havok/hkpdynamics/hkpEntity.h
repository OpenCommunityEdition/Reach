#pragma once
#ifndef __HKPENTITY_H__
#define __HKPENTITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWorldObject.h"

#include "havok/hkbase/hkSmallArray.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkpdynamics/hkpMaterial.h"
#include "havok/hkpdynamics/hkpKeyframedRigidMotion.h"

class hkpEntityListener;
class hkpEntityActivationListener;
class hkpContactListener;
class hkpAction;
class hkpSimulationIsland;
class hkLocalFrame;
class hkpLimitContactImpulseUtil;
class hkpDynamicsContactMgr;
class hkdBreakableBody;
struct hkConstraintInternal;

class hkpEntity : public hkpWorldObject
{
public:
    static void * operator new(unsigned int size);
    hkReferencedObject const * iMustBeDerivedFromReferencedObject() const { return this; }
    hkpMaterial & getMaterial();
    hkpMaterial const & getMaterial() const;
    hkBool isFixedOrKeyframed() const;
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    enum SpuCollisionCallbackEventFilter
    {
        SPU_SEND_NONE = 0,
        SPU_SEND_CONTACT_POINT_ADDED = 1,
        SPU_SEND_CONTACT_POINT_PROCESS = 2,
        SPU_SEND_CONTACT_POINT_REMOVED = 4,
        SPU_SEND_CONTACT_POINT_ADDED_OR_PROCESS = SPU_SEND_CONTACT_POINT_ADDED | SPU_SEND_CONTACT_POINT_PROCESS
    };

    struct SmallArraySerializeOverrideType
    {
        static hkClass const & staticClass();

        void * m_data;
        hkUint16 m_size;
        hkUint16 m_capacityAndFlags;
    };

    struct SpuCollisionCallback
    {
        static hkClass const & staticClass();
        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpEntity::SpuCollisionCallback) && hkSingleton<hkError>::getInstance().message(
                    hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkpEntity::SpuCollisionCallback)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Entity/hkpEntity.h", 343))
            {
                __debugbreak();
            }
            return storage;
        }

        SpuCollisionCallback()
            : m_util(HK_NULL)
            , m_capacity(0)
            , m_eventFilter(SPU_SEND_CONTACT_POINT_ADDED_OR_PROCESS)
            , m_userFilter(0x01)
        {
        }

        explicit SpuCollisionCallback(hkFinishLoadedObjectFlag flag)
        {
            // Preserve the serialized callback filters.
        }

        void * m_util;
        hkUint16 m_capacity;
        hkUint8 m_eventFilter;
        hkUint8 m_userFilter;
    };

    struct ExtendedListeners
    {
        static hkClass const & staticClass();
        static void * operator new(unsigned int nbytes)
        {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Entity/hkpEntity.h"
#line 372
            HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkpEntity::ExtendedListeners));
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")
            void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
            return memory;
        }

        static void operator delete(void * object)
        {
            if (object)
            {
                hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(ExtendedListeners));
            }
        }

        hkSmallArray<hkpEntityActivationListener *> m_activationListeners;
        hkSmallArray<hkpEntityListener *> m_entityListeners;
    };

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }
    static void operator delete(void * object)
    {
        hkpEntity * entity = static_cast<hkpEntity *>(object);
        hkMemoryRouter::getInstance().heap().blockFree(object, entity->m_memSizeAndFlags);
    }

    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    explicit hkpEntity(hkFinishLoadedObjectFlag flag);
    virtual ~hkpEntity();
    void addContactListener(hkpContactListener * listener);
    void removeContactListener(hkpContactListener * listener);
    void addEntityListener(hkpEntityListener * listener);
    void removeEntityListener(hkpEntityListener * listener);
    void addEntityActivationListener(hkpEntityActivationListener * listener);
    void removeEntityActivationListener(hkpEntityActivationListener * listener);
    hkpDynamicsContactMgr * findContactMgrTo(hkpEntity const * entity) const;

    hkSmallArray<hkpEntityListener *> const & getEntityListeners() const
    {
        checkReadOnly();
        if (!m_extendedListeners)
        {
            const_cast<hkpEntity *>(this)->m_extendedListeners = new ExtendedListeners;
        }
        return m_extendedListeners->m_entityListeners;
    }

    hkUint16 getContactPointCallbackDelay() const;
    bool areContactListenersAdded() const;
    hkBool isActive() const;
    hkBool isFixed() const;
    void activate();
    void deactivate();
    void activateAsCriticalOperation();
    void deactivateAsCriticalOperation();
    class hkpSimulationIsland * getSimulationIsland() const;
    int getNumConstraints() const;
    class hkpConstraintInstance const * getConstraint(int index) const;
    int getNumActions() const;
    hkpAction * getAction(int i);
    unsigned int getUid() const;
    void sortConstraintsSlavesDeterministically();
    class hkpConstraintInstance * getConstraint(int index);
    void getAllConstraints(hkArray<hkpConstraintInstance *> & constraints);
    hkSmallArray<hkConstraintInternal> const & getConstraintMasters() const
    {
        return getConstraintMastersImpl();
    }
    hkSmallArray<hkConstraintInternal> & getConstraintMastersRw()
    {
        return getConstraintMastersRwImpl();
    }
    hkArray<hkpConstraintInstance *> const & getConstraintSlaves() const
    {
        return getConstraintSlavesImpl();
    }
    virtual void deallocateInternalArrays();
    virtual hkMotionState * getMotionState();
    hkpMotion * getMotion();
    void setCachedShapeData(class hkpWorld const * world, hkpShape const * shape);
    void updateCachedAabb();

    hkpMaterial m_material;
    hkpLimitContactImpulseUtil * m_limitContactImpulseUtil;
    float m_damageMultiplier;
    hkdBreakableBody * m_breakableBody;
    unsigned int m_solverData;
    hkUint16 m_storageIndex;
    hkUint16 m_contactPointCallbackDelay;
    hkSmallArray<hkConstraintInternal> m_constraintsMaster;
    hkArray<hkpConstraintInstance *> m_constraintsSlave;
    hkArray<hkUint8> m_constraintRuntime;
    hkpSimulationIsland * m_simulationIsland;
    hkInt8 m_autoRemoveLevel;
    hkUint8 m_numShapeKeysInContactPointProperties;
    hkUint8 m_responseModifierFlags;
    unsigned int m_uid;
    SpuCollisionCallback m_spuCollisionCallback;
    hkpMaxSizeMotion m_motion;
    hkSmallArray<hkpContactListener *> m_contactListeners;
    hkSmallArray<hkpAction *> m_actions;
    hkRefPtr<hkLocalFrame> m_localFrame;
    ExtendedListeners * m_extendedListeners;

protected:
    explicit hkpEntity(hkpShape const * shape);
    hkSmallArray<hkConstraintInternal> const & getConstraintMastersImpl() const;
    hkSmallArray<hkConstraintInternal> & getConstraintMastersRwImpl();
    hkArray<hkpConstraintInstance *> const & getConstraintSlavesImpl() const;
};

class hkpEntityListener
{
public:
    virtual ~hkpEntityListener() {}
    virtual void entityAddedCallback(hkpEntity *) {}
    virtual void entityRemovedCallback(hkpEntity *) {}
    virtual void entityShapeSetCallback(hkpEntity * entity)
    {
        if (entity->getWorld())
        {
            entityRemovedCallback(entity);
            entityAddedCallback(entity);
        }
    }
    virtual void entitySetMotionTypeCallback(hkpEntity *) {}
    virtual void entityDeletedCallback(hkpEntity *) {}
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline unsigned int hkpEntity::getUid() const
{
    return m_uid;
}

#endif // __HKPENTITY_H__

