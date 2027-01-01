/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok\hkpVehicle\hkpVehicleDefaultSteering.h"

#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkpVehicle/hkpVehicleData.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpVehicleSteering::hkpVehicleSteering()
{
}

hkpVehicleDefaultSteering::hkpVehicleDefaultSteering()
{
    m_maxSteeringAngle = 0.f;
    m_maxSpeedFullSteeringAngle = 0.f;
}

void hkpVehicleDefaultSteering::calcMainSteeringAngle(float deltaTime, hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInput::FilteredDriverInputOutput const & input, SteeringAnglesOutput & output)
{
    float steeringInput = input.m_steeringWheelInput;
    output.m_mainSteeringAngle = steeringInput * m_maxSteeringAngle;

    hkTransform const & chassisToWorld = vehicle->getChassis()->getTransform();
    hkVector4 const & forwardDirection = vehicle->m_data->m_chassisOrientation.getColumn(1);
    hkVector4 forwardWS;
    forwardWS.setRotatedDir(chassisToWorld.getRotation(), forwardDirection);

    {
        float vehicleSpeed = vehicle->getChassis()->getLinearVelocity().dot3(forwardWS);
        if (vehicleSpeed > m_maxSpeedFullSteeringAngle)
        {
            float ratio = m_maxSpeedFullSteeringAngle / vehicleSpeed;
            output.m_mainSteeringAngle = output.m_mainSteeringAngle * ratio * ratio;
        }
    }
}

void hkpVehicleDefaultSteering::calcSteering(float deltaTime, hkpVehicleInstance const * vehicle,
    hkpVehicleDriverInput::FilteredDriverInputOutput const & input, SteeringAnglesOutput & output)
{
    calcMainSteeringAngle(deltaTime, vehicle, input, output);
    for (int i = 0; i < m_doesWheelSteer.getSize(); ++i)
    {
        if (m_doesWheelSteer[i])
        {
            output.m_wheelsSteeringAngle[i] = output.m_mainSteeringAngle;
        }
        else
        {
            output.m_wheelsSteeringAngle[i] = 0.f;
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpVehicleDefaultSteering::hkpVehicleDefaultSteering(void);
// public: virtual void hkpVehicleDefaultSteering::calcMainSteeringAngle(float, class hkpVehicleInstance const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput const &, struct hkpVehicleSteering::SteeringAnglesOutput &);
// public: virtual void hkpVehicleDefaultSteering::calcSteering(float, class hkpVehicleInstance const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput const &, struct hkpVehicleSteering::SteeringAnglesOutput &);
// protected: hkpVehicleSteering::hkpVehicleSteering(void);

//public: hkpVehicleDefaultSteering::hkpVehicleDefaultSteering(void)
//{
//    mangled_ppc("??0hkpVehicleDefaultSteering@@QAA@XZ");
//};

//public: virtual void hkpVehicleDefaultSteering::calcMainSteeringAngle(float, class hkpVehicleInstance const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput const &, struct hkpVehicleSteering::SteeringAnglesOutput &)
//{
//    mangled_ppc("?calcMainSteeringAngle@hkpVehicleDefaultSteering@@UAAXMPBVhkpVehicleInstance@@ABUFilteredDriverInputOutput@hkpVehicleDriverInput@@AAUSteeringAnglesOutput@hkpVehicleSteering@@@Z");
//};

//public: virtual void hkpVehicleDefaultSteering::calcSteering(float, class hkpVehicleInstance const *, struct hkpVehicleDriverInput::FilteredDriverInputOutput const &, struct hkpVehicleSteering::SteeringAnglesOutput &)
//{
//    mangled_ppc("?calcSteering@hkpVehicleDefaultSteering@@UAAXMPBVhkpVehicleInstance@@ABUFilteredDriverInputOutput@hkpVehicleDriverInput@@AAUSteeringAnglesOutput@hkpVehicleSteering@@@Z");
//};

//protected: hkpVehicleSteering::hkpVehicleSteering(void)
//{
//    mangled_ppc("??0hkpVehicleSteering@@IAA@XZ");
//};

