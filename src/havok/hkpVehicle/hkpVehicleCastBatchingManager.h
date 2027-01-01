#pragma once
#ifndef __HKPVEHICLECASTBATCHINGMANAGER_H__
#define __HKPVEHICLECASTBATCHINGMANAGER_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleManager.h"

class hkJobThreadPool;
class hkJobQueue;
class hkSemaphore;

class hkpVehicleCastBatchingManager : public hkpVehicleManager
{
public:
    static void operator delete(void * p)
    {
        hkpVehicleCastBatchingManager * object = static_cast<hkpVehicleCastBatchingManager *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleCastBatchingManager(hkFinishLoadedObjectFlag flag)
        : hkpVehicleManager(flag)
    {
    }

    virtual void addVehicle(hkpVehicleInstance * vehicle);
    virtual void removeVehicle(hkpVehicleInstance * vehicle);
    virtual void stepVehiclesSynchronously(hkpWorld * world, hkJobThreadPool * threadPool,
        hkJobQueue * jobQueue, int numJobs);
    virtual void updateBeforeCollisionDetection();
    virtual int getBufferSize(int numJobs) = 0;
    virtual int buildAndAddCastJobs(hkpWorld const * world, int filterSize, int numJobs,
        hkJobQueue * jobQueue, hkSemaphore * semaphore, void * buffer) = 0;
    virtual void stepVehiclesUsingCastResults(hkStepInfo const & stepInfo, int numJobs, void * buffer) = 0;

    static int getStandardFilterSize(hkpWorld const * world);

    hkUint16 m_totalNumWheels;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLECASTBATCHINGMANAGER_H__

