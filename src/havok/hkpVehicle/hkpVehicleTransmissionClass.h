#pragma once
#ifndef __HKPVEHICLETRANSMISSIONCLASS_H__
#define __HKPVEHICLETRANSMISSIONCLASS_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkpVehicleTransmission : public hkReferencedObject
{
public:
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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLETRANSMISSIONCLASS_H__

