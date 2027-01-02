#pragma once
#ifndef __HKPWORLDOBJECT_H__
#define __HKPWORLDOBJECT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

#include "havok/hkpcollide/hkpLinkedCollidable.h"
#include "havok/hkbase/hkMultiThreadCheck.h"
#include "havok/hkbase/hkStringPtr.h"

class hkpProperty;
struct hkpPropertyValue;
class hkaiObjectData;
class hkpShape;
class hkpWorld;
class hkMotionState;
namespace hkWorldOperation { enum Result; }

class hkpWorldObject : public hkReferencedObject
{
public:
    explicit hkpWorldObject(hkFinishLoadedObjectFlag flag);

protected:
    virtual ~hkpWorldObject();

public:

    enum BroadPhaseType
    {
        BROAD_PHASE_ENTITY = 1,
        BROAD_PHASE_PHANTOM = 2,
        BROAD_PHASE_BORDER = 3
    };

    char const * getName() const { return m_name; }
    hkpWorld * getWorld() const
    {
        return m_world;
    }
    enum MtChecks { MT_CHECKS_ENABLED, MT_CHECKS_DISABLED };
    bool hasProperty(unsigned int key, MtChecks checks = MT_CHECKS_ENABLED) const;
    hkpPropertyValue getProperty(unsigned int key, MtChecks checks = MT_CHECKS_ENABLED) const;
    void addProperty(unsigned int key, hkpPropertyValue value);
    void editProperty(unsigned int key, hkpPropertyValue value, MtChecks checks = MT_CHECKS_ENABLED);
    void lockProperty(unsigned int key);
    void unlockProperty(unsigned int key);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    void markForWriteImpl();
    unsigned long getUserData() const;
    void setUserData(unsigned long data);
    void setName(char const * name);
    void checkReadWrite();
    hkaiObjectData * getAiObjectData() const;
    void setAiObjectData(hkaiObjectData * data);
    void * getTreeData() const;
    void setTreeData(void * data);
    hkpPropertyValue removeProperty(unsigned int key);

    void markForRead();
    void unmarkForRead();
    void markForWrite();
    void unmarkForWrite();
    hkBool isAddedToWorld() const;
    void checkReadOnly() const;

    hkpCollidable const * getCollidable() const;
    hkpLinkedCollidable * getLinkedCollidable();
    hkpLinkedCollidable const * getLinkedCollidable() const;
    inline hkpLinkedCollidable const * getCollidableMtUnchecked() const
    {
        return &m_collidable;
    }

    virtual hkWorldOperation::Result setShape(hkpShape const * shape);

    hkMultiThreadCheck const & getMultiThreadCheck() const;
    void copyProperties(hkpWorldObject const * other);
    hkpCollidable * getCollidableRw();
    hkMultiThreadCheck & getMultiThreadCheck();


    friend class hkpSimulationIsland;
    friend class hkpWorldOperationUtil;
    friend class hkpWorld;

protected:
    hkpWorldObject(hkpShape const * shape, BroadPhaseType type);
    virtual hkMotionState * getMotionState() = 0;

    void setWorld(hkpWorld * world) { m_world = world; }

    hkpWorld * m_world;
    unsigned long m_userData;
    hkpLinkedCollidable m_collidable;
    hkMultiThreadCheck m_multiThreadCheck;
    hkStringPtr m_name;
    hkArray<hkpProperty> m_properties;
    hkaiObjectData * m_aiData;
    void * m_treeData;
};

/* ---------- prototypes */

hkpWorldObject * hkGetWorldObject(hkpCollidable const * collidable);

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpdynamics/hkpPropertyClass.h"
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/hkpWorldObject.inl"
inline hkpWorldObject::~hkpWorldObject()
{
#line 20
    HK_ASSERT2(0x3933b5a9, getWorld() == HK_NULL, "hkpWorldObject is in an hkpWorld and cannot be deleted.");
    if (m_collidable.getShape())
    {
        reinterpret_cast<hkReferencedObject const *>(m_collidable.getShape())->removeReference();
    }
    if (m_aiData)
    {
        reinterpret_cast<hkReferencedObject *>(m_aiData)->removeReference();
    }
}
#pragma pop_macro("__FILE_HAVOK__")

#endif // __HKPWORLDOBJECT_H__



