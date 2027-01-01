#pragma once
#ifndef __HKPSIMPLEWORLDRAYCASTER_H__
#define __HKPSIMPLEWORLDRAYCASTER_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpWorldRayCastOutput;

class hkpBroadPhaseCastCollector
{
public:
    hkpBroadPhaseCastCollector();
    virtual ~hkpBroadPhaseCastCollector();
    virtual float addBroadPhaseHandle(hkpBroadPhaseHandle const * broadPhaseHandle, int castIndex) = 0;
};

struct hkpBroadPhase::hkpCastRayInput
{
    hkpCastRayInput();

    hkVector4 m_from;
    int m_numCasts;
    hkVector4 const * m_toBase;
    int m_toStriding;
    char const * m_aabbCacheInfo;
};

class hkpSimpleWorldRayCaster : public hkpBroadPhaseCastCollector
{
public:
    hkpSimpleWorldRayCaster();
    virtual ~hkpSimpleWorldRayCaster();

    void castRay(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpWorldRayCastOutput & output);
    void castRay(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, char const * aabbCacheInfo, hkpWorldRayCastOutput & output);
    void castRayGroup(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const * inputArray, int numRays, hkpCollisionFilter const * filter, hkpWorldRayCastOutput * outputs);
    void castRaysFromSinglePoint(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const * inputArray, int numRays, hkpCollisionFilter const * filter, char const * aabbCacheInfo, hkpWorldRayCastOutput * outputs);

protected:
    virtual float addBroadPhaseHandle(hkpBroadPhaseHandle const * broadPhaseHandle, int castIndex);

    hkpWorldRayCastInput const * m_input;
    hkpRayCollidableFilter const * m_filter;
    hkpWorldRayCastOutput * m_result;
    hkpShapeRayCastInput m_shapeInput;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLEWORLDRAYCASTER_H__

