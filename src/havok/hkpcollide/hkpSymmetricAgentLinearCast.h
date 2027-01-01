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
    explicit hkpSymmetricAgentFlipBodyCollector(hkpCdBodyPairCollector & collector);
    virtual ~hkpSymmetricAgentFlipBodyCollector();
    virtual void addCdBodyPair(const hkpCdBody & bodyA, const hkpCdBody & bodyB);

private:
    hkpCdBodyPairCollector & m_collector;
};

class hkpSymmetricAgentFlipCollector : public hkpCdPointCollector
{
public:
    explicit hkpSymmetricAgentFlipCollector(hkpCdPointCollector & collector);
    virtual ~hkpSymmetricAgentFlipCollector();
    virtual void addCdPoint(const hkpCdPoint & point);
    virtual void add_phantom_callback_shape(const hkpCdBody & body);

private:
    hkpCdPointCollector & m_collector;
};

class hkpSymmetricAgentFlipCastCollector : public hkpCdPointCollector
{
public:
    hkpSymmetricAgentFlipCastCollector(const hkVector4 & path, hkpCdPointCollector & collector);
    virtual ~hkpSymmetricAgentFlipCastCollector();
    virtual void addCdPoint(const hkpCdPoint & point);

private:
    hkVector4 m_path;
    hkpCdPointCollector & m_collector;
};

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

struct hkpProcessCdPoint
{
    hkContactPoint m_contact;
    unsigned short m_contactPointId;
};

struct hkpProcessCollisionData
{
    struct ToiInfo
    {
        void flip();

        hkContactPoint m_contactPoint;
        hkPadSpu<float> m_time;
    };

    hkPadSpu<hkpProcessCdPoint *> m_firstFreeContactPoint;
    hkPadSpu<hkpConstraintOwner *> m_constraintOwner;
    hkpProcessCdPoint m_contactPoints[256];
    ToiInfo m_toi;
};

struct hkpProcessCollisionOutput : public hkpProcessCollisionData
{
    struct PotentialInfo;
};

template<class Agent>
class hkpSymmetricAgentLinearCast
    : public Agent
{
public:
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

