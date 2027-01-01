#pragma once
#ifndef __HKPFIRSTPERSONGUN_H__
#define __HKPFIRSTPERSONGUN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#ifndef HK_LIBRARY_BUILD
#include "omaha/physics/havok_base.h"
#else
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkResult.h"
#endif
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpWorld;
class hkpRigidBody;
class hkTransform;
class hkpFirstPersonGunBulletListener;

class hkpFirstPersonGun : public hkReferencedObject
{
public:
    hkpFirstPersonGun();
    explicit hkpFirstPersonGun(hkFinishLoadedObjectFlag flag);
    virtual ~hkpFirstPersonGun();

    virtual void initGun(hkpWorld * world) {}
    virtual void fireGun(hkpWorld * world, hkTransform const & view);
    virtual void stepGun(float deltaTime, hkpWorld * world, hkpRigidBody const * body, hkTransform const & view, bool fire, bool fireAlt);
    virtual void quitGun(hkpWorld * world);
    virtual char const * getName() const;
    virtual void reset(hkpWorld * world);

#ifdef HK_LIBRARY_BUILD
    enum Type
    {
        WEAPON_TYPE_INVALID,
        WEAPON_TYPE_BALLGUN,
        WEAPON_TYPE_GRENADEGUN,
        WEAPON_TYPE_GRAVITYGUN,
        WEAPON_TYPE_MOUNTEDBALLGUN,
        WEAPON_TYPE_TWEAKERGUN,
        WEAPON_TYPE_MISSILEGUN,
        WEAPON_TYPE_RAYCASTGUN,
        WEAPON_TYPE_SPHEREGUN,
        WEAPON_TYPE_STICKYGUN,
        WEAPON_TYPE_NUM_TYPES
    };

    enum KeyboardKey
    {
        KEY_F1 = 112, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6,
        KEY_F7, KEY_F8, KEY_F9, KEY_F10, KEY_F11, KEY_F12
    };

    struct SweepSphereOut
    {
        hkContactPoint m_contactPoint;
        unsigned int m_shapeKey;
        hkpRigidBody * m_body;
    };

    static hkResult sweepSphere(hkpWorld const * world, hkVector4 const & from, float radius,
        hkVector4 const & to, SweepSphereOut & result);
    static void calcVelocityToTarget(hkVector4 const & from, hkVector4 const & to,
        hkVector4 const & gravity, float speed, hkVector4 & velocity);

    static hkClass const & staticClass();
    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpFirstPersonGun * object = static_cast<hkpFirstPersonGun *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkEnum<Type, hkUint8> m_type;
    hkStringPtr m_name;
    hkEnum<KeyboardKey, hkUint8> m_keyboardKey;
#else
    unsigned char m_type;
    char const * m_name;
    unsigned char m_keyboardKey;
#endif
    hkArray<hkpFirstPersonGunBulletListener *> m_listeners;
};

#ifdef HK_LIBRARY_BUILD
class hkpFirstPersonGunBulletListener : public hkReferencedObject
{
public:
    virtual void bulletCreatedCallback(hkpRigidBody * body) = 0;
    virtual void bulletDeletedCallback(hkpRigidBody * body) = 0;
    virtual void gunFiredCallback(hkVector4 const & from, hkVector4 const * to) = 0;
};
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFIRSTPERSONGUN_H__

