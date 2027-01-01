#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkputilities/hkpProjectileGun.h"

#define __FILE_HAVOK__ ".\\Weapons\\hkpProjectileGun.cpp"

hkpGunProjectile::hkpGunProjectile(hkpProjectileGun * gun, hkpRigidBody * body)
    : m_flags(0), m_body(body), m_existanceTime(0.0f), m_gun(gun)
{
    body->addReference();
}

hkpGunProjectile::~hkpGunProjectile()
{
    _destroyBody();
}

void hkpGunProjectile::destroy()
{
    if (!isDestroyed())
    {
        onDestroy();
        m_flags.orWith(DESTROYED);
    }
}

void hkpGunProjectile::addToWorld(hkpWorld * world)
{
#line 40
    HK_ASSERT(0x278baee7, m_body && !isInWorld());
    if (isHitListening())
        m_body->addContactListener(this);
    world->addEntity(m_body);
}

void hkpGunProjectile::removeFromWorld()
{
    if (!m_body)
        return;
#line 52
    HK_ASSERT(0x24323423, isInWorld());
    hkpWorld * world = m_body->getWorld();
    world->removeEntity(m_body);
    if (isHitListening())
        m_body->removeContactListener(this);
}

void hkpGunProjectile::onDestroy()
{
    _destroyBody();
}

void hkpGunProjectile::_destroyBody()
{
    if (m_body)
    {
        if (isInWorld())
            removeFromWorld();
        m_body->removeReference();
        m_body = HK_NULL;
    }
}

void hkpGunProjectile::update(float deltaTime)
{
    if (!isDestroyed())
    {
        m_existanceTime += deltaTime;
        onUpdate(deltaTime);
    }
}

void hkpGunProjectile::setHitListening(bool enable)
{
    if (enable == isHitListening())
        return;
    if (isInWorld())
    {
        if (enable)
            m_body->addContactListener(this);
        else
            m_body->removeContactListener(this);
    }
    if (enable)
        m_flags.orWith(HIT_LISTENING);
    else
        m_flags.andWith(hkUint8(~HIT_LISTENING));
}

bool hkpGunProjectile::isInWorld() const
{
    return m_body && m_body->getWorld();
}

void hkpGunProjectile::flyTrue(hkpRigidBody * body, float minSpeed, float deltaTime)
{
    hkTransform transform = body->getTransform();
    hkVector4 const & velocity = body->getLinearVelocity();
    hkVector4 const & forward = transform.getColumn(0);
    if (velocity.length3() > minSpeed)
    {
        hkVector4 flightDirection(velocity);
        flightDirection.normalize3();
        hkVector4 rotationAxis;
        rotationAxis.setCross(flightDirection, forward);
        float sinAngle = rotationAxis.length3();
        if (sinAngle > 0.00001f)
        {
            rotationAxis.normalize3();
            hkRotation rotation, result;
            rotation.setAxisAngle(rotationAxis, sinAngle * deltaTime * -5.0f);
            result.setMul(rotation, transform.getRotation());
            transform.getRotation() = result;
            body->setTransform(transform);
        }
    }
}

hkpProjectileGun::hkpProjectileGun(hkpWorld * world, hkdWorld * destructionWorld)
    : m_maxProjectiles(5), m_reloadTime(0.3f), m_reload(0.0f), m_world(world), m_destructionWorld(destructionWorld)
{
}

hkpProjectileGun::hkpProjectileGun(hkFinishLoadedObjectFlag flag)
    : hkpFirstPersonGun(flag)
{
}

hkpProjectileGun::~hkpProjectileGun()
{
    clearProjectiles();
}

void hkpProjectileGun::clearProjectiles()
{
    int count = m_projectiles.getSize();
    for (int i = 0; i < count; ++i)
    {
        hkpGunProjectile * proj = m_projectiles[i];
        proj->destroy();
        proj->removeReference();
    }
    m_projectiles.clear();
}

void hkpProjectileGun::destroyAgedProjectiles(float maxAge)
{
    int count = m_projectiles.getSize();
    for (int i = 0; i < count; ++i)
    {
        hkpGunProjectile * proj = m_projectiles[i];
        if (proj->getExistanceTime() > maxAge)
            proj->destroy();
    }
}

void hkpProjectileGun::updateProjectiles(float deltaTime)
{
    int count = m_projectiles.getSize();
    for (int i = 0; i < count; ++i)
    {
        hkpGunProjectile * proj = m_projectiles[i];
        proj->update(deltaTime);
    }
}

void hkpProjectileGun::clearHitProjectiles()
{
    int count = m_projectiles.getSize();
    for (int i = 0; i < count; ++i)
        m_projectiles[i]->clearHit();
}

void hkpProjectileGun::removeDestroyedProjectiles()
{
    int count = m_projectiles.getSize();
    for (int i = 0; i < count; ++i)
    {
        hkpGunProjectile * proj = m_projectiles[i];
        if (proj->isDestroyed())
        {
            proj->removeReference();
            m_projectiles.removeAt(i);
            --count;
            --i;
        }
    }
}

void hkpProjectileGun::addProjectile(hkpGunProjectile * proj)
{
#line 232
    HK_ASSERT(0xdd82729f, proj->getGun() == this);
    HK_ASSERT(0x2747ba74, m_world);
    proj->addReference();
    m_projectiles.pushBack(proj);
    proj->addToWorld(m_world);
}

void hkpProjectileGun::fireGun(hkpWorld * world, hkTransform const & view)
{
    if (m_reload > 0.0f)
        return;
    m_reload = m_reloadTime;
    onGunFired(world, view);
}

void hkpProjectileGun::stepGun(float deltaTime, hkpWorld * world, hkpRigidBody const * body,
    hkTransform const & view, bool fire, bool fireAlt)
{
    if (m_reload > 0.0f)
        m_reload -= deltaTime;
    onUpdate(deltaTime, world, body, view, fire, fireAlt);
}

void hkpProjectileGun::onUpdate(float deltaTime, hkpWorld *, hkpRigidBody const *, hkTransform const &, bool, bool)
{
    updateProjectiles(deltaTime);
    clearHitProjectiles();
    removeDestroyedProjectiles();
}

hkpGunProjectile * hkpProjectileGun::getFirstActiveProjectile() const
{
    int count = m_projectiles.getSize();
    for (int i = 0; i < count; ++i)
    {
        hkpGunProjectile * proj = m_projectiles[i];
        if (!proj->isDestroyed())
            return proj;
    }
    return HK_NULL;
}

void hkpProjectileGun::reset(hkpWorld *)
{
    clearProjectiles();
}

void hkpGunProjectile::onHit(hkpContactPointEvent const &)
{
    m_flags.orWith(HIT);
}

void hkpGunProjectile::onUpdate(float)
{
}

void hkpGunProjectile::contactPointCallback(hkpContactPointEvent const & event)
{
    onHit(event);
}
