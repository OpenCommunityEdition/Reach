#pragma once
#ifndef __HKPVEHICLEDEFAULTENGINE_H__
#define __HKPVEHICLEDEFAULTENGINE_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"

#include "havok\hkpVehicle\hkpVehicleDriverInputClass.h"
#include "havok\hkpVehicle\hkpVehicleTransmissionClass.h"

/* ---------- constants */

/* ---------- definitions */

class hkpVehicleInstance;

class hkpVehicleEngine : public hkReferencedObject
{
protected:
    hkpVehicleEngine();

public:
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleEngine * object = static_cast<hkpVehicleEngine *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleEngine(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    struct EngineOutput
    {
        float m_torque;
        float m_rpm;
    };

    virtual void calcEngineInfo(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInput::FilteredDriverInputOutput const & filteredInput,
        hkpVehicleTransmission::TransmissionOutput const & transmissionInfo, EngineOutput & engineInfo) = 0;
};

class hkpVehicleDefaultEngine : public hkpVehicleEngine
{
public:
    static hkClass const & staticClass();

    hkpVehicleDefaultEngine();
    explicit hkpVehicleDefaultEngine(hkFinishLoadedObjectFlag flag)
        : hkpVehicleEngine(flag)
    {
    }

    virtual void calcEngineInfo(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInput::FilteredDriverInputOutput const & filteredInput,
        hkpVehicleTransmission::TransmissionOutput const & transmissionInfo, EngineOutput & engineInfo);

    float m_minRPM;
    float m_optRPM;
    float m_maxRPM;
    float m_maxTorque;
    float m_torqueFactorAtMinRPM;
    float m_torqueFactorAtMaxRPM;
    float m_resistanceFactorAtMinRPM;
    float m_resistanceFactorAtOptRPM;
    float m_resistanceFactorAtMaxRPM;
    float m_clutchSlipRPM;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDEFAULTENGINE_H__

