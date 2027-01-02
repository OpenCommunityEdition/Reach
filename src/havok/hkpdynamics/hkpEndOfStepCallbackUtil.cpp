/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpdynamics/hkpEndOfStepCallbackUtil.h"
#include "havok/hkpdynamics/hkpSimpleConstraintContactMgr.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkContactPointClass.h"

#define __FILE_HAVOK__ ".\\Collide\\ContactListener\\Util\\hkpEndOfStepCallbackUtil.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpEndOfStepCallbackUtil::hkpEndOfStepCallbackUtil()
    : m_nextRegistrationOrder(0),
      m_isProcessing(false)
{
}

void hkpEndOfStepCallbackUtil::registerCollision(
    hkpSimpleConstraintContactMgr * mgr,
    hkpContactListener * listener,
    hkpCollisionEvent::CallbackSource source)
{
    NewCollision c;
    c.m_contactMgr = mgr;
    c.m_listener = listener;
    c.m_source = source;

#line 28
    HK_ASSERT(0x4d1740b4, mgr != HK_NULL);
#line 29
    HK_ASSERT2(0x8fe12eca, m_collisions.indexOf( c ) == -1, "You have already registered this collision to this util.");
#line 30
    HK_ASSERT2(0x8fe12eca, m_newCollisions.indexOf( c ) == -1, "You have already registered this collision to this util.");

    NewCollision & nc = m_newCollisions.expandOne();
    nc.m_contactMgr = mgr;
    nc.m_listener = listener;
    nc.m_source = source;
    nc.m_registrationOrder = m_nextRegistrationOrder;
    m_nextRegistrationOrder++;
}

void hkpEndOfStepCallbackUtil::unregisterCollision(
    hkpSimpleConstraintContactMgr * mgr,
    hkpContactListener * listener,
    hkpCollisionEvent::CallbackSource source)
{
    NewCollision c;
    c.m_contactMgr = mgr;
    c.m_listener = listener;
    c.m_source = source;

#line 42
    HK_ASSERT2(0x8fe12eca, ( m_newCollisions.indexOf( c ) != -1 ) || ( m_collisions.indexOf( c ) != -1 ), "You are trying to unregister a collision which was never added.");

    Collision & rc = m_removedCollisions.expandOne();
    rc.m_contactMgr = mgr;
    rc.m_listener = listener;
    rc.m_source = source;
}

void hkpEndOfStepCallbackUtil::addToWorld(hkpWorld * world)
{
    world->addWorldPostSimulationListener(this);
}

void hkpEndOfStepCallbackUtil::removeFromWorld(hkpWorld * world)
{
    world->removeWorldPostSimulationListener(this);
}

hkBool hkpEndOfStepCallbackUtil::Collision::operator==(Collision const & other) const
{
    return (other.m_contactMgr == m_contactMgr) && (other.m_listener == m_listener) && (other.m_source == m_source);
}

hkBool hkpEndOfStepCallbackUtil::Collision::operator<(Collision const & other) const
{
    unsigned __int64 myUid = getUid();
    unsigned __int64 otherUid = other.getUid();
    return myUid < otherUid;
}

hkBool hkpEndOfStepCallbackUtil::NewCollision::operator<(NewCollision const & other) const
{
    unsigned __int64 myUid = getUid();
    unsigned __int64 otherUid = other.getUid();
    return (myUid < otherUid) || ((myUid == otherUid) && (m_registrationOrder < other.m_registrationOrder));
}

unsigned __int64 hkpEndOfStepCallbackUtil::Collision::getUid() const
{
    return (static_cast<unsigned __int64>(m_contactMgr->m_constraint.getEntityA()->m_uid) << 32) |
           static_cast<unsigned __int64>(m_contactMgr->m_constraint.getEntityB()->m_uid);
}

void mergeArrays(
    hkArray<hkpEndOfStepCallbackUtil::NewCollision> & newCollisions,
    hkArray<hkpEndOfStepCallbackUtil::Collision> & collisions)
{
    hkpEndOfStepCallbackUtil::NewCollision * newElem = newCollisions.begin();
    hkpEndOfStepCallbackUtil::NewCollision * lastNew = newCollisions.end();
    if (newElem == lastNew)
    {
        return;
    }

    hkArray<hkpEndOfStepCallbackUtil::Collision> merged(newCollisions.getSize() + collisions.getSize());
    hkpEndOfStepCallbackUtil::Collision * srcPtr = collisions.begin();
    hkpEndOfStepCallbackUtil::Collision * oldEnd = collisions.end();
    hkpEndOfStepCallbackUtil::Collision * outPtr = merged.begin();

    while (newElem < lastNew && srcPtr < oldEnd)
    {
        if (static_cast<hkpEndOfStepCallbackUtil::Collision const &>(*newElem) < *srcPtr)
        {
            *outPtr = *newElem;
            ++newElem;
            ++outPtr;
        }
        else
        {
            *outPtr = *srcPtr;
            ++srcPtr;
            ++outPtr;
        }
    }

    while (newElem < lastNew)
    {
        *outPtr = *newElem;
        ++newElem;
        ++outPtr;
    }

    while (srcPtr < oldEnd)
    {
        *outPtr = *srcPtr;
        ++srcPtr;
        ++outPtr;
    }

    collisions.swap(merged);
    newCollisions.clear();
}

