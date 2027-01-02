#pragma once
#ifndef __HKPVEHICLEWHEELCOLLIDECLASS_H__
#define __HKPVEHICLEWHEELCOLLIDECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpVehicleInstance;
class hkpRigidBody;
class hkpPhantom;
class hkpWorld;

class hkpVehicleWheelCollide : public hkReferencedObject
{
protected:
    hkpVehicleWheelCollide();

public:
    struct CollisionDetectionWheelOutput;

    enum WheelCollideType
    {
        INVALID_WHEEL_COLLIDE,
        RAY_CAST_WHEEL_COLLIDE,
        LINEAR_CAST_WHEEL_COLLIDE
    };

    static void operator delete(void * p)
    {
        hkpVehicleWheelCollide * object = static_cast<hkpVehicleWheelCollide *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpVehicleWheelCollide(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
        if (flag.m_finishing)
        {
            m_type = INVALID_WHEEL_COLLIDE;
        }
    }

    virtual ~hkpVehicleWheelCollide()
    {
    }

    virtual void init(hkpVehicleInstance const * vehicle) = 0;
    virtual void collideWheels(float deltaTime, hkpVehicleInstance const * vehicle, CollisionDetectionWheelOutput * output) = 0;
    virtual void getPhantoms(hkArray<hkpPhantom *> & phantoms) = 0;
    virtual void updateBeforeCollisionDetection(hkpVehicleInstance const * vehicle) = 0;
    virtual hkpVehicleWheelCollide * clone(hkpRigidBody const & chassis, hkArray<hkpPhantom *> const & phantoms) const = 0;
    virtual void addToWorld(hkpWorld * world) = 0;
    virtual void removeFromWorld() = 0;
    virtual void setCollisionFilterInfo(unsigned int filterInfo) = 0;
    virtual void wheelCollideCallback(hkpVehicleInstance const * vehicle, hkUint8 wheel, CollisionDetectionWheelOutput & output)
    {
    }
    WheelCollideType getType() const { return m_type; }

    hkBool m_alreadyUsed;
    hkEnum<WheelCollideType, hkUint8> m_type;
};

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkContactPointClass.h"

class hkpRigidBody;

struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput
{
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    hkpRigidBody * m_contactBody;
    unsigned int m_contactShapeKey[8];
    float m_currentSuspensionLength;
    float m_suspensionClosingSpeed;
    float m_suspensionScalingFactor;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEWHEELCOLLIDECLASS_H__

