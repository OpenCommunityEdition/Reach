/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok\hkpVehicle\hkpVehicleDefaultSuspension.h"

#include "havok/hkpVehicle/hkpVehicleData.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpVehicleDefaultSuspension::calcSuspension(float deltaTime, hkpVehicleInstance const * vehicle,
    hkpVehicleWheelCollide::CollisionDetectionWheelOutput const * wheels, float * forces)
{
    float chassisMass = vehicle->getChassis()->getMass();
    for (int i = 0; i < vehicle->m_data->m_numWheels; ++i)
    {
        if (wheels[i].m_contactBody)
        {
            float force;
            float currentLength;
            float compression;
            {
                float restLength = m_wheelParams[i].m_length;
                currentLength = wheels[i].m_currentSuspensionLength;
                compression = restLength - currentLength;
                force = m_wheelSpringParams[i].m_strength * compression * wheels[i].m_suspensionScalingFactor;
            }
            {
                float speed = wheels[i].m_suspensionClosingSpeed;
                float damping;
                if (speed < 0.f)
                {
                    damping = m_wheelSpringParams[i].m_dampingCompression;
                }
                else
                {
                    damping = m_wheelSpringParams[i].m_dampingRelaxation;
                }
                force -= damping * speed;
            }
            forces[i] = force * chassisMass;
        }
        else
        {
            forces[i] = 0.f;
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpVehicleDefaultSuspension::calcSuspension(float, class hkpVehicleInstance const *, struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput const *, float *);
// public: struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters & hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::operator[](int);

//public: virtual void hkpVehicleDefaultSuspension::calcSuspension(float, class hkpVehicleInstance const *, struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput const *, float *)
//{
//    mangled_ppc("?calcSuspension@hkpVehicleDefaultSuspension@@UAAXMPBVhkpVehicleInstance@@PBUCollisionDetectionWheelOutput@hkpVehicleWheelCollide@@PAM@Z");
//};

//public: struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters & hkArrayBase<struct hkpVehicleDefaultSuspension::WheelSpringSuspensionParameters>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@@@QAAAAUWheelSpringSuspensionParameters@hkpVehicleDefaultSuspension@@H@Z");
//};

