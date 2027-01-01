#pragma once
#ifndef __HKPVEHICLERAYCASTBATCHINGMANAGER_H__
#define __HKPVEHICLERAYCASTBATCHINGMANAGER_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleCastBatchingManager.h"

struct hkpShapeRayCastCommand;
struct hkpWorldRayCastOutput;
struct hkpCollisionQueryJobHeader;

class hkpVehicleRayCastBatchingManager : public hkpVehicleCastBatchingManager
{
public:
    struct RaycastBatch
    {
        hkpShapeRayCastCommand * m_commands;
        hkpWorldRayCastOutput * m_results;
        hkUint8 * m_numCommandsPerVehicle;
        hkpCollisionQueryJobHeader * m_headers;
    };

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

    void getRaycastBatchFromBuffer(void * buffer, int numJobs, RaycastBatch & batch);
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLERAYCASTBATCHINGMANAGER_H__

