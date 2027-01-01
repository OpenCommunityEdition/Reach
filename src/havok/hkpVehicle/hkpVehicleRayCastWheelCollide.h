#pragma once
#ifndef __HKPVEHICLERAYCASTWHEELCOLLIDE_H__
#define __HKPVEHICLERAYCASTWHEELCOLLIDE_H__

/* ---------- headers */

#include "havok/hkpVehicle/hkpVehicleWheelCollideClass.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkpVehicle/hkpRejectChassisListener.h"

class hkpAabbPhantom;
class hkpCollisionFilter;
class hkAabb;
struct hkpShapeRayCastCommand;
struct hkpWorldRayCastOutput;

class hkpVehicleRayCastWheelCollide : public hkpVehicleWheelCollide
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleRayCastWheelCollide * object = static_cast<hkpVehicleRayCastWheelCollide *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkpVehicleRayCastWheelCollide();
    explicit hkpVehicleRayCastWheelCollide(hkFinishLoadedObjectFlag flag)
        : hkpVehicleWheelCollide(flag), m_rejectRayChassisListener(flag)
    {
        if (flag.m_finishing)
        {
            m_type = RAY_CAST_WHEEL_COLLIDE;
        }
    }

    virtual ~hkpVehicleRayCastWheelCollide();
    virtual void init(hkpVehicleInstance const * vehicle);
    virtual void collideWheels(float deltaTime, hkpVehicleInstance const * vehicle, CollisionDetectionWheelOutput * output);
    virtual void getPhantoms(hkArray<hkpPhantom *> & phantoms);
    virtual void updateBeforeCollisionDetection(hkpVehicleInstance const * vehicle);
    virtual hkpVehicleWheelCollide * clone(hkpRigidBody const & chassis, hkArray<hkpPhantom *> const & phantoms) const;
    virtual void addToWorld(hkpWorld * world);
    virtual void removeFromWorld();
    virtual void setCollisionFilterInfo(unsigned int filterInfo);
    virtual int buildRayCastCommands(hkpVehicleInstance const * vehicle, hkpCollisionFilter const * filter,
        int filterSize, hkpShapeRayCastCommand * commands, hkpWorldRayCastOutput * results) const;
    virtual void calcWheelsAABB(hkpVehicleInstance const * vehicle, hkAabb & aabb) const;
    virtual void castSingleWheel(hkpVehicleInstance::WheelInfo const & wheel, hkpWorldRayCastOutput & output) const;
    virtual void getCollisionOutputFromCastResult(hkpVehicleInstance const * vehicle, hkUint8 wheel,
        hkpWorldRayCastOutput const & result, CollisionDetectionWheelOutput & output) const;
    virtual void getCollisionOutputWithoutHit(hkpVehicleInstance const * vehicle, hkUint8 wheel,
        CollisionDetectionWheelOutput & output) const;

    unsigned int m_wheelCollisionFilterInfo;
    hkpAabbPhantom * m_phantom;
    hkpRejectChassisListener m_rejectRayChassisListener;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLERAYCASTWHEELCOLLIDE_H__

