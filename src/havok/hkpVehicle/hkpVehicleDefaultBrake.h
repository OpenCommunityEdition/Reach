#pragma once
#ifndef __HKPVEHICLEDEFAULTBRAKE_H__
#define __HKPVEHICLEDEFAULTBRAKE_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleBrakeClass.h"

class hkpVehicleDefaultBrake : public hkpVehicleBrake
{
public:
    struct WheelBrakingProperties
    {
        static hkClass const & staticClass();

        float m_maxBreakingTorque;
        float m_minPedalInputToBlock;
        hkBool m_isConnectedToHandbrake;
    };

    static hkClass const & staticClass();

    hkpVehicleDefaultBrake();
    explicit hkpVehicleDefaultBrake(hkFinishLoadedObjectFlag flag)
        : hkpVehicleBrake(flag), m_wheelBrakingProperties(flag)
    {
    }

    virtual void calcBreakingInfo(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInput::FilteredDriverInputOutput const & input, WheelBreakingOutput & output);

    hkArray<WheelBrakingProperties> m_wheelBrakingProperties;
    float m_wheelsMinTimeToBlock;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDEFAULTBRAKE_H__

