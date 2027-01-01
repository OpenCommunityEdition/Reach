#pragma once
#ifndef __HKPVEHICLEDRIVERINPUTCLASS_H__
#define __HKPVEHICLEDRIVERINPUTCLASS_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkpVehicleDriverInput : public hkReferencedObject
{
public:
    struct FilteredDriverInputOutput
    {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        hkUint8 m_handbrakeOn;
        hkUint8 m_tryingToReverse;
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDRIVERINPUTCLASS_H__

