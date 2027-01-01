#include "havok/hkputilities/hkpConstrainedSystemFilter.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\Collide\\Filter\\ConstrainedSystem\\hkpConstrainedSystemFilter.cpp"

hkpConstrainedSystemFilter::hkpConstrainedSystemFilter(hkpCollisionFilter const * otherFilter)
    : m_otherFilter(const_cast<hkpCollisionFilter *>(otherFilter))
{
#line 30
    HK_WARN_ONCE(0xaf351fe4, "hkpConstrainedSystemFilter is deprecated, please switch to hkutilities/collide/filter/pair/hkpConstraintCollisionFilter instead. hkpConstrainedSystemFilter will be removed for the final 5.0 release.");
    if (m_otherFilter)
        m_otherFilter->addReference();
}

hkpConstrainedSystemFilter::~hkpConstrainedSystemFilter()
{
    if (m_otherFilter)
        m_otherFilter->removeReference();
}

hkBool hkpConstrainedSystemFilter::isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const
{
    hkpRigidBody const * bodyA = hkGetRigidBody(&a);
    hkpRigidBody const * rigidBodyB = hkGetRigidBody(&b);
    if (m_otherFilter && !m_otherFilter->isCollisionEnabled(a, b))
        return false;
    if (!bodyA || !rigidBodyB)
        return true;

    hkBool isReversed = bodyA->getNumConstraints() > rigidBodyB->getNumConstraints();
    hkpRigidBody const * smaller = isReversed ? rigidBodyB : bodyA;
    hkpRigidBody const * pairedBody = isReversed ? bodyA : rigidBodyB;
    int constraintCount = smaller->getNumConstraints();
    for (int i = 0; i < constraintCount; ++i)
    {
        hkpConstraintInstance const * constraint = smaller->getConstraint(i);
        if (constraint && constraint->getData()->getType() != hkpConstraintData::CONSTRAINT_TYPE_CONTACT &&
            (constraint->getEntityA() == pairedBody || constraint->getEntityB() == pairedBody))
            return false;
    }
    return true;
}

hkBool hkpConstrainedSystemFilter::isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a,
    hkpCdBody const & b, hkpShapeContainer const & containerB, unsigned int keyB) const
{
    return !m_otherFilter || m_otherFilter->isCollisionEnabled(input, a, b, containerB, keyB);
}

hkBool hkpConstrainedSystemFilter::isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a,
    hkpCdBody const & b, hkpShapeContainer const & containerA, hkpShapeContainer const & containerB,
    unsigned int keyA, unsigned int keyB) const
{
    return !m_otherFilter || m_otherFilter->isCollisionEnabled(input, a, b, containerA, containerB, keyA, keyB);
}

hkBool hkpConstrainedSystemFilter::isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
    hkpShapeContainer const & container, unsigned int key) const
{
    return !m_otherFilter || m_otherFilter->isCollisionEnabled(input, shape, container, key);
}

hkBool hkpConstrainedSystemFilter::isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const
{
    return !m_otherFilter || m_otherFilter->isCollisionEnabled(input, collidable);
}

void hkpConstrainedSystemFilter::constraintAddedCallback(hkpConstraintInstance * constraint)
{
    if (constraint->getData()->getType() != hkpConstraintData::CONSTRAINT_TYPE_CONTACT)
    {
        hkpAgentNnEntry * agent = hkAgentNnMachine_FindAgent(constraint->getEntityA()->getLinkedCollidable(),
            constraint->getEntityB()->getLinkedCollidable());
        if (agent)
            hkpWorldAgentUtil::removeAgentAndItsToiEvents(agent);
    }
}

void hkpConstrainedSystemFilter::constraintRemovedCallback(hkpConstraintInstance *)
{
    // The retail callback only spills its arguments and returns.
}

hkpLinkedCollidable * hkpWorldObject::getLinkedCollidable()
{
    checkReadWrite();
    return &m_collidable;
}
