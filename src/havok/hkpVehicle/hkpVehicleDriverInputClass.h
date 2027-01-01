#pragma once
#ifndef __HKPVEHICLEDRIVERINPUTCLASS_H__
#define __HKPVEHICLEDRIVERINPUTCLASS_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpVehicleInstance;

class hkpVehicleDriverInputStatus : public hkReferencedObject
{
public:
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleDriverInputStatus * object = static_cast<hkpVehicleDriverInputStatus *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    static void * operator new(unsigned int size);
    hkpVehicleDriverInputStatus();
    explicit hkpVehicleDriverInputStatus(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    virtual ~hkpVehicleDriverInputStatus() {}
    virtual hkpVehicleDriverInputStatus * clone() const = 0;
};

class hkpVehicleDriverInput : public hkReferencedObject
{
public:
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleDriverInput * object = static_cast<hkpVehicleDriverInput *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkpVehicleDriverInput();
    explicit hkpVehicleDriverInput(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    struct FilteredDriverInputOutput
    {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        hkUint8 m_handbrakeOn;
        hkUint8 m_tryingToReverse;
    };

    virtual void calcDriverInput(float deltaTime, hkpVehicleInstance const * vehicle,
        hkpVehicleDriverInputStatus const * status, FilteredDriverInputOutput & output) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpVehicleDriverInputStatusClass;
extern hkClass const hkpVehicleDriverInputClass;

/* ---------- public code */

#endif // __HKPVEHICLEDRIVERINPUTCLASS_H__

