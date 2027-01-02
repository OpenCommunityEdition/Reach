#pragma once
#ifndef __HKPCPUKDTREERAYCASTJOB_H__
#define __HKPCPUKDTREERAYCASTJOB_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

class hkVector4Comparison;
class hkpCollisionFilter;
class hkpRayShapeCollectionFilter;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;

class hkKdTreeBundleCastCollector
{
public:
    hkKdTreeBundleCastCollector();
    virtual ~hkKdTreeBundleCastCollector();
    virtual void addMidPhaseHit(unsigned long primId, hkVector4Comparison const & mask) = 0;
    virtual void getHitFractions(hkVector4 & hitFractions) const = 0;
};

struct hkpShapeRayBundleCastInput
{
    hkpShapeRayBundleCastInput();

    hkVector4 m_from[3];
    hkVector4 m_to[3];
    hkUint32 m_filterInfo;
    hkpRayShapeCollectionFilter const * m_rayShapeCollectionFilter;
};

struct hkpShapeRayBundleCastOutput
{
    hkpShapeRayBundleCastOutput();
    void reset();

    hkpShapeRayCastOutput m_outputs[4];
};

struct hkKdTreeRayCastBundleCommand
{
    hkpWorldRayCastInput m_rayInput[4];
    hkBool m_stopAfterFirstHit;
    hkpWorldRayCastOutput * m_results;
    __declspec(align(16)) int m_numResultsOut[4];
};

class hkKdTreeCpuBroadphaseBundleCastCollector : public hkKdTreeBundleCastCollector
{
public:
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkKdTreeCpuBroadphaseBundleCastCollector));
        }
    }

    hkKdTreeCpuBroadphaseBundleCastCollector();

    virtual void addMidPhaseHit(unsigned long primId, hkVector4Comparison const & mask);
    virtual void getHitFractions(hkVector4 & hitFractions) const;

    hkpCollisionFilter const * m_filter;
    hkpWorldRayCastInput const * m_originalInput;
    hkKdTreeRayCastBundleCommand * m_command;
    hkpShapeRayBundleCastInput m_workInput;
    int m_numHits[4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUKDTREERAYCASTJOB_H__

