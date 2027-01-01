#pragma once
#ifndef __HKPVEHICLEDEFAULTTRANSMISSION_H__
#define __HKPVEHICLEDEFAULTTRANSMISSION_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleTransmissionClass.h"
#include "havok/hkbase/hkArrayUtil.h"

class hkpVehicleDefaultTransmission : public hkpVehicleTransmission
{
public:
    static hkClass const & staticClass();

    hkpVehicleDefaultTransmission();
    explicit hkpVehicleDefaultTransmission(hkFinishLoadedObjectFlag flag)
        : hkpVehicleTransmission(flag), m_gearsRatio(flag), m_wheelsTorqueRatio(flag)
    {
    }

    virtual void calcTransmission(float deltaTime, hkpVehicleInstance const * vehicle, TransmissionOutput & output);
    virtual float calcMainTransmittedTorque(hkpVehicleInstance const * vehicle, TransmissionOutput & output) const;
    virtual float calcTransmissionRPM(hkpVehicleInstance const * vehicle, TransmissionOutput & output) const;
    virtual hkBool calcIsReversing(hkpVehicleInstance const * vehicle, TransmissionOutput & output) const;
    virtual void updateCurrentGear(float deltaTime, hkpVehicleInstance const * vehicle, TransmissionOutput & output);
    virtual float getCurrentRatio(hkpVehicleInstance const * vehicle, TransmissionOutput & output) const;

    static float calculatePrimaryTransmissionRatio(float vehicleTopSpeed, float wheelRadius, float maxEngineRpm, float topGearRatio);

    float m_downshiftRPM;
    float m_upshiftRPM;
    float m_primaryTransmissionRatio;
    float m_clutchDelayTime;
    float m_reverseGearRatio;
    hkArray<float> m_gearsRatio;
    hkArray<float> m_wheelsTorqueRatio;

protected:
    void checkTotalWheelTorqueRatio(hkpVehicleInstance const * vehicle) const;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDEFAULTTRANSMISSION_H__


