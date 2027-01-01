#pragma once
#ifndef __HKPVEHICLEMANAGER_H__
#define __HKPVEHICLEMANAGER_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkpVehicleInstance;
class hkpWorld;
class hkStepInfo;

class hkpVehicleManager : public hkReferencedObject
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleManager * object = static_cast<hkpVehicleManager *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleManager(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_registeredVehicles(flag)
    {
    }

    virtual ~hkpVehicleManager();
    virtual void addVehicle(hkpVehicleInstance * vehicle);
    virtual void removeVehicle(hkpVehicleInstance * vehicle);
    virtual void stepVehicles(hkStepInfo const & stepInfo);

    void addToWorld(hkpWorld * world);
    void removeFromWorld();
    hkpVehicleInstance & getVehicle(int index);
    int getNumVehicles() const;

    hkArray<hkpVehicleInstance *> m_registeredVehicles;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEMANAGER_H__

