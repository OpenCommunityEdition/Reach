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

    hkpVehicleTransmission();
    explicit hkpVehicleTransmission(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    struct TransmissionOutput
    {
        float m_transmissionRPM;
        float m_mainTransmittedTorque;
        float * m_wheelsTransmittedTorque;
        hkUint8 m_isDelayed;
        hkUint8 m_reversing;
        hkInt8 m_currentGear;
        float m_clutchDelayCountdown;
    };

    virtual void calcTransmission(float deltaTime, hkpVehicleInstance const * vehicle, TransmissionOutput & output) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLETRANSMISSIONCLASS_H__

