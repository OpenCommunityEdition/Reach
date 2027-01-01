#pragma once
#ifndef __HKPVEHICLEDEFAULTSUSPENSION_H__
#define __HKPVEHICLEDEFAULTSUSPENSION_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleSuspensionClass.h"

class hkpVehicleDefaultSuspension : public hkpVehicleSuspension
{
public:
    struct WheelSpringSuspensionParameters
    {
        static hkClass const & staticClass();

        float m_strength;
        float m_dampingCompression;
        float m_dampingRelaxation;
    };

    static hkClass const & staticClass();

    hkpVehicleDefaultSuspension();
    explicit hkpVehicleDefaultSuspension(hkFinishLoadedObjectFlag flag)
        : hkpVehicleSuspension(flag), m_wheelSpringParams(flag)
    {
    }

    virtual void calcSuspension(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleWheelCollide::CollisionDetectionWheelOutput const * wheels, float * forces);

    hkArray<WheelSpringSuspensionParameters> m_wheelSpringParams;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDEFAULTSUSPENSION_H__

