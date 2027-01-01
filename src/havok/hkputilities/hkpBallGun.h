#pragma once
#ifndef __HKPBALLGUN_H__
#define __HKPBALLGUN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpFirstPersonGun.h"

template<typename T> class hkQueue;

class hkpBallGun : public hkpFirstPersonGun
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpBallGun * object = static_cast<hkpBallGun *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpBallGun(int maxBulletsInWorld);
    explicit hkpBallGun(hkFinishLoadedObjectFlag flag);
    virtual ~hkpBallGun();
    virtual void fireGun(hkpWorld * world, hkTransform const & view);
    virtual void reset(hkpWorld * world);

    float m_bulletRadius;
    float m_bulletVelocity;
    float m_bulletMass;
    float m_damageMultiplier;
    int m_maxBulletsInWorld;
    hkVector4 m_bulletOffsetFromCenter;
    hkQueue<hkpRigidBody *> * m_addedBodies;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBALLGUN_H__

