#pragma once
#ifndef __HKPVEHICLEINSTANCE_H__
#define __HKPVEHICLEINSTANCE_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpUnaryAction.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpVehicle/hkpVehicleFrictionClass.h"

class hkpRigidBody;
class hkpVelocityAccumulator;
class hkpVehicleData;
class hkpVehicleDriverInput;
class hkpVehicleSteering;
class hkpVehicleEngine;
class hkpVehicleTransmission;
class hkpVehicleBrake;
class hkpVehicleSuspension;
class hkpVehicleAerodynamics;
#include "havok/hkpVehicle/hkpVehicleWheelCollideClass.h"
class hkpVehicleWheelCollide;
class hkpTyremarksInfo;
class hkpVehicleVelocityDamper;
class hkpVehicleDriverInputStatus;

class hkpVehicleInstance : public hkpUnaryAction
{
public:
    struct WheelInfo
    {
        static hkClass const & staticClass();

        hkContactPoint m_contactPoint;
        float m_contactFriction;
        hkpRigidBody * m_contactBody;
        unsigned int m_contactShapeKey[8];
        hkVector4 m_hardPointWs;
        hkVector4 m_rayEndPointWs;
        float m_currentSuspensionLength;
        hkVector4 m_suspensionDirectionWs;
        hkVector4 m_spinAxisChassisSpace;
        hkVector4 m_spinAxisWs;
        hkQuaternion m_steeringOrientationChassisSpace;
        float m_spinVelocity;
        float m_spinAngle;
        float m_skidEnergyDensity;
        float m_sideForce;
        float m_forwardSlipVelocity;
        float m_sideSlipVelocity;
    };

    static hkClass const & staticClass();
    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpVehicleInstance * object = static_cast<hkpVehicleInstance *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleInstance(hkpRigidBody * chassis);
    hkpRigidBody * getChassis() const;
    hkUint8 getNumWheels() const;
    void updateBeforeCollisionDetection();
    void stepVehicleUsingWheelCollideOutput(hkStepInfo const & stepInfo,
        hkpVehicleWheelCollide::CollisionDetectionWheelOutput const * output);
    explicit hkpVehicleInstance(hkFinishLoadedObjectFlag flag)
        : hkpUnaryAction(flag), m_wheelsInfo(flag), m_frictionStatus(flag),
          m_isFixed(flag), m_wheelsSteeringAngle(flag)
    {
    }

    virtual ~hkpVehicleInstance();
    virtual void applyAction(hkStepInfo const & step);
    virtual void getPhantoms(hkArray<hkpPhantom *> & phantoms);
    virtual hkpAction * clone(hkArray<hkpEntity *> const & entities, hkArray<hkpPhantom *> const & phantoms) const;
    virtual void init();
    virtual void addToWorld(hkpWorld * world);
    virtual void removeFromWorld();
    virtual void calcCurrentPositionAndRotation(hkpRigidBody const * chassis,
        hkpVehicleSuspension const * suspension, int wheel, hkVector4 & position, hkQuaternion & rotation);
    virtual float calcRPM() const;
    virtual float calcKMPH() const;
    virtual float calcMPH() const;
    virtual void handleFixedGroundAccum(hkpRigidBody * body, hkpVelocityAccumulator & accumulator);

    hkpVehicleData * m_data;
    hkpVehicleDriverInput * m_driverInput;
    hkpVehicleSteering * m_steering;
    hkpVehicleEngine * m_engine;
    hkpVehicleTransmission * m_transmission;
    hkpVehicleBrake * m_brake;
    hkpVehicleSuspension * m_suspension;
    hkpVehicleAerodynamics * m_aerodynamics;
    hkpVehicleWheelCollide * m_wheelCollide;
    hkpTyremarksInfo * m_tyreMarks;
    hkpVehicleVelocityDamper * m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
    hkpVehicleFrictionStatus m_frictionStatus;
    hkpVehicleDriverInputStatus * m_deviceStatus;
    hkArray<hkBool> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
    hkBool m_tryingToReverse;
    float m_torque;
    float m_rpm;
    float m_mainSteeringAngle;
    hkArray<float> m_wheelsSteeringAngle;
    hkBool m_isReversing;
    hkInt8 m_currentGear;
    hkBool m_delayed;
    float m_clutchDelayCountdown;
};

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEINSTANCE_H__

