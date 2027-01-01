#pragma once
#ifndef __HKPVEHICLETRANSMISSIONCLASS_H__
#define __HKPVEHICLETRANSMISSIONCLASS_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpVehicleInstance;

class hkpVehicleTransmission : public hkReferencedObject
{
public:
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleTransmission * object = static_cast<hkpVehicleTransmission *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleTransmission(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    struct TransmissionOutput
    {
        float m_transmissionRPM;
        float m_mainTransmittedTorque;
        float * m_wheelsTransmittedTorque;
        hkInt8 m_numWheels;
        hkBool m_reversing;
        hkInt8 m_currentGear;
        hkBool m_isDelayed;
        float m_clutchDelayCountdown;
    };

    virtual void calcTransmission(float deltaTime, hkpVehicleInstance const * vehicle, TransmissionOutput & output) = 0;

protected:
    hkpVehicleTransmission();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLETRANSMISSIONCLASS_H__

