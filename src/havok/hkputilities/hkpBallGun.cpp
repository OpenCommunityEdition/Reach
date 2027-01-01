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
#include "havok/hkputilities/hkpBallGun.h"

hkpBallGun::hkpBallGun(hkFinishLoadedObjectFlag flag)
    : hkpFirstPersonGun(flag)
{
    if (flag.m_finishing)
    {
        m_type = WEAPON_TYPE_BALLGUN;
        m_addedBodies = new hkQueue<hkpRigidBody *>;
        m_addedBodies->setCapacity(m_maxBulletsInWorld);
    }
}

hkpBallGun::hkpBallGun(int maxBulletsInWorld)
    : m_bulletRadius(0.2f), m_bulletVelocity(40.0f), m_bulletMass(50.0f),
      m_damageMultiplier(50.0f), m_maxBulletsInWorld(maxBulletsInWorld)
{
    m_bulletOffsetFromCenter.setZero4();
    m_type = WEAPON_TYPE_BALLGUN;
    m_name = "BallGun";
    m_addedBodies = new hkQueue<hkpRigidBody *>;
    m_addedBodies->setCapacity(maxBulletsInWorld);
}

hkpBallGun::~hkpBallGun()
{
    while (!m_addedBodies->isEmpty())
    {
        hkpRigidBody * body;
        m_addedBodies->dequeue(body);
        for (int i = m_listeners.getSize() - 1; i >= 0; --i)
        {
            m_listeners[i]->bulletDeletedCallback(body);
        }
        if (body->getWorld())
        {
            body->getWorld()->removeEntity(body);
        }
        body->removeReference();
    }
    delete m_addedBodies;
}

void hkpBallGun::fireGun(hkpWorld * world, hkTransform const & view)
{
    hkVector4 aim = view.getRotation().getColumn(0);
    hkVector4 cameraPosition = view.getTranslation();
    hkVector4 start;
    start.setAdd4(cameraPosition, aim);
    hkVector4 rayTo;
    rayTo.setAddMul4(start, aim, 200.0f);

    hkpRigidBodyCinfo ci;
    ci.m_shape = new hkpSphereShape(m_bulletRadius);
    ci.m_mass = m_bulletMass;
    ci.m_qualityType = HK_COLLIDABLE_QUALITY_BULLET;
    ci.m_allowedPenetrationDepth = 0.01f;
    ci.m_restitution = 0.2f;
    ci.m_friction = 1.0f;
    ci.m_motionType = hkpMotion::MOTION_SPHERE_INERTIA;
    hkpInertiaTensorComputer::setShapeVolumeMassProperties(ci.m_shape, m_bulletMass * 2.0f, ci);
    ci.m_mass = m_bulletMass;
    ci.m_position.setAdd4(start, m_bulletOffsetFromCenter);
    ci.m_linearDamping = 0.0f;
    ci.m_angularDamping = 0.4f;

    SweepSphereOut result;
    if (sweepSphere(world, start, m_bulletRadius, rayTo, result) == HK_SUCCESS)
    {
        calcVelocityToTarget(ci.m_position, result.m_contactPoint.getPosition(), world->getGravity(),
            m_bulletVelocity, ci.m_linearVelocity);
    }
    else
    {
        ci.m_linearVelocity.setMul4(m_bulletVelocity, aim);
    }

    hkVector4 hitPoint = result.m_contactPoint.getPosition();
    for (int i = 0; i < m_listeners.getSize(); ++i)
    {
        m_listeners[i]->gunFiredCallback(cameraPosition, &hitPoint);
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
            world->removeEntity(oldBody);
        }
        oldBody->removeReference();
    }
}

void hkpBallGun::reset(hkpWorld * world)
{
    while (!m_addedBodies->isEmpty())
    {
        hkpRigidBody * body;
        m_addedBodies->dequeue(body);
        for (int i = m_listeners.getSize() - 1; i >= 0; --i)
        {
            m_listeners[i]->bulletDeletedCallback(body);
        }
        if (body->getWorld() == world)
        {
            world->removeEntity(body);
        }
        body->removeReference();
    }
}
