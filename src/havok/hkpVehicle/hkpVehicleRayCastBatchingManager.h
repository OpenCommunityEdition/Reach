#pragma once
#ifndef __HKPVEHICLERAYCASTBATCHINGMANAGER_H__
#define __HKPVEHICLERAYCASTBATCHINGMANAGER_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleCastBatchingManager.h"

class hkpVehicleRayCastBatchingManager : public hkpVehicleCastBatchingManager
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleRayCastBatchingManager * object = static_cast<hkpVehicleRayCastBatchingManager *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleRayCastBatchingManager(hkFinishLoadedObjectFlag flag)
        : hkpVehicleCastBatchingManager(flag)
    {
    }

    virtual int getBufferSize(int numJobs);
    virtual int buildAndAddCastJobs(hkpWorld const * world, int numJobs, int filterSize,
        hkJobQueue * jobQueue, hkSemaphore * semaphore, void * buffer);
    virtual void stepVehiclesUsingCastResults(hkStepInfo const & stepInfo, int numJobs, void * buffer);
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLERAYCASTBATCHINGMANAGER_H__

