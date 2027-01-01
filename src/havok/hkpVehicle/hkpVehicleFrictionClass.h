#pragma once
#ifndef __HKPVEHICLEFRICTIONCLASS_H__
#define __HKPVEHICLEFRICTIONCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"

struct hkpVehicleFrictionDescription
{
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

#endif // __HKPVEHICLEFRICTIONCLASS_H__

