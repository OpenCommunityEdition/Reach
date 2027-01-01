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

struct hkpContactPointRemovedEvent
{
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
