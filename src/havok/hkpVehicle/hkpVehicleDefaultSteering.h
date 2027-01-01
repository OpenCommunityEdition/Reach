#pragma once
#ifndef __HKPVEHICLEDEFAULTSTEERING_H__
#define __HKPVEHICLEDEFAULTSTEERING_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleSteeringClass.h"

class hkpVehicleDefaultSteering : public hkpVehicleSteering
{
public:
    static hkClass const & staticClass();

    hkpVehicleDefaultSteering();
    explicit hkpVehicleDefaultSteering(hkFinishLoadedObjectFlag flag)
        : hkpVehicleSteering(flag), m_doesWheelSteer(flag)
    {
    }

    virtual void calcSteering(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInput::FilteredDriverInputOutput const & input, SteeringAnglesOutput & output);
    virtual void calcMainSteeringAngle(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInput::FilteredDriverInputOutput const & input, SteeringAnglesOutput & output);

    float m_maxSteeringAngle;
    float m_maxSpeedFullSteeringAngle;
    hkArray<hkBool> m_doesWheelSteer;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDEFAULTSTEERING_H__

