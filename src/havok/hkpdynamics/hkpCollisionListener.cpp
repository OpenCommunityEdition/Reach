/* ---------- headers */

#include "havok\hkpdynamics\hkpCollisionListener.h"

#define HK_FILE "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Collide/ContactListener/hkpContactPointEvent.inl"

void hkpCollisionListener::contactPointCallback(hkpContactPointEvent const & event)
{
    if ((event.m_contactPointProperties->m_flags & hkpContactPointProperties::CONTACT_IS_NEW) &&
        event.m_type != hkpContactPointEvent::TYPE_MANIFOLD_EXPAND)
    {
        hkpContactPointAddedEvent::Type type;
        float rotateNormal;
        if (event.isToi())
        {
            type = hkpContactPointAddedEvent::TYPE_POINT_ADDED;
            rotateNormal = event.getRotateNormal();
        }
        else
        {
            type = hkpContactPointAddedEvent::TYPE_MANIFOLD;
            rotateNormal = 0.0f;
        }

        float separatingVelocity = event.getSeparatingVelocity();
        hkpContactPointConfirmedEvent confirmed(type, event.m_bodies[0]->getCollidable(),
            event.m_bodies[1]->getCollidable(), &event.m_contactMgr->m_contactConstraintData,
            event.m_contactPoint, event.m_contactPointProperties, rotateNormal, separatingVelocity);

        switch (event.m_source)
        {
        case hkpContactPointEvent::SOURCE_A:
            confirmed.m_callbackFiredFrom = event.m_bodies[0];
            break;
        case hkpContactPointEvent::SOURCE_B:
            confirmed.m_callbackFiredFrom = event.m_bodies[1];
            break;
        default:
            confirmed.m_callbackFiredFrom = 0;
        }
        contactPointConfirmedCallback(confirmed);
        event.setSeparatingVelocity(confirmed.m_separatingVelocity);
        if (event.isToi())
        {
            event.setRotateNormal(confirmed.m_rotateNormal);
        }
    }
}

float hkpContactPointEvent::getSeparatingVelocity(void) const
{
    if (m_separatingVelocity)
        return *m_separatingVelocity;
    else
        return hkpSimpleContactConstraintUtil::calculateSeparatingVelocity(m_bodies[0], m_bodies[1],
            m_bodies[0]->getCenterOfMassInWorld(), m_bodies[1]->getCenterOfMassInWorld(), m_contactPoint);
}

void hkpContactPointEvent::setSeparatingVelocity(float velocity) const
{
    HK_ASSERT2(0x04ef35a8, m_separatingVelocity, "The separating velocity cannot be set for this contactPoint because the event type is wrong, or the contactPoint is not new.");
    *m_separatingVelocity = velocity;
}

float hkpContactPointEvent::getRotateNormal(void) const
{
    HK_ASSERT2(0x04ef35a8, m_rotateNormal, "You cannot get the rotateNormal in a contactPointCallback of this type");
    return *m_rotateNormal;
}

void hkpContactPointEvent::setRotateNormal(float normal) const
{
    HK_ASSERT2(0x04ef35a8, m_rotateNormal, "You cannot set the rotateNormal in a contactPointCallback of this type");
    *m_rotateNormal = normal;
}

hkpContactPointConfirmedEvent::hkpContactPointConfirmedEvent(hkpContactPointAddedEvent::Type type,
    hkpCollidable const * bodyA, hkpCollidable const * bodyB, hkpSimpleContactConstraintData const * data,
    hkContactPoint * point, hkpContactPointProperties * properties, float rotateNormal, float separatingVelocity) :
    m_bodyA(bodyA),
    m_bodyB(bodyB),
    m_contactPoint(point),
    m_contactPointProperties(properties),
    m_rotateNormal(rotateNormal),
    m_separatingVelocity(separatingVelocity),
    m_type(type),
    m_contactConstraintData(data)
{
}
