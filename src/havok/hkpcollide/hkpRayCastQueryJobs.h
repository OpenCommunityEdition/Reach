#pragma once
#ifndef __HKPRAYCASTQUERYJOBS_H__
#define __HKPRAYCASTQUERYJOBS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollisionFilter.h"

struct hkpWorldRayCastOutput;

struct hkpShapeRayCastCommand
{
    hkpShapeRayCastInput m_rayInput;
    hkpCollisionFilter::hkpFilterType m_filterType;
    int m_filterSize;
    hkpCollidable const * const * m_collidables;
    int m_numCollidables;
    hkpWorldRayCastOutput * m_results;
    int m_resultsCapacity;
    int m_numResultsOut;
    hkBool m_useCollector;
};

class hkpShapeRayCastJob
{
public:
    void setRunsOnSpuOrPpu();
};

class hkpWorldRayCastJob
{
public:
    void setRunsOnSpuOrPpu();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAYCASTQUERYJOBS_H__

