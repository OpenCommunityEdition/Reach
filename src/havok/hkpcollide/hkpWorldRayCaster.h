#pragma once
#ifndef __HKPWORLDRAYCASTER_H__
#define __HKPWORLDRAYCASTER_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

/* ---------- constants */

/* ---------- definitions */

class hkpRayHitCollector;
struct hkpWorldRayCastInput;

#ifndef __HKPCASTRAYINPUT_DEFINED__
#define __HKPCASTRAYINPUT_DEFINED__
struct hkpBroadPhase::hkpCastRayInput
{
    hkpCastRayInput()
        : m_numCasts(1),
          m_toStriding(sizeof(hkVector4)),
          m_aabbCacheInfo(HK_NULL)
    {
    }

    hkVector4 m_from;
    int m_numCasts;
    hkVector4 const * m_toBase;
    int m_toStriding;
    char const * m_aabbCacheInfo;
};
#endif

#ifndef __HKPBROADPHASECASTCOLLECTOR_DEFINED__
#define __HKPBROADPHASECASTCOLLECTOR_DEFINED__
class hkpBroadPhaseCastCollector
{
public:
    hkpBroadPhaseCastCollector() {}
    virtual ~hkpBroadPhaseCastCollector() {}

protected:
    virtual float addBroadPhaseHandle(hkpBroadPhaseHandle const * broadPhaseHandle, int castIndex) = 0;
};
#endif

class hkpWorldRayCaster : public hkpBroadPhaseCastCollector
{
public:
    hkpWorldRayCaster() {}
    virtual ~hkpWorldRayCaster() {}

    void castRay(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const & input,
        hkpCollisionFilter const * filter, char const * aabbCacheInfo, hkpRayHitCollector & collector);
    void castRayGroup(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const * inputArray,
        int numRays, hkpCollisionFilter const * filter, hkpRayHitCollector * collectorBase, int collectorStriding);
    void castRaysFromSinglePoint(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const * inputArray,
        int numRays, hkpCollisionFilter const * filter, char const * aabbCacheInfo,
        hkpRayHitCollector * collectorBase, int collectorStriding);

protected:
    virtual float addBroadPhaseHandle(hkpBroadPhaseHandle const * broadPhaseHandle, int castIndex);

    hkpWorldRayCastInput const * m_input;
    hkpRayCollidableFilter const * m_filter;
    hkpRayHitCollector * m_collector;
    int m_collectorStriding;
    hkpShapeRayCastInput m_shapeInput;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDRAYCASTER_H__

