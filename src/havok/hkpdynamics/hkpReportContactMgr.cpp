#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD

#include "havok/hkpdynamics/hkpReportContactMgr.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpEntityCallbackUtil.h"
#include "havok/hkbase/hkMath.h"

hkpReportContactMgr::hkpReportContactMgr(hkpWorld * world, hkpRigidBody * entityA, hkpRigidBody * entityB)
    : hkpDynamicsContactMgr(TYPE_REPORT_CONTACT_MGR)
{
    m_contactPointCallbackDelay = hkMath::min2(entityA->getContactPointCallbackDelay(), entityB->getContactPointCallbackDelay());
    m_world = world;
    m_bodyA = entityA;
    m_bodyB = entityB;
}

hkpReportContactMgr::~hkpReportContactMgr()
{
}

unsigned short hkpReportContactMgr::addContactPointImpl(hkpCdBody const & a, hkpCdBody const & b,
    hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output, hkpGskCache const * cache, hkContactPoint & point)
{
    unsigned short id = 0;
    hkpRigidBody * rigidBodyA = m_bodyA;
    hkpRigidBody * bodyB = m_bodyB;
    hkVector4 aVelocity, linearVelocityB, relativeVel;
    rigidBodyA->getPointVelocity(point.getPosition(), aVelocity);
    bodyB->getPointVelocity(point.getPosition(), linearVelocityB);
    relativeVel.setSub4(linearVelocityB, aVelocity);
    float projectedVelocity = relativeVel.dot3(point.getNormal());

    hkpManifoldPointAddedEvent ev(id, this, &input, &output, &a, &b, &point, cache, HK_NULL, projectedVelocity);
    hkFireContactPointAddedCallback(m_world, rigidBodyA, bodyB, ev);
    if (ev.m_status == hkpContactPointAddedEvent::STATUS_REJECT)
    {
        removeContactPointImpl(id, *output.m_constraintOwner.val());
        return 0xffff;
    }
    else
    {
        m_contactPointCallbackDelay = ev.m_nextProcessCallbackDelay;
        return id;
    }
}

hkpContactMgr::ToiAccept hkpReportContactMgr::addToiImpl(hkpCdBody const & a, hkpCdBody const & b,
    hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output, float time, hkContactPoint & point,
    hkpGskCache const * cache, float & velocity, hkpContactPointProperties & properties)
{
    properties.reset();
    hkpToiPointAddedEvent ev(this, &input, &output, &a, &b, &point, cache, &properties, time, velocity);
    hkFireContactPointAddedCallback(m_world, m_bodyA, m_bodyB, ev);
    if (ev.m_status == hkpContactPointAddedEvent::STATUS_REJECT)
        removeToiImpl(*output.m_constraintOwner.val(), properties);
    else
        velocity = ev.m_projectedVelocity;
    return static_cast<ToiAccept>(ev.m_status);
}

void hkpReportContactMgr::removeToiImpl(hkpConstraintOwner & owner, hkpContactPointProperties & properties)
{
    hkpWorld * world = m_bodyA->getWorld();
    hkpContactPointRemovedEvent ev(0xffff, this, &owner, &properties, m_bodyA, m_bodyB);
    hkFireContactPointRemovedCallback(world, m_bodyA, m_bodyB, ev);
}

void hkpReportContactMgr::removeContactPointImpl(unsigned short id, hkpConstraintOwner & owner)
{
    hkpContactPointRemovedEvent ev(id, this, &owner, HK_NULL, m_bodyA, m_bodyB);
    hkFireContactPointRemovedCallback(m_world, m_bodyA, m_bodyB, ev);
}

void hkpReportContactMgr::processContactImpl(hkpCollidable const & a, hkpCollidable const & b,
    hkpProcessCollisionInput const & input, hkpProcessCollisionData & data)
{
    if (m_contactPointCallbackDelay-- != 0u)
        return;

    hkpEntity * rigidBodyA = static_cast<hkpEntity *>(a.getOwner());
    hkpEntity * bodyB = static_cast<hkpEntity *>(b.getOwner());
    m_contactPointCallbackDelay = hkMath::min2(rigidBodyA->getContactPointCallbackDelay(), bodyB->getContactPointCallbackDelay());

    hkpContactProcessEvent event(this, &a, &b, &data);
    for (int i = data.getNumContactPoints() - 1; i >= 0; --i)
        event.m_contactPointProperties[i] = HK_NULL;
    hkFireContactProcessCallback(m_world, rigidBodyA, bodyB, event);
}

void hkpReportContactMgr::confirmToi(hkpToiEvent & toi, float rotateNormal, hkArray<hkpEntity *> & toBeActivated)
{
    hkpSimpleConstraintContactMgr * mgr = reinterpret_cast<hkpSimpleConstraintContactMgr *>(toi.m_contactMgr);
    hkpContactPointEvent ev(hkpCollisionEvent::SOURCE_WORLD, toi.m_entities[0], toi.m_entities[1], mgr,
        hkpContactPointEvent::TYPE_TOI, &toi.m_contactPoint, &toi.m_properties, &toi.m_separatingVelocity, &rotateNormal,
        false, false, false, toi.m_extendedUserData, HK_NULL, HK_NULL);

    hkpWorld * world = toi.m_entities[0]->getWorld();
    hkpWorldCallbackUtil::fireContactPointCallback(world, ev);
    ev.m_source = hkpCollisionEvent::SOURCE_A;
    hkpEntityCallbackUtil::fireContactPointCallback(toi.m_entities[0], ev);
    ev.m_source = hkpCollisionEvent::SOURCE_B;
    hkpEntityCallbackUtil::fireContactPointCallback(toi.m_entities[1], ev);
}

hkpReportContactMgr::Factory::Factory(hkpWorld * world) : m_world(world)
{
}

hkpContactMgr * hkpReportContactMgr::Factory::createContactMgr(hkpCollidable const & a, hkpCollidable const & b,
    hkpCollisionInput const & input)
{
    hkpRigidBody * bodyA = static_cast<hkpRigidBody *>(a.getOwner());
    hkpRigidBody * bodyB = static_cast<hkpRigidBody *>(b.getOwner());
    hkpReportContactMgr * mgr = new hkpReportContactMgr(m_world, bodyA, bodyB);
    return mgr;
}

hkResult hkpReportContactMgr::reserveContactPointsImpl(int count)
{
    return HK_SUCCESS;
}

void hkpReportContactMgr::cleanup()
{
    delete this;
}

hkpContactMgr::Type hkpReportContactMgr::getType() const
{
    return TYPE_REPORT_CONTACT_MGR;
}

void hkContactPointMaterial::reset()
{
    m_friction.m_value = 0;
    m_maxImpulse.m_value = 0;
    m_restitution = 0;
    m_flags = CONTACT_IS_NEW;
}
