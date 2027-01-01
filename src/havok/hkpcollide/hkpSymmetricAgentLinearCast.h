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

template<class Agent>
class hkpSymmetricAgentLinearCast
{
public:
    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSYMMETRICAGENTLINEARCAST_H__

