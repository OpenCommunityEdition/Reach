#pragma once
#ifndef __HKPPROJECTILEGUN_H__
#define __HKPPROJECTILEGUN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpFirstPersonGun.h"

class hkpGunProjectile;
class hkpWorld;
class hkdWorld;

class hkpProjectileGun : public hkpFirstPersonGun
{
public:
    static hkClass const & staticClass();
    explicit hkpProjectileGun(hkFinishLoadedObjectFlag flag);
    virtual ~hkpProjectileGun();

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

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

