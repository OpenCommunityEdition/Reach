#pragma once
#ifndef __HKPVEHICLESUSPENSIONCLASS_H__
#define __HKPVEHICLESUSPENSIONCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpVehicle/hkpVehicleWheelCollideClass.h"

class hkpVehicleInstance;

class hkpVehicleSuspension : public hkReferencedObject
{
public:
    struct SuspensionWheelParameters
    {
        static hkClass const & staticClass();

        hkVector4 m_hardpointChassisSpace;
        hkVector4 m_directionChassisSpace;
        float m_length;
    };

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleSuspension * object = static_cast<hkpVehicleSuspension *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkpVehicleSuspension();
    explicit hkpVehicleSuspension(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_wheelParams(flag)
    {
    }

    virtual void calcSuspension(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleWheelCollide::CollisionDetectionWheelOutput const * wheels, float * forces) = 0;

    hkArray<SuspensionWheelParameters> m_wheelParams;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpVehicleSuspensionClass;
extern hkClass const hkpVehicleSuspensionSuspensionWheelParametersClass;
extern hkTypeInfo const hkpVehicleSuspensionSuspensionWheelParametersTypeInfo;

/* ---------- public code */

#endif // __HKPVEHICLESUSPENSIONCLASS_H__

