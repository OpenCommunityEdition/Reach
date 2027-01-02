#pragma once
#ifndef __HKPSYMMETRICAGENTLINEARCAST_H__
#define __HKPSYMMETRICAGENTLINEARCAST_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCdPointCollector.h"

struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;

/* ---------- constants */

/* ---------- definitions */

class hkpSymmetricAgentFlipBodyCollector : public hkpCdBodyPairCollector
{
public:
    static void operator delete(void * p);
    explicit hkpSymmetricAgentFlipBodyCollector(hkpCdBodyPairCollector & collector);
#ifndef HK_HKPBVTREEAGENT_INTERNAL
    virtual ~hkpSymmetricAgentFlipBodyCollector();
#endif
    virtual void addCdBodyPair(const hkpCdBody & bodyA, const hkpCdBody & bodyB);

private:
    hkpCdBodyPairCollector & m_collector;
};

class hkpSymmetricAgentFlipCollector : public hkpCdPointCollector
{
public:
    static void operator delete(void * p);
    explicit hkpSymmetricAgentFlipCollector(hkpCdPointCollector & collector);
#ifndef HK_HKPBVTREEAGENT_INTERNAL
    virtual ~hkpSymmetricAgentFlipCollector();
#endif
    virtual void addCdPoint(const hkpCdPoint & point);
    virtual void add_phantom_callback_shape(const hkpCdBody & body);

private:
    hkpCdPointCollector & m_collector;
};

class hkpSymmetricAgentFlipCastCollector : public hkpCdPointCollector
{
public:
    static void operator delete(void * p);
    hkpSymmetricAgentFlipCastCollector(const hkVector4 & path, hkpCdPointCollector & collector);
#ifndef HK_HKPBVTREEAGENT_INTERNAL
    virtual ~hkpSymmetricAgentFlipCastCollector();
#endif
    virtual void addCdPoint(const hkpCdPoint & point);

private:
    hkVector4 m_path;
    hkpCdPointCollector & m_collector;
};

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

struct hkpProcessCdPoint
{
    hkContactPoint m_contact;
    hkPadSpu<unsigned int> m_contactPointId;
};

#ifdef HK_LIBRARY_BUILD
#include "havok/hkpdynamics/hkpCollisionListener.h"
#include "havok/hkpinternal/hkpGskCache.h"

class __declspec(align(16)) hkGskCache16 : public hkpGskCache
{
public:
    void set(hkGskCache16 const & other);
};

class __declspec(align(16)) hkContactPointPropertiesWithExtendedUserData16 : public hkpContactPointProperties
{
public:
    void set(hkContactPointPropertiesWithExtendedUserData16 const & other);
    unsigned int m_extendedUserData[7];
};

#endif

struct hkpProcessCollisionData
{
    explicit hkpProcessCollisionData(hkpConstraintOwner * owner);
    int getNumContactPoints() const;
    hkpProcessCdPoint * getFirstContactPoint();
    hkpProcessCdPoint * getEnd();
    hkBool isEmpty() const;
    hkBool hasToi() const;
    struct ToiInfo
    {
        ToiInfo();
        void flip();

        hkContactPoint m_contactPoint;
        hkPadSpu<float> m_time;
#ifdef HK_LIBRARY_BUILD
        hkPadSpu<float> m_separatingVelocity;
        hkGskCache16 m_gskCache;
        hkContactPointPropertiesWithExtendedUserData16 m_properties;
#endif
    };

    hkPadSpu<hkpProcessCdPoint *> m_firstFreeContactPoint;
    hkPadSpu<hkpConstraintOwner *> m_constraintOwner;
    hkpProcessCdPoint m_contactPoints[256];
    ToiInfo m_toi;
};

struct hkpProcessCollisionOutput : public hkpProcessCollisionData
{
    explicit hkpProcessCollisionOutput(hkpConstraintOwner * owner);
    void reset();
    struct PotentialInfo;
    hkPadSpu<PotentialInfo *> m_potentialContacts;
    hkpProcessCdPoint * reserveContactPoints(int count);
    void commitContactPoints(int count);
    void abortContactPoints(int count);
};

struct hkpProcessCollisionOutput::PotentialInfo
{
    struct ContactRef
    {
        hkpProcessCdPoint * m_contactPoint;
        hkpAgentEntry * m_agentEntry;
        void * m_agentData;
    };

    ContactRef * m_firstFreePotentialContact;
    hkpProcessCdPoint ** m_firstFreeRepresentativeContact;
    hkpProcessCdPoint * m_representativeContacts[256];
    ContactRef m_potentialContacts[256];
    void reset();
};

template<class Agent>
class hkpSymmetricAgentLinearCast
    : public Agent
{
public:
    explicit hkpSymmetricAgentLinearCast(hkpContactMgr * manager) : Agent(manager)
    {
    }

    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);

    hkpSymmetricAgentLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
        : Agent(bodyB, bodyA, input, mgr)
    {
    }

    virtual void getPenetrations(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
    {
        hkpSymmetricAgentFlipBodyCollector flipped(collector);
        Agent::getPenetrations(bodyB, bodyA, input, flipped);
    }

    virtual void getClosestPoints(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
    {
        hkpSymmetricAgentFlipCollector flipped(collector);
        Agent::getClosestPoints(bodyB, bodyA, input, flipped);
    }

    virtual void processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
    {
        hkpProcessCdPoint * point = output.m_firstFreeContactPoint;
        float oldTime = output.m_toi.m_time;
        Agent::processCollision(bodyB, bodyA, input, output);
        for (; point < output.m_firstFreeContactPoint; ++point)
        {
            point->m_contact.setFlipped(point->m_contact);
        }
        if (oldTime != output.m_toi.m_time)
        {
            output.m_toi.flip();
        }
    }

    virtual void updateShapeCollectionFilter(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & owner)
    {
        Agent::updateShapeCollectionFilter(bodyB, bodyA, input, owner);
    }
};

template<typename Agent>
class hkpSymmetricAgent : public hkpSymmetricAgentLinearCast<Agent>
{
public:
    explicit hkpSymmetricAgent(hkpContactMgr * manager)
        : hkpSymmetricAgentLinearCast<Agent>(manager)
    {
    }

    hkpSymmetricAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
        : hkpSymmetricAgentLinearCast<Agent>(bodyA, bodyB, input, mgr)
    {
    }

    virtual void linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
    {
        hkpLinearCastCollisionInput flippedInput = input;
        flippedInput.m_path.setNeg4(input.m_path);
        hkpSymmetricAgentFlipCastCollector flipped(input.m_path, collector);
        if (startCollector)
        {
            hkpSymmetricAgentFlipCastCollector start(input.m_path, *startCollector);
            Agent::linearCast(bodyB, bodyA, flippedInput, flipped, &start);
        }
        else
        {
            Agent::linearCast(bodyB, bodyA, flippedInput, flipped, HK_NULL);
        }
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSYMMETRICAGENTLINEARCAST_H__

