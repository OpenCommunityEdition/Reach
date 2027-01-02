#pragma once

#include "havok/hkbase/hkBaseTypes.h"

class hkpCdBody;
class hkpCollidable;
class hkpEntity;
class hkpCollisionEvent;
class hkpContactPointEvent;
class hkpDynamicsContactMgr;
class hkpContactPointProperties;
class hkpConstraintOwner;
class hkContactPoint;
class hkpGskCache;
struct hkpProcessCollisionData;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

struct hkpContactPointAddedEvent
{
    enum Type;
    enum EventStatus;
    enum Type { TYPE_TOI = 0, TYPE_MANIFOLD = 1 };
    enum EventStatus { STATUS_ACCEPT, STATUS_REJECT };
    hkpContactPointAddedEvent(hkpDynamicsContactMgr * mgr, hkpProcessCollisionInput const * input,
        hkpProcessCollisionOutput * output, hkpCdBody const * a, hkpCdBody const * b, hkContactPoint * point,
        hkpGskCache const * cache, hkpContactPointProperties * props, float velocity, Type type);

    hkpCdBody const * m_bodyA;
    hkpCdBody const * m_bodyB;
    hkEnum<Type, int> m_type;
    hkpEntity * m_callbackFiredFrom;
    hkContactPoint * m_contactPoint;
    hkpGskCache const * m_gskCache;
    hkpContactPointProperties * m_contactPointProperties;
    float m_projectedVelocity;
    EventStatus m_status;
    hkpDynamicsContactMgr * m_internalContactMgr;
    hkpProcessCollisionInput const * m_collisionInput;
    hkpProcessCollisionOutput * m_collisionOutput;
};

struct hkpManifoldPointAddedEvent : hkpContactPointAddedEvent
{
    hkpManifoldPointAddedEvent(hkUint16 id, hkpDynamicsContactMgr * mgr, hkpProcessCollisionInput const * input,
        hkpProcessCollisionOutput * output, hkpCdBody const * a, hkpCdBody const * b, hkContactPoint * point,
        hkpGskCache const * cache, hkpContactPointProperties * props, float velocity);
    hkUint16 m_contactPointId;
    hkUint16 m_nextProcessCallbackDelay;
};

struct hkpToiPointAddedEvent : hkpContactPointAddedEvent
{
    hkpToiPointAddedEvent(hkpDynamicsContactMgr * mgr, hkpProcessCollisionInput const * input,
        hkpProcessCollisionOutput * output, hkpCdBody const * a, hkpCdBody const * b, hkContactPoint * point,
        hkpGskCache const * cache, hkpContactPointProperties * props, float time, float velocity);
    float m_time;
};

struct hkpContactPointRemovedEvent
{
    hkpContactPointRemovedEvent(hkUint16 id, hkpDynamicsContactMgr * mgr, hkpConstraintOwner * owner,
        hkpContactPointProperties * props, hkpEntity * a, hkpEntity * b);

    hkUint16 m_contactPointId;
    hkpContactPointProperties * m_contactPointProperties;
    hkpEntity * m_entityA;
    hkpEntity * m_entityB;
    hkpEntity * m_callbackFiredFrom;
    hkpDynamicsContactMgr * m_internalContactMgr;
    hkpConstraintOwner * m_constraintOwner;
};

struct hkpContactProcessEvent
{
    hkpContactProcessEvent(hkpDynamicsContactMgr * mgr, hkpCollidable const * a, hkpCollidable const * b,
        hkpProcessCollisionData * data);

    hkpCollidable const * m_collidableA;
    hkpCollidable const * m_collidableB;
    hkpEntity * m_callbackFiredFrom;
    hkpProcessCollisionData * m_collisionData;
    hkpContactPointProperties * m_contactPointProperties[256];
    hkpDynamicsContactMgr * m_internalContactMgr;
};

class hkpContactListener
{
public:
    virtual void contactPointCallback(hkpContactPointEvent const & event);
    virtual void collisionAddedCallback(hkpCollisionEvent const & event);
    virtual void collisionRemovedCallback(hkpCollisionEvent const & event);
    virtual ~hkpContactListener();
    virtual void contactPointAddedCallback(hkpContactPointAddedEvent & event);
    virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent & event);
    virtual void contactProcessCallback(hkpContactProcessEvent & event);
};
