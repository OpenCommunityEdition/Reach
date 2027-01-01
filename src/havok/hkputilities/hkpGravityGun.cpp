#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpRigidBodyCinfo.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpClosestRayHitCollector.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkputilities/hkpGravityGun.h"

hkpGravityGun::hkpGravityGun()
    : m_maxNumObjectsPicked(10), m_maxMassOfObjectPicked(200.0f), m_maxDistOfObjectPicked(50.0f),
      m_impulseAppliedWhenObjectNotPicked(100.0f), m_throwVelocity(50.0f)
{
    m_type = WEAPON_TYPE_GRAVITYGUN;
    m_name = "GravityGun";
    m_capturedObjectPosition.set(2.5f, 0.6f, 0.0f, 0.0f);
    m_capturedObjectsOffset.set(0.0f, 1.0f, 0.0f, 0.0f);
}

hkpGravityGun::hkpGravityGun(hkFinishLoadedObjectFlag flag)
    : hkpFirstPersonGun(flag)
{
    if (flag.m_finishing)
    {
        m_type = WEAPON_TYPE_GRAVITYGUN;
    }
}

hkpRigidBody * hkpGravityGun::pickBody(hkTransform const & view, hkpRigidBody const * body, hkpWorld const * world) const
{
    hkpRigidBody * bestBody = HK_NULL;
    float minScore = 0.35f;
    hkArray<hkpSimulationIsland *> const * islands = &world->getActiveSimulationIslands();
    for (int pass = 0; pass < 2; ++pass)
    {
        for (int i = 0; i < islands->getSize(); ++i)
        {
            float score;
            float weightedScore;
            hkpSimulationIsland * island = (*islands)[i];
            for (int j = 0; j < island->getEntities().getSize(); ++j)
            {
                hkpRigidBody * candidate = static_cast<hkpRigidBody *>(island->getEntities()[j]);
                hkVector4 position;
                position.setTransformedInversePos(view, candidate->getCenterOfMassInWorld());
                if (position(0) < 0.1f || position(0) > m_maxDistOfObjectPicked)
                {
                    goto nextBody;
                }
                if (candidate == body)
                {
                    continue;
                }
                score = hkMath::fabs(position(2)) + hkMath::fabs(position(1));
                weightedScore = score / (position(0) + 1.0f);
                if (candidate->getMass() > m_maxMassOfObjectPicked)
                {
                    weightedScore += 0.1f;
                }
                if (weightedScore > minScore)
                {
                    goto nextBody;
                }
                for (int k = 0; k < m_grabbedBodies.getSize(); ++k)
                {
                    if (m_grabbedBodies[k] == candidate)
                    {
                        goto nextBody;
                    }
                }
                {
                    hkpClosestRayHitCollector collector;
                    hkpWorldRayCastInput input;
                    input.m_from = view.getTranslation();
                    input.m_to = candidate->getCenterOfMassInWorld();
                    world->castRay(input, collector);
                    if (collector.hasHit() && collector.getHit().m_rootCollidable != candidate->getCollidable())
                    {
                        goto nextBody;
                    }
                }
                minScore = weightedScore;
                bestBody = candidate;
            nextBody:
                ;
            }
        }
        islands = &world->getInactiveSimulationIslands();
    }
    return bestBody;
}

void hkpGravityGun::takeObject(hkpRigidBody * object)
{
    object->addReference();
    m_grabbedBodies.pushBack(object);
    object->setMassInv(100.0f * object->getMassInv());
}

hkpRigidBody * hkpGravityGun::dropObject(int index)
{
    hkpRigidBody * object = m_grabbedBodies[index];
    m_grabbedBodies.removeAtAndCopy(index);
    object->setMassInv(0.01f * object->getMassInv());
    object->removeReference();
    return object;
}

void hkpGravityGun::gravityGunPull(hkTransform const & view, hkpRigidBody const * body, hkpWorld const * world)
{
    hkpRigidBody * object = pickBody(view, body, world);
    if (object)
    {
        if (object->getMassInv() * m_maxMassOfObjectPicked < 1.0f || m_grabbedBodies.getSize() >= m_maxNumObjectsPicked)
        {
            hkVector4 impulse = view.getColumn(0);
            impulse.mul4(-m_impulseAppliedWhenObjectNotPicked);
            object->applyLinearImpulse(impulse);
        }
        else
        {
            takeObject(object);
        }
    }
}

void hkpGravityGun::gravityGunPush(hkTransform const & view, hkpRigidBody const * body, hkpWorld const * world)
{
    if (m_grabbedBodies.getSize())
    {
        hkpRigidBody * projectile = dropObject(0);
        hkVector4 throwVelocity;
        throwVelocity.setMul4(m_throwVelocity, view.getColumn(0));
        throwVelocity(1) += 0.5f;
        throwVelocity.add4(body->getLinearVelocity());
        projectile->setLinearVelocity(throwVelocity);
        projectile->setQualityType(HK_COLLIDABLE_QUALITY_BULLET);
    }
    else
    {
        hkpRigidBody * object = pickBody(view, body, world);
        if (object)
        {
            hkVector4 impulse = view.getColumn(0);
            impulse.mul4(m_impulseAppliedWhenObjectNotPicked);
            object->applyLinearImpulse(impulse);
        }
    }
}

