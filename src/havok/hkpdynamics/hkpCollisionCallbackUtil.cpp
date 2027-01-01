/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpdynamics/hkpCollisionCallbackUtil.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpdynamics/hkpEntityCallbackUtil.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"

#define __FILE_HAVOK__ ".\\Collide\\ContactListener\\Util\\hkpCollisionCallbackUtil.cpp"

/* ---------- public code */

void hkpCollisionCallbackUtil::addCollisionCallbackUtil(hkpWorld * world)
{
    if (world->m_collisionCallbackUtil)
    {
#line 19
        HK_ASSERT2(0x78dea5a2, world->m_collisionCallbackUtil->m_count < hkUint32( -1 ), "The hkpCollisionCallbackUtil counter is incorrect (or you've added the hkpCollisionCallbackUtil way too many times).");
        ++world->m_collisionCallbackUtil->m_count;
    }
    else
    {
        hkpCollisionCallbackUtil * util = new hkpCollisionCallbackUtil();
        world->m_collisionCallbackUtil = util;
        world->addWorldDeletionListener(util);
        world->addConstraintListener(util);
        util->m_endOfStepCallbackUtil.addToWorld(world);
    }
}

void hkpCollisionCallbackUtil::removeCollisionCallbackUtil(hkpWorld * world)
{
#line 34
    HK_ASSERT2(0xc7b1ef89, world->m_collisionCallbackUtil, "No collisionCallbackUtil was added to this world.");
    hkpCollisionCallbackUtil * util = world->m_collisionCallbackUtil;
    --util->m_count;
    if (!util->m_count)
    {
        util->m_endOfStepCallbackUtil.removeFromWorld(world);
        world->removeConstraintListener(util);
        world->removeWorldDeletionListener(util);
        util->removeReference();
    }
}

void hkpCollisionCallbackUtil::worldDeletedCallback(hkpWorld * world)
{
    m_endOfStepCallbackUtil.removeFromWorld(world);
    world->removeConstraintListener(this);
    world->removeWorldDeletionListener(this);
    removeReference();
}

void hkpCollisionCallbackUtil::constraintAddedCallback(hkpConstraintInstance * constraint)
{
    HK_MONITOR_TIMER("TtCollLtUtil");
    hkpConstraintData const * data = constraint->getData();
    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_CONTACT)
    {
        hkpSimpleContactConstraintData const * contactData = static_cast<hkpSimpleContactConstraintData const *>(data);
        hkpSimpleConstraintContactMgr * mgr = contactData->getSimpleConstraintContactMgr();
        hkpRigidBody * bodyA = constraint->getRigidBodyA();
        hkpRigidBody * bodyB = constraint->getRigidBodyB();
        hkpCollisionEvent event(hkpCollisionEvent::SOURCE_WORLD, bodyA, bodyB, mgr);
        hkpWorld * world = bodyA->getWorld();
        hkpWorldCallbackUtil::fireContactConstraintAddedCallback(world, event);
        event.m_source = hkpCollisionEvent::SOURCE_A;
        hkpEntityCallbackUtil::fireContactConstraintAddedCallback(bodyA, event);
        event.m_source = hkpCollisionEvent::SOURCE_B;
        hkpEntityCallbackUtil::fireContactConstraintAddedCallback(bodyB, event);
    }
    HK_MONITOR_TIMER("Et");
}

void hkpCollisionCallbackUtil::constraintRemovedCallback(hkpConstraintInstance * constraint)
{
    HK_MONITOR_TIMER("TtCollLfUtil");
    hkpConstraintData const * data = constraint->getData();
    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_CONTACT)
    {
        hkpSimpleContactConstraintData const * contactData = static_cast<hkpSimpleContactConstraintData const *>(data);
        hkpSimpleConstraintContactMgr * mgr = contactData->getSimpleConstraintContactMgr();
        hkpRigidBody * bodyA = constraint->getRigidBodyA();
        hkpRigidBody * bodyB = constraint->getRigidBodyB();
        hkpCollisionEvent event(hkpCollisionEvent::SOURCE_WORLD, bodyA, bodyB, mgr);
        hkpWorld * world = bodyA->getWorld();
        hkpWorldCallbackUtil::fireContactConstraintRemovedCallback(world, event);
        event.m_source = hkpCollisionEvent::SOURCE_A;
        hkpEntityCallbackUtil::fireContactConstraintRemovedCallback(bodyA, event);
        event.m_source = hkpCollisionEvent::SOURCE_B;
        hkpEntityCallbackUtil::fireContactConstraintRemovedCallback(bodyB, event);
    }
    HK_MONITOR_TIMER("Et");
}
