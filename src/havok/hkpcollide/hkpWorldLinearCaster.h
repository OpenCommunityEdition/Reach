#pragma once
#ifndef __HKPWORLDLINEARCASTER_H__
#define __HKPWORLDLINEARCASTER_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCdPointCollector;
class hkpCollidable;
class hkpCollidableCollidableFilter;
struct hkpLinearCastInput;

struct hkpBroadPhase::hkpCastAabbInput
{
    hkpCastAabbInput() : m_aabbCacheInfo(0) {}

    hkVector4 m_from;
    hkVector4 m_to;
    hkVector4 m_halfExtents;
    char * m_aabbCacheInfo;
};

#ifndef __HKPBROADPHASECASTCOLLECTOR_DEFINED__
#define __HKPBROADPHASECASTCOLLECTOR_DEFINED__
class hkpBroadPhaseCastCollector
{
public:
    hkpBroadPhaseCastCollector() {}
    virtual ~hkpBroadPhaseCastCollector() {}

protected:
    virtual float addBroadPhaseHandle(hkpBroadPhaseHandle const * broadphaseHandle, int castIndex) = 0;
};
#endif

class hkpWorldLinearCaster : public hkpBroadPhaseCastCollector
{
public:
    virtual ~hkpWorldLinearCaster() {}

    void linearCast(hkpBroadPhase const & broadphase, hkpCollidable const * collA,
        hkpLinearCastInput const & input, hkpCollidableCollidableFilter const * filter,
        hkpCollisionInput const & collisionInput, hkpCollisionAgentConfig * config,
        char * aabbCacheInfo, hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector);

protected:
    virtual float addBroadPhaseHandle(hkpBroadPhaseHandle const * broadphaseHandle, int castIndex);

    hkpLinearCastInput const * m_input;
    hkpCollidableCollidableFilter const * m_filter;
    hkpCdPointCollector * m_castCollector;
    hkpCdPointCollector * m_startCollector;
    hkpCollidable const * m_collidable;
    hkpShapeType m_type;
    hkpLinearCastCollisionInput m_castInput;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDLINEARCASTER_H__


