#pragma once
#ifndef __HKPPROJECTILEGUN_H__
#define __HKPPROJECTILEGUN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpFirstPersonGun.h"

#ifndef __HAVOK_BASE_H__
#include "havok/hkpdynamics/hkpContactListener.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpProjectileGun;

class hkpGunProjectile : public hkReferencedObject, public hkpContactListener
{
public:
    enum Flags
    {
        DESTROYED = 1,
        HIT = 2,
        HIT_LISTENING = 4
    };

    hkpGunProjectile(hkpProjectileGun * gun, hkpRigidBody * body);
    virtual ~hkpGunProjectile();
    virtual void onDestroy();
    virtual void onHit(hkpContactPointEvent const & event);
    virtual void onUpdate(float deltaTime);

    static void operator delete(void * p)
    {
        hkpGunProjectile * object = static_cast<hkpGunProjectile *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    void destroy();
    void addToWorld(hkpWorld * world);
    void removeFromWorld();
    void update(float deltaTime);
    void setHitListening(bool enable);
    static void flyTrue(hkpRigidBody * body, float minSpeed, float deltaTime);

    bool isDestroyed() const { return (m_flags.get() & DESTROYED) != 0; }
    bool isInWorld() const;
    bool isHitListening() { return (m_flags.get() & HIT_LISTENING) != 0; }
    float getExistanceTime() const { return m_existanceTime; }
    void clearHit() { m_flags.andWith(hkUint8(~HIT)); }
    hkpProjectileGun * getGun() const { return m_gun; }

private:
    virtual void contactPointCallback(hkpContactPointEvent const & event);
    void _destroyBody();

    hkFlags<Flags, hkUint8> m_flags;
    hkpRigidBody * m_body;
    float m_existanceTime;
    hkpProjectileGun * m_gun;
};
#endif

class hkpGunProjectile;
class hkpWorld;
class hkdWorld;

class hkpProjectileGun : public hkpFirstPersonGun
{
public:
    hkpProjectileGun(hkpWorld * world, hkdWorld * destructionWorld);
    virtual void fireGun(hkpWorld * world, hkTransform const & view);
    virtual void stepGun(float deltaTime, hkpWorld * world, hkpRigidBody const * body, hkTransform const & view, bool fire, bool fireAlt);
    virtual void reset(hkpWorld * world);
    virtual void onGunFired(hkpWorld * world, hkTransform const & view) {}
    virtual void onUpdate(float deltaTime, hkpWorld * world, hkpRigidBody const * body, hkTransform const & view, bool fire, bool fireAlt);

#ifndef __HAVOK_BASE_H__
    static void operator delete(void * p)
    {
        hkpProjectileGun * object = static_cast<hkpProjectileGun *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }
#endif

    static hkClass const & staticClass();
    explicit hkpProjectileGun(hkFinishLoadedObjectFlag flag);
    virtual ~hkpProjectileGun();

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

protected:
    void clearProjectiles();
    void destroyAgedProjectiles(float maxAge);
    void updateProjectiles(float deltaTime);
    void clearHitProjectiles();
    void removeDestroyedProjectiles();
    void addProjectile(hkpGunProjectile * proj);
    hkpGunProjectile * getFirstActiveProjectile() const;

public:
    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    hkArray<hkpGunProjectile *> m_projectiles;
    hkpWorld * m_world;
    hkdWorld * m_destructionWorld;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPROJECTILEGUN_H__

