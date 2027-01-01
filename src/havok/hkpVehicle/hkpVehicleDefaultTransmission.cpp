/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleDefaultTransmission.h"
#include "havok\hkpVehicle\hkpVehicleInstance.h"
#include "havok\hkpVehicle\hkpVehicleData.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMath.h"

#define __FILE_HAVOK__ ".\\Transmission\\Default\\hkpVehicleDefaultTransmission.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpVehicleTransmission::hkpVehicleTransmission()
{
}

hkpVehicleDefaultTransmission::hkpVehicleDefaultTransmission()
{
    m_downshiftRPM = 0.0f;
    m_upshiftRPM = 0.0f;
    m_primaryTransmissionRatio = 0.0f;
    m_clutchDelayTime = 0.0f;
    m_reverseGearRatio = 0.0f;
}

float hkpVehicleDefaultTransmission::calculatePrimaryTransmissionRatio(
    float vehicleTopSpeed,
    float wheelRadius,
    float maxEngineRpm,
    float topGearRatio)
{
#line 39
    HK_ASSERT2(0x2a408c39, vehicleTopSpeed > 0.0f, "Invalid vehicleTopSpeed passed to hkpVehicleDefaultTransmission::calculatePrimaryTransmissionRatio");
    HK_ASSERT2(0x413737ff, wheelRadius > 0.0f, "Invalid wheelRadius passed to hkpVehicleDefaultTransmission::calculatePrimaryTransmissionRatio");
    HK_ASSERT2(0x5fdc2f33, maxEngineRpm > 0.0f, "Invalid maxEngineRpm passed to hkpVehicleDefaultTransmission::calculatePrimaryTransmissionRatio");
    HK_ASSERT2(0x79faa2d6, topGearRatio > 0.0f, "Invalid topGearRatio passed to hkpVehicleDefaultTransmission::calculatePrimaryTransmissionRatio");

    float speedMps = (vehicleTopSpeed * 1.605f) / 3.6f;
    float wheelAngVel = speedMps / wheelRadius;
    float wheelRpm = (wheelAngVel * 60.0f) / 6.28318548f;
    return (maxEngineRpm / wheelRpm) / topGearRatio;
}

float hkpVehicleDefaultTransmission::getCurrentRatio(hkpVehicleInstance const * vehicle, TransmissionOutput & output) const
{
    float gearRatio = output.m_reversing ? -m_reverseGearRatio : m_gearsRatio[output.m_currentGear];
    float currentRatio = gearRatio * m_primaryTransmissionRatio;
    return currentRatio;
}

void hkpVehicleDefaultTransmission::calcTransmission(float deltaTime, hkpVehicleInstance const * vehicle, TransmissionOutput & output)
{
    checkTotalWheelTorqueRatio(vehicle);

    output.m_reversing = calcIsReversing(vehicle, output);
    output.m_mainTransmittedTorque = calcMainTransmittedTorque(vehicle, output);
    output.m_transmissionRPM = calcTransmissionRPM(vehicle, output);

    for (int i = 0; i < m_wheelsTorqueRatio.getSize(); ++i)
    {
        output.m_wheelsTransmittedTorque[i] = output.m_mainTransmittedTorque * m_wheelsTorqueRatio[i];
    }

    updateCurrentGear(deltaTime, vehicle, output);
}

float hkpVehicleDefaultTransmission::calcMainTransmittedTorque(hkpVehicleInstance const * vehicle, TransmissionOutput & output) const
{
    if (output.m_isDelayed)
    {
        return 0.0f;
    }

    float torque = vehicle->m_torque;
    float transmissionRatio = getCurrentRatio(vehicle, output);
    float transmittedTorque = torque * transmissionRatio;
    return transmittedTorque;
}

float hkpVehicleDefaultTransmission::calcTransmissionRPM(hkpVehicleInstance const * vehicle, TransmissionOutput & output) const
{
    checkTotalWheelTorqueRatio(vehicle);

    float const secondsPerMinute = 60.0f;
    float const radsToRevs = 0.15915494f;
    float wheelRPM = 0.0f;
    int idx;

    for (idx = 0; idx < vehicle->m_data->m_numWheels; ++idx)
    {
        hkpVehicleInstance::WheelInfo const & wheelInfo = vehicle->m_wheelsInfo[idx];
        float wheelSpinRpm = wheelInfo.m_spinVelocity * secondsPerMinute * radsToRevs;
        wheelRPM += wheelSpinRpm * m_wheelsTorqueRatio[idx];
    }

    float ratio = getCurrentRatio(vehicle, output);
    float outRpm = hkMath::max2(0.0f, wheelRPM * ratio);
    return outRpm;
}

void hkpVehicleDefaultTransmission::updateCurrentGear(float deltaTime, hkpVehicleInstance const * vehicle, TransmissionOutput & output)
{
    output.m_clutchDelayCountdown -= deltaTime;

    if (output.m_isDelayed && output.m_clutchDelayCountdown <= 0.0f)
    {
        output.m_isDelayed = false;
    }

    if (output.m_reversing)
    {
        return;
    }

    if (output.m_transmissionRPM < m_downshiftRPM && output.m_currentGear > 0)
    {
        --output.m_currentGear;
        output.m_clutchDelayCountdown = m_clutchDelayTime;
        output.m_isDelayed = true;
    }

    if (output.m_transmissionRPM > m_upshiftRPM && (output.m_currentGear + 1) < m_gearsRatio.getSize())
    {
        ++output.m_currentGear;
        output.m_clutchDelayCountdown = m_clutchDelayTime;
        output.m_isDelayed = true;
    }
}

hkBool hkpVehicleDefaultTransmission::calcIsReversing(hkpVehicleInstance const * vehicle, TransmissionOutput & output) const
{
    if (!vehicle->m_tryingToReverse)
    {
        return false;
    }

    if (output.m_currentGear > 0)
    {
        return false;
    }

    return true;
}

void hkpVehicleDefaultTransmission::checkTotalWheelTorqueRatio(hkpVehicleInstance const * vehicle) const
{
    float totalWheelTorqueRatio = 0.0f;
    for (int i = 0; i < m_wheelsTorqueRatio.getSize(); ++i)
    {
        totalWheelTorqueRatio += m_wheelsTorqueRatio[i];
    }

    float delta = totalWheelTorqueRatio - 1.0f;
    float const maxErr = 0.001f;
    if (hkMath::fabs(delta) > maxErr)
    {
#line 166
        HK_WARN(0x62d0b819, "Total wheel torque ratio differs from recommended value of 1.0f.");
    }
}