void hkpGravityGun::gravityGunPutDown(hkTransform const & view, hkpRigidBody const * body, hkpWorld const * world)
{
    if (m_grabbedBodies.getSize())
    {
        dropObject(0);
    }
}

void hkpGravityGun::gravityGunStep(float deltaTime, hkTransform const & view, hkpRigidBody const * body)
{
    for (int i = 0; i < m_grabbedBodies.getSize(); ++i)
    {
        hkVector4 localPosition;
        localPosition.setAddMul4(m_capturedObjectPosition, m_capturedObjectsOffset, float(i));
        hkVector4 worldTarget;
        worldTarget.setTransformedPos(view, localPosition);
        hkpRigidBody * heldBody = m_grabbedBodies[i];
        hkVector4 vel = heldBody->getLinearVelocity();
        vel.setInterpolate4(heldBody->getLinearVelocity(), body->getLinearVelocity(), 0.8f);
        hkVector4 position = heldBody->getCenterOfMassInWorld();
        hkVector4 delta;
        delta.setSub4(worldTarget, position);
        delta.mul4(0.4f / deltaTime);
        vel.add4(delta);
        heldBody->setLinearVelocity(vel);
        hkVector4 spin;
        spin.setMul4(0.8f, heldBody->getAngularVelocity());
        if (spin.lengthSquared3() > 1.0f)
        {
            heldBody->setAngularVelocity(spin);
        }
    }
}

void hkpGravityGun::stepGun(float deltaTime, hkpWorld * world, hkpRigidBody const * body,
    hkTransform const & view, bool fire, bool fireAlt)
{
    if (fire)
    {
        gravityGunPush(view, body, world);
        hkVector4 position = body->getPosition();
        for (int i = 0; i < m_listeners.getSize(); ++i)
        {
            m_listeners[i]->gunFiredCallback(position, HK_NULL);
        }
    }
    else if (fireAlt)
    {
        if (m_grabbedBodies.getSize() != m_maxNumObjectsPicked)
        {
            gravityGunPull(view, body, world);
            hkVector4 cameraPosition = view.getTranslation();
            hkVector4 position = body->getPosition();
            for (int i = 0; i < m_listeners.getSize(); ++i)
            {
                m_listeners[i]->gunFiredCallback(cameraPosition, &position);
            }
        }
        else
        {
            gravityGunPutDown(view, body, world);
            hkVector4 position = body->getPosition();
            for (int i = 0; i < m_listeners.getSize(); ++i)
            {
                m_listeners[i]->gunFiredCallback(position, HK_NULL);
            }
        }
    }
    gravityGunStep(deltaTime, view, body);
}

void hkpGravityGun::reset(hkpWorld * world)
{
    for (int i = 0; i < m_grabbedBodies.getSize(); ++i)
    {
        hkpRigidBody * object = m_grabbedBodies[i];
        object->removeReference();
    }
    m_grabbedBodies.clear();
}

void hkpFirstPersonGun::fireGun(hkpWorld * world, hkTransform const & view)
{
    // Retail only spills the base callback arguments.
}

hkpClosestRayHitCollector::hkpClosestRayHitCollector()
{
    reset();
}

hkpClosestRayHitCollector::~hkpClosestRayHitCollector()
{
    // Retail restores this collector's vtable before destroying the base.
}

void hkpClosestRayHitCollector::reset()
{
    m_rayHit.reset();
    hkpRayHitCollector::reset();
}

void hkpWorldRayCastOutput::reset()
{
    m_rootCollidable = HK_NULL;
    hkpShapeRayCastOutput::reset();
}

void hkpShapeRayCastOutput::reset()
{
    hkpShapeRayCastCollectorOutput::reset();
    _reset();
}

hkBool hkpClosestRayHitCollector::hasHit() const
{
    return m_rayHit.m_rootCollidable != HK_NULL;
}

hkpWorldRayCastOutput const & hkpClosestRayHitCollector::getHit() const
{
    return m_rayHit;
}

#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Dynamics/Entity/hkpRigidBody.inl"
void hkpRigidBody::applyLinearImpulse(hkVector4 const & imp)
{
#line 157
    HK_ASSERT2(0x1f476204, imp.isOk3(), "Impulse passed to hkpRigidBody::applyLinearImpulse is invalid.");
    activate();
    getRigidMotion()->applyLinearImpulse(imp);
}
#undef __FILE_HAVOK__

void hkpRigidBody::setQualityType(hkpCollidableQualityType quality)
{
    hkMultiThreadCheck::accessCheckWithParent(m_world ? &m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    getCollidableRw()->getBroadPhaseHandle()->m_objectQualityType = static_cast<hkInt8>(quality);
}
