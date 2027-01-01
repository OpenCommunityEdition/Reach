#pragma once
#ifndef __HKPGRAVITYGUN_H__
#define __HKPGRAVITYGUN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpFirstPersonGun.h"

class hkpGravityGun : public hkpFirstPersonGun
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpGravityGun * object = static_cast<hkpGravityGun *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkpGravityGun();
    explicit hkpGravityGun(hkFinishLoadedObjectFlag flag);
    virtual void stepGun(float deltaTime, hkpWorld * world, hkpRigidBody const * body, hkTransform const & view, bool fire, bool fireAlt);
    virtual void reset(hkpWorld * world);

    hkArray<hkpRigidBody *> m_grabbedBodies;
    int m_maxNumObjectsPicked;
    float m_maxMassOfObjectPicked;
    float m_maxDistOfObjectPicked;
    float m_impulseAppliedWhenObjectNotPicked;
    float m_throwVelocity;
    hkVector4 m_capturedObjectPosition;
    hkVector4 m_capturedObjectsOffset;

private:
    hkpRigidBody * pickBody(hkTransform const & view, hkpRigidBody const * body, hkpWorld const * world) const;
    void takeObject(hkpRigidBody * object);
    hkpRigidBody * dropObject(int index);
    void gravityGunPull(hkTransform const & view, hkpRigidBody const * body, hkpWorld const * world);
    void gravityGunPush(hkTransform const & view, hkpRigidBody const * body, hkpWorld const * world);
    void gravityGunPutDown(hkTransform const & view, hkpRigidBody const * body, hkpWorld const * world);
    void gravityGunStep(float deltaTime, hkTransform const & view, hkpRigidBody const * body);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGRAVITYGUN_H__

