#pragma once
#ifndef __HKPVEHICLELINEARCASTWHEELCOLLIDE_H__
#define __HKPVEHICLELINEARCASTWHEELCOLLIDE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpVehicle/hkpVehicleWheelCollideClass.h"
#include "havok/hkpVehicle/hkpRejectChassisListener.h"
#include "havok/hkbase/hkTransform.h"

class hkpAabbPhantom;
class hkpShape;
class hkpCylinderShape;
class hkpCollisionFilter;
class hkAabb;
struct hkpPairLinearCastCommand;
struct hkpRootCdPoint;

class hkpVehicleLinearCastWheelCollide : public hkpVehicleWheelCollide
{
public:
    struct WheelState
    {
        hkpAabbPhantom * m_phantom;
        hkpShape * m_shape;
        hkTransform m_transform;
        hkVector4 m_to;
    };

    static void * operator new(unsigned int size);
    hkpVehicleLinearCastWheelCollide();
    virtual ~hkpVehicleLinearCastWheelCollide();
    void setWheelShapes(hkpVehicleInstance const * vehicle, hkArray<hkpShape *> const & shapes);
    hkpCylinderShape * createWheelShape(float width, float radius);
    virtual void init(hkpVehicleInstance const * vehicle);
    virtual void collideWheels(float deltaTime, hkpVehicleInstance const * vehicle, CollisionDetectionWheelOutput * output);
    virtual void getPhantoms(hkArray<hkpPhantom *> & phantoms);
    virtual void updateBeforeCollisionDetection(hkpVehicleInstance const * vehicle);
    virtual hkpVehicleWheelCollide * clone(hkpRigidBody const & chassis, hkArray<hkpPhantom *> const & phantoms) const;
    virtual void addToWorld(hkpWorld * world);
    virtual void removeFromWorld();
    virtual void setCollisionFilterInfo(unsigned int filterInfo);
    virtual void wheelCollideCallback(hkpVehicleInstance const * vehicle, hkUint8 wheel, CollisionDetectionWheelOutput & output);
    virtual int getTotalNumCommands() const;
    virtual int getNumCommands(hkUint8 wheel) const;
    virtual int buildLinearCastCommands(hkpVehicleInstance const * vehicle, hkpCollisionFilter const * filter,
        hkpCollidable * collidables, hkpPairLinearCastCommand * commands, hkpRootCdPoint * results) const;
    virtual hkpRootCdPoint const * determineNearestHit(hkUint8 wheel, hkpPairLinearCastCommand const * commands) const;
    virtual hkBool castSingleWheel(hkpVehicleInstance const * vehicle, hkUint8 wheel, hkpRootCdPoint & result) const;
    virtual void getCollisionOutputFromCastResult(hkpVehicleInstance const * vehicle, hkUint8 wheel,
        hkpRootCdPoint const & result, CollisionDetectionWheelOutput & output) const;
    virtual void getCollisionOutputWithoutHit(hkpVehicleInstance const * vehicle, hkUint8 wheel,
        CollisionDetectionWheelOutput & output) const;
    void calcAabbOfWheel(hkpVehicleInstance const * vehicle, hkUint8 wheel, hkAabb & aabb) const;
    void updateWheelState(hkpVehicleInstance const * vehicle, hkUint8 wheel);
    void centerWheelContactPoint(hkpVehicleInstance const * vehicle, hkUint8 wheel, CollisionDetectionWheelOutput & output) const;

    unsigned int m_wheelCollisionFilterInfo;
    hkArray<WheelState> m_wheelStates;
    hkpRejectChassisListener m_rejectChassisListener;
    float m_maxExtraPenetration;
    float m_startPointTolerance;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLELINEARCASTWHEELCOLLIDE_H__

