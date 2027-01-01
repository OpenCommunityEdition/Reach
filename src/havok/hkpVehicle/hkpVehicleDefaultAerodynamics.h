#pragma once
#ifndef __HKPVEHICLEDEFAULTAERODYNAMICS_H__
#define __HKPVEHICLEDEFAULTAERODYNAMICS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpVehicleInstance;

class hkpVehicleAerodynamics : public hkReferencedObject
{
protected:
    hkpVehicleAerodynamics();

public:
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleAerodynamics * object = static_cast<hkpVehicleAerodynamics *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleAerodynamics(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    struct AerodynamicsDragOutput
    {
        hkVector4 m_aerodynamicsForce;
        hkVector4 m_aerodynamicsTorque;
    };

    virtual void calcAerodynamics(float deltaTime, hkpVehicleInstance const * vehicle, AerodynamicsDragOutput & output) = 0;
};

class hkpVehicleDefaultAerodynamics : public hkpVehicleAerodynamics
{
public:
    static hkClass const & staticClass();

    hkpVehicleDefaultAerodynamics();
    explicit hkpVehicleDefaultAerodynamics(hkFinishLoadedObjectFlag flag)
        : hkpVehicleAerodynamics(flag)
    {
    }

    virtual void calcAerodynamics(float deltaTime, hkpVehicleInstance const * vehicle, AerodynamicsDragOutput & output);
    virtual float calcAerodynamicDrag(float forwardSpeed) const;
    virtual float calcAerodynamicLift(float forwardSpeed) const;

    float m_airDensity;
    float m_frontalArea;
    float m_dragCoefficient;
    float m_liftCoefficient;
    __declspec(align(16)) float m_extraGravityws[4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDEFAULTAERODYNAMICS_H__

