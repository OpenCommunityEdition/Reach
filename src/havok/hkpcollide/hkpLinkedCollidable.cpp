#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkpcollide/hkpLinkedCollidable.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"

#define __FILE_HAVOK__ ".\\Agent3\\Machine\\Nn\\hkpLinkedCollidable.cpp"

bool cmpLessCollisionEntries(hkpLinkedCollidable::CollisionEntry const & a, hkpLinkedCollidable::CollisionEntry const & b)
{
    return a.m_partner->getBroadPhaseHandle()->m_id < b.m_partner->getBroadPhaseHandle()->m_id;
}

void hkpLinkedCollidable::getCollisionEntriesSorted(hkArray<CollisionEntry> & entries) const
{
    entries = m_collisionEntries;
    hkpEntity const * entity = static_cast<hkpEntity const *>(getOwner());
    if (entity->isFixed())
    {
        hkAlgorithm::quickSort(entries.begin(), entries.getSize(), cmpLessCollisionEntries);
    }
}

hkArray<hkpLinkedCollidable::CollisionEntry> const & hkpLinkedCollidable::getCollisionEntriesDeterministicUnchecked() const
{
    return m_collisionEntries;
}

hkArray<hkpLinkedCollidable::CollisionEntry> & hkpLinkedCollidable::getCollisionEntriesDeterministicUnchecked()
{
    return m_collisionEntries;
}

void hkpLinkedCollidable::sortEntries()
{
#line 63
    HK_ASSERT(0xad234666, hkGetRigidBody(this) != HK_NULL);
    if (hkGetRigidBody(this)->getWorld())
    {
        hkGetRigidBody(this)->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    hkAlgorithm::quickSort(m_collisionEntries.begin(), m_collisionEntries.getSize(), cmpLessCollisionEntries);

    for (int i = 0; i < m_collisionEntries.getSize(); ++i)
    {
        CollisionEntry & entry = m_collisionEntries[i];
        int index = this == entry.m_agentEntry->getCollidableB();
        entry.m_agentEntry->m_agentIndexOnCollidable[index] = static_cast<unsigned short>(i);
    }
}
