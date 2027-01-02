#pragma once
#ifndef __HKPCOLLISIONLISTENER_H__
#define __HKPCOLLISIONLISTENER_H__

/* ---------- headers */

#ifdef HK_LIBRARY_BUILD
#include "havok/hkpdynamics/hkpContactListener.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkContactPointMaterialClass.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
class hkpRigidBody;
class hkpSimpleContactConstraintData;
struct hkpSimpleContactConstraintAtom;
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

#ifdef HK_LIBRARY_BUILD
class hkpContactPointProperties : public hkpSolverResults, public hkContactPointMaterial
{
public:
    unsigned int * getStartOfExtendedUserData(hkpSimpleContactConstraintAtom const * atom);

    union
    {
        float m_internalData;
        float m_internalDataA;
    };
};
#else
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

#endif

#ifdef HK_LIBRARY_BUILD
class hkpCollisionEvent
{
public:
    enum CallbackSource { SOURCE_A, SOURCE_B, SOURCE_WORLD };
    hkpCollisionEvent(CallbackSource source, hkpRigidBody * a, hkpRigidBody * b, hkpSimpleConstraintContactMgr * mgr);
    CallbackSource m_source;
    hkpRigidBody * m_bodies[2];
    hkpSimpleConstraintContactMgr * m_contactMgr;
};

class hkpContactPointEvent : public hkpCollisionEvent
{
public:
    enum Type { TYPE_TOI, TYPE_MANIFOLD, TYPE_EXPAND_MANIFOLD, TYPE_MANIFOLD_AT_END_OF_STEP, TYPE_MANIFOLD_FROM_SAVED_CONTACT_POINT };

    hkpContactPointEvent(CallbackSource source, hkpRigidBody * a, hkpRigidBody * b, hkpSimpleConstraintContactMgr * mgr,
        Type type, hkContactPoint * point, hkpContactPointProperties * props, float * velocity, float * rotateNormal,
        hkBool fullManifold, hkBool first, hkBool last, unsigned int * keys,
        hkpVelocityAccumulator * accumulatorA, hkpVelocityAccumulator * accumulatorB);

    hkBool isToi(void) const;
    float getSeparatingVelocity(void) const;
    void setSeparatingVelocity(float velocity) const;
    float getRotateNormal(void) const;
    void setRotateNormal(float normal) const;

    Type m_type;
    hkContactPoint * m_contactPoint;
    hkpContactPointProperties * m_contactPointProperties;
    hkBool m_firingCallbacksForFullManifold;
    hkBool m_firstCallbackForFullManifold;
    hkBool m_lastCallbackForFullManifold;
    float * m_separatingVelocity;
    float * m_rotateNormal;
    unsigned int * m_shapeKeyStorage;
    hkpVelocityAccumulator * m_accumulators[2];
};
#else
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

#endif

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

