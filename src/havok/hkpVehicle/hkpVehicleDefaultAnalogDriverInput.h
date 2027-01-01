#pragma once
#ifndef __HKPVEHICLEDEFAULTANALOGDRIVERINPUT_H__
#define __HKPVEHICLEDEFAULTANALOGDRIVERINPUT_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleDriverInputClass.h"

class hkpVehicleDriverInputAnalogStatus : public hkpVehicleDriverInputStatus
{
public:
    static hkClass const & staticClass();

    hkpVehicleDriverInputAnalogStatus();
    explicit hkpVehicleDriverInputAnalogStatus(hkFinishLoadedObjectFlag flag)
        : hkpVehicleDriverInputStatus(flag)
    {
    }

    virtual ~hkpVehicleDriverInputAnalogStatus() {}
    virtual hkpVehicleDriverInputStatus * clone() const;

    float m_positionX;
    float m_positionY;
    hkBool m_handbrakeButtonPressed;
    hkBool m_reverseButtonPressed;
};

class hkpVehicleDefaultAnalogDriverInput : public hkpVehicleDriverInput
{
public:
    static hkClass const & staticClass();

    hkpVehicleDefaultAnalogDriverInput();
    explicit hkpVehicleDefaultAnalogDriverInput(hkFinishLoadedObjectFlag flag)
        : hkpVehicleDriverInput(flag)
    {
    }

    virtual void calcDriverInput(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInputStatus const * status, FilteredDriverInputOutput & output);
    virtual float calcAcceleratorInput(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInputAnalogStatus const * status, FilteredDriverInputOutput & output) const;
    virtual float calcBrakeInput(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInputAnalogStatus const * status, FilteredDriverInputOutput & output) const;
    virtual hkBool calcTryingToReverse(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInputAnalogStatus const * status, FilteredDriverInputOutput & output);
    virtual float calcSteeringInput(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInputAnalogStatus const * status, FilteredDriverInputOutput & output) const;

    float m_slopeChangePointX;
    float m_initialSlope;
    float m_deadZone;
    hkBool m_autoReverse;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDEFAULTANALOGDRIVERINPUT_H__

