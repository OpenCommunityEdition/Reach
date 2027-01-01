#pragma once
#ifndef __HKPVEHICLELINEARCASTBATCHINGMANAGER_H__
#define __HKPVEHICLELINEARCASTBATCHINGMANAGER_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleCastBatchingManager.h"

class hkpCollidable;
struct hkpPairLinearCastCommand;
struct hkpRootCdPoint;
struct hkpCollisionQueryJobHeader;

class hkpVehicleLinearCastBatchingManager : public hkpVehicleCastBatchingManager
{
public:
    struct LinearCastBatch
    {
        hkpCollidable * m_collidables;
        hkpPairLinearCastCommand * m_commands;
        hkpRootCdPoint * m_results;
        hkpCollisionQueryJobHeader * m_jobHeaders;
    };

    static hkClass const & staticClass();
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleLinearCastBatchingManager * object = static_cast<hkpVehicleLinearCastBatchingManager *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleLinearCastBatchingManager(hkFinishLoadedObjectFlag flag)
        : hkpVehicleCastBatchingManager(flag)
    {
    }

    int getTotalNumCommands() const;
    void getLinearCastBatchFromBuffer(void * buffer, int numJobs, LinearCastBatch & batchOut);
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

#endif // __HKPVEHICLELINEARCASTBATCHINGMANAGER_H__

