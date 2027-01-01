#pragma once
#ifndef __HKPVEHICLEDATA_H__
#define __HKPVEHICLEDATA_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkpVehicle/hkpVehicleFrictionClass.h"
#include "havok/hkpVehicle/hkpVehicleSuspensionClass.h"

class hkpRigidBody;

class hkpVehicleData : public hkReferencedObject
{
public:
    struct WheelComponentParams
    {
        static hkClass const & staticClass();

        float m_radius;
        float m_mass;
        float m_width;
        float m_friction;
        float m_viscosityFriction;
        float m_maxFriction;
        float m_slipAngle;
        float m_forceFeedbackMultiplier;
        float m_maxContactBodyAcceleration;
        hkInt8 m_axle;
    };

    static hkClass const & staticClass();
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleData * object = static_cast<hkpVehicleData *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkpVehicleData();
    explicit hkpVehicleData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_wheelParams(flag), m_numWheelsPerAxle(flag)
    {
    }

    virtual void init(hkArray<hkpVehicleSuspension::SuspensionWheelParameters> const & suspension, hkpRigidBody * chassis);

    __declspec(align(16)) float m_gravity[4];
    hkInt8 m_numWheels;
    hkRotation m_chassisOrientation;
    float m_torqueRollFactor;
    float m_torquePitchFactor;
    float m_torqueYawFactor;
    float m_extraTorqueFactor;
    float m_maxVelocityForPositionalFriction;
    float m_chassisUnitInertiaYaw;
    float m_chassisUnitInertiaRoll;
    float m_chassisUnitInertiaPitch;
    float m_frictionEqualizer;
    float m_normalClippingAngleCos;
    float m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams> m_wheelParams;
    hkArray<hkInt8> m_numWheelsPerAxle;
    hkpVehicleFrictionDescription m_frictionDescription;
    __declspec(align(16)) float m_chassisFrictionInertiaInvDiag[4];
    hkBool m_alreadyInitialised;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDATA_H__

