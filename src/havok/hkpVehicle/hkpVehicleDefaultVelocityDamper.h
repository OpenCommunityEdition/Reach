#pragma once
#ifndef __HKPVEHICLEDEFAULTVELOCITYDAMPER_H__
#define __HKPVEHICLEDEFAULTVELOCITYDAMPER_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkpVehicleInstance;

class hkpVehicleVelocityDamper : public hkReferencedObject
{
protected:
    hkpVehicleVelocityDamper();

public:
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleVelocityDamper * object = static_cast<hkpVehicleVelocityDamper *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleVelocityDamper(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    virtual void applyVelocityDamping(float deltaTime, hkpVehicleInstance & vehicle) = 0;
};

class hkpVehicleDefaultVelocityDamper : public hkpVehicleVelocityDamper
{
public:
    static hkClass const & staticClass();

    hkpVehicleDefaultVelocityDamper();
    explicit hkpVehicleDefaultVelocityDamper(hkFinishLoadedObjectFlag flag)
        : hkpVehicleVelocityDamper(flag)
    {
    }

    virtual void applyVelocityDamping(float deltaTime, hkpVehicleInstance & vehicle);

    float m_normalSpinDamping;
    float m_collisionSpinDamping;
    float m_collisionThreshold;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDEFAULTVELOCITYDAMPER_H__

