#pragma once
#ifndef __HKPMOUNTEDBALLGUN_H__
#define __HKPMOUNTEDBALLGUN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpBallGun.h"

class hkpMountedBallGun : public hkpBallGun
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpMountedBallGun * object = static_cast<hkpMountedBallGun *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpMountedBallGun(int maxBulletsInWorld);
    explicit hkpMountedBallGun(hkFinishLoadedObjectFlag flag);
    virtual void fireGun(hkpWorld * world, hkTransform const & view);

    hkVector4 m_position;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOUNTEDBALLGUN_H__

