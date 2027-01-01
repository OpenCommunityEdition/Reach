#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpdynamics/hkpWorldObject.h"
#include "havok/hkpdynamics/hkpPropertyClass.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkbase/hkStatisticsCollector.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\hkpWorldObject.cpp"

hkpWorldObject::hkpWorldObject(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_collidable(flag), m_name(flag), m_properties(flag)
{
    if (flag.m_finishing)
    {
        m_collidable.setOwner(this);
    }
}

hkpWorldObject::hkpWorldObject(hkpShape const * shape, BroadPhaseType type)
    : m_world(HK_NULL), m_userData(0), m_collidable(shape, HK_NULL, type),
      m_aiData(HK_NULL), m_treeData(reinterpret_cast<void *>(-1))
{
    m_collidable.setOwner(this);
    if (shape)
    {
        shape->addReference();
    }
}

hkWorldOperation::Result hkpWorldObject::setShape(hkpShape const * shape)
{
#line 51
    HK_ASSERT2(0xad45fe22, false, "This function must be overridden in derived classes, if it's to be used.");
    return hkWorldOperation::DONE;
}

void hkpWorldObject::addProperty(unsigned int key, hkpPropertyValue value)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    for (int i = 0; i < m_properties.getSize(); ++i)
    {
        if (m_properties[i].m_key == key)
        {
#line 83
            HK_ASSERT2(0x26ca3b52, 0, "You are trying to add a property to a world object, where a property of that type already exists");
            return;
        }
    }
    hkpProperty & property = m_properties.expandOne();
    property.m_value = value;
    property.m_key = key;
}

hkpPropertyValue hkpWorldObject::removeProperty(unsigned int key)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    for (int i = 0; i < m_properties.getSize(); ++i)
    {
        if (m_properties[i].m_key == key)
        {
            hkpProperty property = m_properties[i];
            m_properties.removeAtAndCopy(i);
            return property.m_value;
        }
    }
#line 106
    HK_ASSERT2(0x62ee448b, 0, "You are trying to remove a property from a world object, where a property of that type does not exist");
    hkpPropertyValue value;
    value.m_data = 0;
    return value;
}

void hkpWorldObject::editProperty(unsigned int key, hkpPropertyValue value, MtChecks checks)
{
    if (checks == MT_CHECKS_ENABLED && m_world && m_world->m_propertyMasterLock)
    {
        hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
    }
    for (int i = 0; i < m_properties.getSize(); ++i)
    {
        if (m_properties[i].m_key == key)
        {
            m_properties[i].m_value = value;
            return;
        }
    }
#line 132
    HK_ASSERT2(0x6c6f226b, 0, "You are trying to update a property of a world object, where a property of that type does not exist");
}

void hkpWorldObject::lockProperty(unsigned int key)
{
    if (!m_world || !m_world->m_propertyMasterLock)
    {
        return;
    }
    m_world->m_propertyMasterLock->enter();
}

void hkpWorldObject::unlockProperty(unsigned int key)
{
    if (!m_world || !m_world->m_propertyMasterLock)
    {
        return;
    }
    m_world->m_propertyMasterLock->leave();
}

void hkpWorldObject::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addReferencedObject("Shape", m_collidable.getShape(), 0);
    collector->addArray("CollAgtPtr", m_collidable.getCollisionEntriesNonDeterministic());
    collector->addArray("Properties", m_properties);
    if (m_collidable.m_boundingVolumeData.hasAllocations())
    {
        collector->addNormalChunk("ChildShapeAabbs", m_collidable.m_boundingVolumeData.m_childShapeAabbs,
            m_collidable.m_boundingVolumeData.m_capacityChildShapeAabbs * sizeof(hkAabbUint32), 0);
        collector->addNormalChunk("ChildShapeAabbs", m_collidable.m_boundingVolumeData.m_childShapeKeys,
            m_collidable.m_boundingVolumeData.m_capacityChildShapeAabbs * sizeof(unsigned int), 0);
    }
}

void hkpWorldObject::markForWriteImpl()
{
    if (m_world)
    {
#line 172
        HK_ASSERT2(0x0f0213de, !m_world->m_multiThreadCheck.isMarkedForReadRecursive(), "You cannot mark an entity read write, if it is already marked as read only by the hkpWorld::markForRead(RECURSIVE)");
    }
    getMultiThreadCheck().markForWrite();
}

void hkpWorldObject::checkReadWrite()
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
}

void hkpWorldObject::checkReadOnly() const
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);
}

hkaiObjectData * hkpWorldObject::getAiObjectData() const
{
    return m_aiData;
}

void hkpWorldObject::setAiObjectData(hkaiObjectData * data)
{
    hkReferencedObject * object = reinterpret_cast<hkReferencedObject *>(data);
    object->addReference();
    if (m_aiData)
    {
        reinterpret_cast<hkReferencedObject *>(m_aiData)->removeReference();
    }
    m_aiData = reinterpret_cast<hkaiObjectData *>(object);
}

void hkpWorldObject::setTreeData(void * data)
{
    m_treeData = data;
}

void * hkpWorldObject::getTreeData() const
{
    return m_treeData;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Agent/Collidable/hkpCollidable.inl"

void hkpCollidable::setOwner(void * owner)
{
    int ownerOffset = hkGetByteOffsetInt(this, owner);
#line 97
    HK_ASSERT(0xf0232323, ownerOffset > -128 && ownerOffset<127);
    m_ownerOffset = static_cast<signed char>(ownerOffset);
}

hkpLinkedCollidable::hkpLinkedCollidable(hkpShape const * shape, hkMotionState const * motion, int type)
    : hkpCollidable(shape, motion, type)
{
}

hkpProperty::hkpProperty()
{
}
