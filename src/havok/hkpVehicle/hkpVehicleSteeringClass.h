#pragma once
#ifndef __HKPVEHICLESTEERINGCLASS_H__
#define __HKPVEHICLESTEERINGCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpVehicle/hkpVehicleDriverInputClass.h"

class hkpVehicleInstance;

class hkpVehicleSteering : public hkReferencedObject
{
public:
    struct SteeringAnglesOutput;

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleSteering * object = static_cast<hkpVehicleSteering *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleSteering(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    virtual void calcSteering(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInput::FilteredDriverInputOutput const & input, SteeringAnglesOutput & output) = 0;

protected:
    hkpVehicleSteering();
};

/* ---------- constants */

/* ---------- definitions */

struct hkpVehicleSteering::SteeringAnglesOutput
{
    float m_mainSteeringAngle;
    hkArray<float> m_wheelsSteeringAngle;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLESTEERINGCLASS_H__