template <typename T>
void stripArray(
    hkArray<hkpEndOfStepCallbackUtil::Collision> & toRemove,
    hkArray<T> & array)
{
    int oldRemoveSize = toRemove.getSize();
    int numInArray = array.getSize();
    if (oldRemoveSize == 0)
    {
        return;
    }

    hkArray<T> temp(numInArray);
    int numKept = 0;
    for (int i = 0; i < numInArray; ++i)
    {
        int idx = toRemove.indexOf(array[i]);
        if (idx == -1)
        {
            temp[numKept] = array[i];
            ++numKept;
        }
        else
        {
            toRemove.removeAt(idx);
        }
    }
    temp.setSize(numInArray - (oldRemoveSize - toRemove.getSize()));
    array.swap(temp);
}

void hkpEndOfStepCallbackUtil::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TtEndOfStepCbs");

    stripArray(m_removedCollisions, m_newCollisions);
    stripArray(m_removedCollisions, m_collisions);
#line 170
    HK_ASSERT2(0x34d1459e, m_removedCollisions.getSize() == 0, "Failed to remove all collisions.");

    if (m_isProcessing)
    {
        hkAlgorithm::quickSort(m_newCollisions.begin(), m_newCollisions.getSize());
        mergeArrays(m_newCollisions, m_collisions);
    }
    else
    {
        Collision * dest = m_collisions.expandBy(m_newCollisions.getSize());
        for (int i = 0; i < m_newCollisions.getSize(); ++i)
        {
            dest[i] = m_newCollisions[i];
        }
        m_newCollisions.clear();
    }

    int numCollisions = m_collisions.getSize();
    for (int i = 0; i < numCollisions; ++i)
    {
        Collision & collision = m_collisions[i];
        hkpSimpleConstraintContactMgr * mgr = collision.m_contactMgr;
        hkpConstraintInstance * constraint = mgr->getConstraintInstance();
        if (constraint->getSimulationIsland()->m_activeMark)
        {
            fireContactPointEventsForCollision(mgr, collision.m_listener, collision.m_source);
        }
    }

    m_nextRegistrationOrder = 0;
    HK_MONITOR_TIMER("Et");
}

void hkpEndOfStepCallbackUtil::fireContactPointEventsForCollision(
    hkpSimpleConstraintContactMgr * mgr,
    hkpContactListener * listener,
    hkpCollisionEvent::CallbackSource source)
{
    hkpRigidBody * rigidBodyA = mgr->getConstraintInstance()->getRigidBodyA();
    hkpRigidBody * bodyB = mgr->getConstraintInstance()->getRigidBodyB();
    hkpSimpleContactConstraintAtom * atom = mgr->getAtom();
    hkpContactPointPropertiesStream * propertiesStream = atom->getContactPointPropertiesStream();
    int cppStriding = atom->getContactPointPropertiesStriding();
    hkContactPoint * contactPoint = atom->getContactPoints();
    int numContacts = atom->m_numContactPoints;
    bool fullManifold = ((mgr->getConstraintInstance()->m_internal->m_callbackRequest & 0x8) > 0) ? true : false;
    for (int i = numContacts - 1; i >= 0; ++contactPoint, propertiesStream = hkAddByteOffset(propertiesStream, cppStriding), --i)
    {
        hkpContactPointProperties * prop = propertiesStream->asProperties();
        if ((prop->m_flags & hkContactPointMaterial::CONTACT_IS_NEW) || fullManifold)
        {
            unsigned int * shapeKeys = prop->getStartOfExtendedUserData(atom);
            hkpContactPointEvent event(
                source, rigidBodyA, bodyB, mgr,
                hkpContactPointEvent::TYPE_MANIFOLD_AT_END_OF_STEP,
                contactPoint, propertiesStream->asProperties(),
                HK_NULL, HK_NULL,
                fullManifold,
                (i == numContacts - 1),
                i == 0,
                shapeKeys,
                HK_NULL, HK_NULL);
            listener->contactPointCallback(event);
        }
    }
}
