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

    unsigned char m_type;
    char const * m_name;
    unsigned char m_keyboardKey;
    hkArray<hkpFirstPersonGunBulletListener *> m_listeners;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFIRSTPERSONGUN_H__

