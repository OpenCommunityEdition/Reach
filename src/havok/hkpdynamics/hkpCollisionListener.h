#pragma once
#ifndef __HKPCOLLISIONLISTENER_H__
#define __HKPCOLLISIONLISTENER_H__

/* ---------- headers */

#ifdef HK_LIBRARY_BUILD
#include "havok/hkpdynamics/hkpContactListener.h"
#include "havok/hkbase/hkVector4.h"
class hkpRigidBody;
class hkpSimpleContactConstraintData;
class hkpSimpleConstraintContactMgr;
#else
#include "omaha\physics\havok_listeners.h"
#endif

/* ---------- constants */

/* ---------- definitions */

#ifndef HK_LIBRARY_BUILD
class hkpSimpleContactConstraintData : public hkReferencedObject
{
public:
    virtual int getType(void) const;
};

class hkpSimpleConstraintContactMgr : public hkpDynamicsContactMgr
{
public:
    unsigned long m_reserved04[4];
    hkpSimpleContactConstraintData m_contactConstraintData;
};

#endif

class hkpContactPointProperties
{
public:
    enum Flag
    {
        CONTACT_IS_NEW = 1,
    };

    float m_impulseApplied;
    float m_internalSolverData;
    unsigned long m_userData;
    unsigned short m_friction;
    unsigned char m_restitution;
    unsigned char m_flags;
};

class hkpContactPointEvent
{
public:
    enum CallbackSource
    {
        SOURCE_A,
        SOURCE_B,
        SOURCE_WORLD,
    };
    enum Type
    {
        TYPE_TOI,
        TYPE_MANIFOLD,
        TYPE_MANIFOLD_AT_END_OF_STEP,
        TYPE_MANIFOLD_EXPAND,
    };

    hkBool isToi(void) const;
    float getSeparatingVelocity(void) const;
    void setSeparatingVelocity(float velocity) const;
    float getRotateNormal(void) const;
    void setRotateNormal(float normal) const;

    CallbackSource m_source;
    hkpRigidBody * m_bodies[2];
    hkpSimpleConstraintContactMgr * m_contactMgr;
    Type m_type;
    hkContactPoint * m_contactPoint;
    hkpContactPointProperties * m_contactPointProperties;
    unsigned long m_reserved1C;
    float * m_separatingVelocity;
    float * m_rotateNormal;
};

class hkpSimpleContactConstraintUtil
{
public:
    static float calculateSeparatingVelocity(hkpRigidBody const * bodyA, hkpRigidBody const * bodyB,
        hkVector4 const & centerA, hkVector4 const & centerB, hkContactPoint const * point);
};

struct hkpContactPointConfirmedEvent
{
    hkpContactPointConfirmedEvent(hkpContactPointAddedEvent::Type type, hkpCollidable const * bodyA,
        hkpCollidable const * bodyB, hkpSimpleContactConstraintData const * data, hkContactPoint * point,
        hkpContactPointProperties * properties, float rotateNormal, float separatingVelocity);

    hkpCollidable const * m_bodyA;
    hkpCollidable const * m_bodyB;
    hkpEntity * m_callbackFiredFrom;
    hkContactPoint * m_contactPoint;
    hkpContactPointProperties * m_contactPointProperties;
    float m_rotateNormal;
    float m_separatingVelocity;
    hkEnum<hkpContactPointAddedEvent::Type, int> m_type;
    hkpSimpleContactConstraintData const * m_contactConstraintData;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONLISTENER_H__

