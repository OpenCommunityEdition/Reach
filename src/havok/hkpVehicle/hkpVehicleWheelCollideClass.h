#pragma once
#ifndef __HKPVEHICLEWHEELCOLLIDECLASS_H__
#define __HKPVEHICLEWHEELCOLLIDECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

class hkpVehicleWheelCollide : public hkReferencedObject
{
public:
    struct CollisionDetectionWheelOutput;

    enum WheelCollideType
    {
        INVALID_WHEEL_COLLIDE,
        RAY_CAST_WHEEL_COLLIDE,
        LINEAR_CAST_WHEEL_COLLIDE
    };

    bool m_alreadyUsed;
    hkEnum<WheelCollideType, hkUint8> m_type;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEWHEELCOLLIDECLASS_H__

