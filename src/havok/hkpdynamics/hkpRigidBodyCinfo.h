#pragma once
#ifndef __HKPRIGIDBODYCINFO_H__
#define __HKPRIGIDBODYCINFO_H__

/* ---------- headers */

#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkpdynamics/hkpMaterial.h"
#include "havok/hkpdynamics/hkpMotion.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMassProperties;
class hkpShape;
class hkLocalFrame;

enum hkpCollidableQualityType
{
    HK_COLLIDABLE_QUALITY_BULLET = 6,
    HK_COLLIDABLE_QUALITY_FIXED = 0,
    HK_COLLIDABLE_QUALITY_KEYFRAMED = 1,
    HK_COLLIDABLE_QUALITY_MOVING = 2,
    HK_COLLIDABLE_QUALITY_INVALID = -1
};

class hkpRigidBodyCinfo
{
public:
    enum SolverDeactivation
    {
        SOLVER_DEACTIVATION_INVALID,
        SOLVER_DEACTIVATION_OFF,
        SOLVER_DEACTIVATION_LOW,
        SOLVER_DEACTIVATION_MEDIUM,
        SOLVER_DEACTIVATION_HIGH,
        SOLVER_DEACTIVATION_MAX
    };

    hkpRigidBodyCinfo();
    void setMassProperties(hkpMassProperties const & properties);
    void setTransform(hkTransform const & transform);

    unsigned int m_collisionFilterInfo;
    hkpShape const * m_shape;
    hkLocalFrame * m_localFrame;
    hkEnum<hkpMaterial::ResponseType, signed char> m_collisionResponse;
    hkUint16 m_contactPointCallbackDelay;
    hkVector4 m_position;
    hkQuaternion m_rotation;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkMatrix3 m_inertiaTensor;
    hkVector4 m_centerOfMass;
    float m_mass;
    float m_linearDamping;
    float m_angularDamping;
    float m_gravityFactor;
    float m_friction;
    float m_restitution;
    float m_maxLinearVelocity;
    float m_maxAngularVelocity;
    float m_allowedPenetrationDepth;
    hkEnum<hkpMotion::MotionType, signed char> m_motionType;
    hkBool m_enableDeactivation;
    hkEnum<SolverDeactivation, signed char> m_solverDeactivation;
    hkEnum<hkpCollidableQualityType, signed char> m_qualityType;
    hkInt8 m_autoRemoveLevel;
    hkUint8 m_responseModifierFlags;
    hkUint8 m_numShapeKeysInContactPointProperties;
    hkBool m_forceCollideOntoPpu;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRIGIDBODYCINFO_H__

