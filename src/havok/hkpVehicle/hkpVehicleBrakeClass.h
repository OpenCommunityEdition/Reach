#pragma once
#ifndef __HKPVEHICLEBRAKECLASS_H__
#define __HKPVEHICLEBRAKECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpVehicle/hkpVehicleDriverInputClass.h"

class hkpVehicleInstance;

class hkpVehicleBrake : public hkReferencedObject
{
public:
    struct WheelBreakingOutput;

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleBrake * object = static_cast<hkpVehicleBrake *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    hkpVehicleBrake();

public:
    explicit hkpVehicleBrake(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    virtual void calcBreakingInfo(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInput::FilteredDriverInputOutput const & input, WheelBreakingOutput & output) = 0;
};

/* ---------- constants */

/* ---------- definitions */

struct hkpVehicleBrake::WheelBreakingOutput
{
    hkArray<float> m_brakingTorque;
    hkArray<hkBool> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEBRAKECLASS_H__

