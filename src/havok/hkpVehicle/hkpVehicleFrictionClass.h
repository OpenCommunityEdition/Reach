#pragma once
#ifndef __HKPVEHICLEFRICTIONCLASS_H__
#define __HKPVEHICLEFRICTIONCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"

#include "havok/hkbase/hkMatrix3.h"

struct hkpVehicleFrictionDescription
{
    struct Cinfo
    {
        hkVector4 m_wheelPosition[2];
        hkVector4 m_chassisCenterOfMass;
        hkVector4 m_chassisRight;
        hkVector4 m_chassisForward;
        hkVector4 m_chassisUp;
        hkMatrix3 m_chassisInertiaInv;
        float m_chassisMassInv;
        float m_wheelAxleAngularInertia[2];
        float m_wheelRadius[2];
        float m_frictionEqualizer;
    };

    struct AxisDescription
    {
        static hkClass const & staticClass();

        float m_frictionCircleYtab[16];
        float m_xStep;
        float m_xStart;
        float m_wheelSurfaceInertia;
        float m_wheelSurfaceInertiaInv;
        float m_wheelChassisMassRatio;
        float m_wheelRadius;
        float m_wheelRadiusInv;
        float m_wheelDownForceFactor;
        float m_wheelDownForceSumFactor;
    };

    static hkClass const & staticClass();

    float m_wheelDistance;
    float m_chassisMassInv;
    AxisDescription m_axleDescr[2];
};

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

struct hkpVehicleFrictionStatus
{
    struct AxisStatus
    {
        static hkClass const & staticClass();

        float m_forward_slip_velocity;
        float m_side_slip_velocity;
        float m_skid_energy_density;
        float m_side_force;
        float m_delayed_forward_impulse;
        float m_sideRhs;
        float m_forwardRhs;
        float m_relativeSideForce;
        float m_relativeForwardForce;

        void init();
    };

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpVehicleFrictionStatus) &&
            hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                "n == sizeof(hkpVehicleFrictionStatus)",
                "d:\\build\\20090926_024535\\Source\\Physics/Vehicle/Friction/hkpVehicleFriction.h", 112))
        {
            __debugbreak();
        }
        return storage;
    }

    hkpVehicleFrictionStatus();
    explicit hkpVehicleFrictionStatus(hkFinishLoadedObjectFlag)
    {
    }

    AxisStatus m_axis[2];
};

/* ---------- prototypes */

extern "C" void hkVehicleFrictionDescriptionInitValues(hkpVehicleFrictionDescription::Cinfo const & in,
    hkpVehicleFrictionDescription & out);

/* ---------- globals */

extern hkClass const hkpVehicleFrictionDescriptionAxisDescriptionClass;
extern hkTypeInfo const hkpVehicleFrictionDescriptionAxisDescriptionTypeInfo;
extern hkClass const hkpVehicleFrictionDescriptionClass;
extern hkTypeInfo const hkpVehicleFrictionDescriptionTypeInfo;
extern hkClass const hkpVehicleFrictionStatusAxisStatusClass;
extern hkTypeInfo const hkpVehicleFrictionStatusAxisStatusTypeInfo;
extern hkClass const hkpVehicleFrictionStatusClass;
extern hkTypeInfo const hkpVehicleFrictionStatusTypeInfo;

/* ---------- public code */

inline void hkpVehicleFrictionStatus::AxisStatus::init()
{
    m_forward_slip_velocity = 0.0f;
    m_side_slip_velocity = 0.0f;
    m_skid_energy_density = 0.0f;
    m_side_force = 0.0f;
    m_delayed_forward_impulse = 0.0f;
    m_sideRhs = 0.0f;
    m_forwardRhs = 0.0f;
    m_relativeSideForce = 0.0f;
    m_relativeForwardForce = 0.0f;
}

inline hkpVehicleFrictionStatus::hkpVehicleFrictionStatus()
{
    m_axis[0].init();
    m_axis[1].init();
}

#endif // __HKPVEHICLEFRICTIONCLASS_H__

