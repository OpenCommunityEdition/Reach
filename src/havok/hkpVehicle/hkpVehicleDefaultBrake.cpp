#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok/hkpVehicle/hkpVehicleDefaultBrake.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkpVehicle/hkpVehicleData.h"
#include "havok/hkbase/hkMath.h"
#include <float.h>

#define __FILE_HAVOK__ ".\\Brake\\Default\\hkpVehicleDefaultBrake.cpp"
#define HK_REAL_EPSILON FLT_EPSILON

hkpVehicleBrake::hkpVehicleBrake()
    : hkReferencedObject()
{
}

hkpVehicleDefaultBrake::hkpVehicleDefaultBrake()
    : m_wheelsMinTimeToBlock(0.f)
{
}

void hkpVehicleDefaultBrake::calcBreakingInfo(float deltaTime, hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInput::FilteredDriverInputOutput const & input, WheelBreakingOutput & output)
{
    float brakeInput = input.m_brakePedalInput;
    hkBool handBrake = input.m_handbrakeOn;
    hkBool blocking = false;
    for (int i = 0; i < vehicle->m_data->m_numWheels; ++i)
    {
        output.m_isFixed[i] = hkBool(handBrake & m_wheelBrakingProperties[i].m_isConnectedToHandbrake);
        if (brakeInput > m_wheelBrakingProperties[i].m_minPedalInputToBlock)
            blocking = true;

        hkpVehicleInstance::WheelInfo const & info = vehicle->m_wheelsInfo[i];
        float spinSpeed = info.m_spinVelocity;
        float wheelMass = vehicle->m_data->m_wheelParams[i].m_mass;
        float radius = vehicle->m_data->m_wheelParams[i].m_radius;
#line 49
        HK_ASSERT2(0xad45dee3, deltaTime > HK_REAL_EPSILON, "Non-zero deltaTime required for hkpVehicleDefaultBrake::calcBreakingInfo.");
        float brakingForce = -(spinSpeed * radius) * (wheelMass * (1.f / deltaTime));
        float brakeTorque = brakingForce * radius;
        float torqueLimit = m_wheelBrakingProperties[i].m_maxBreakingTorque * brakeInput;
        if (hkMath::fabs(brakeTorque) > torqueLimit)
            brakeTorque = brakeTorque > 0.f ? torqueLimit : -torqueLimit;

        output.m_brakingTorque[i] = brakeTorque;
    }

    if (blocking)
    {
        if (output.m_wheelsTimeSinceMaxPedalInput >= m_wheelsMinTimeToBlock)
        {
            for (int i = 0; i < vehicle->m_data->m_numWheels; ++i)
            {
                if (brakeInput > m_wheelBrakingProperties[i].m_minPedalInputToBlock)
                    output.m_isFixed[i] = true;
            }
        }
        else
        {
            output.m_wheelsTimeSinceMaxPedalInput += deltaTime;
        }
    }
    else
    {
        output.m_wheelsTimeSinceMaxPedalInput = 0.f;
    }
}
