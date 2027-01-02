#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpdynamics/hkpRigidBodyCinfo.h"
#include "havok/hkputilities/hkpInertiaTensorComputer.h"
#include "havok/hkbase/hkQueue.h"
#include "havok/hkputilities/hkpMountedBallGun.h"

hkpMountedBallGun::hkpMountedBallGun(hkFinishLoadedObjectFlag flag)
    : hkpBallGun(flag)
{
    if (flag.m_finishing)
    {
        m_type = WEAPON_TYPE_MOUNTEDBALLGUN;
    }
}

hkpMountedBallGun::hkpMountedBallGun(int maxBulletsInWorld)
    : hkpBallGun(maxBulletsInWorld)
{
    m_type = WEAPON_TYPE_MOUNTEDBALLGUN;
    m_name = "MountedBallGun";
    m_position.set(0.0f, 100.0f, 0.0f, 0.0f);
}

void hkpMountedBallGun::fireGun(hkpWorld * world, hkTransform const & view)
{
    hkVector4 aim = view.getRotation().getColumn(0);
    hkVector4 rayFrom;
    rayFrom.setAdd4(view.getTranslation(), aim);
    hkVector4 to;
    to.setAddMul4(rayFrom, aim, 200.0f);

    hkpRigidBodyCinfo ci;
    ci.m_shape = new hkpSphereShape(m_bulletRadius);
    ci.m_mass = m_bulletMass;
    ci.m_qualityType = HK_COLLIDABLE_QUALITY_BULLET;
    ci.m_allowedPenetrationDepth = 0.01f;
    ci.m_restitution = 0.2f;
    ci.m_friction = 1.0f;
    ci.m_position = m_position;
    ci.m_motionType = hkpMotion::MOTION_SPHERE_INERTIA;
    hkpInertiaTensorComputer::setShapeVolumeMassProperties(ci.m_shape, m_bulletMass * 2.0f, ci);
    ci.m_mass = m_bulletMass;
    ci.m_linearDamping = 0.0f;
    ci.m_angularDamping = 0.4f;

    SweepSphereOut result;
    if (sweepSphere(world, rayFrom, 0.05f, to, result) == HK_SUCCESS)
    {
        calcVelocityToTarget(ci.m_position, result.m_contactPoint.getPosition(), world->getGravity(),
            m_bulletVelocity, ci.m_linearVelocity);
    }
    else
    {
        ci.m_linearVelocity.setMul4(m_bulletVelocity, aim);
    }

    hkVector4 targetPos = result.m_contactPoint.getPosition();
    for (int i = 0; i < m_listeners.getSize(); ++i)
    {
        m_listeners[i]->gunFiredCallback(m_position, &targetPos);
    }
    hkpRigidBody * bullet = new hkpRigidBody(ci);
    ci.m_shape->removeReference();
    bullet->m_damageMultiplier = m_damageMultiplier;
    for (int i = 0; i < m_listeners.getSize(); ++i)
    {
        m_listeners[i]->bulletCreatedCallback(bullet);
    }
    world->addEntity(bullet);
    m_addedBodies->enqueue(bullet);
    if (m_addedBodies->getSize() > m_maxBulletsInWorld)
    {
        hkpRigidBody * oldBody;
        m_addedBodies->dequeue(oldBody);
        for (int i = m_listeners.getSize() - 1; i >= 0; --i)
        {
            m_listeners[i]->bulletDeletedCallback(oldBody);
        }
        if (oldBody->getWorld())
        {
            oldBody->getWorld()->removeEntity(oldBody);
        }
        oldBody->removeReference();
    }
}

void hkpFirstPersonGun::stepGun(float deltaTime, hkpWorld * world, hkpRigidBody const * body,
    hkTransform const & view, bool fire, bool fireAlt)
{
    // Retail only spills the base callback arguments.
}

void hkVector4::setAddMul4(hkVector4 const & a, hkVector4 const & b, hkSimdReal const & scale)
{
    reinterpret_cast<__vector4 &>(m_quad) = __vmaddfp(reinterpret_cast<__vector4 const &>(b.m_quad),
        scale.getQuad(), reinterpret_cast<__vector4 const &>(a.m_quad));
}

hkVector4 const & hkpWorld::getGravity() const
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
    return m_gravity;
}
