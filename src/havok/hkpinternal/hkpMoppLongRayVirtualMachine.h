#pragma once
#ifndef __HKPMOPPLONGRAYVIRTUALMACHINE_H__
#define __HKPMOPPLONGRAYVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShapeContainer;

class hkpMoppLongRayVirtualMachine : public hkpMoppVirtualMachine
{
public:
    struct QueryInt;
    struct QueryFloat;

    hkpMoppLongRayVirtualMachine();
    ~hkpMoppLongRayVirtualMachine();

    hkBool queryLongRay(hkpShapeContainer const * container, hkpMoppCode const * code, hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output);
    void queryLongRay(hkpShapeContainer const * container, hkpMoppCode const * code, hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector);

protected:
    void queryRayOnTree(QueryInt const * query, unsigned char const * code, QueryFloat * const queryFloat, int chunkOffset);
    void addHit(unsigned int primitiveId, unsigned int const properties[]);
    void queryLongRaySub(hkpMoppCode const * code, hkpShapeRayCastInput const & input);

    __declspec(align(16)) hkpMoppCode const * m_mopp;
    float m_invScale;
    hkpShapeRayCastInput m_input;
    hkBool m_hit;
    float m_earlyOutHitFraction;
    hkpShapeRayCastOutput * m_rayResultPtr;
    hkpRayHitCollector * m_collector;
    hkpCdBody const * m_parent;
    hkpShapeContainer const * m_shapeContainer;
    int m_chunkMask;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#ifdef HK_MOPPLONGRAYVM_INTERNAL
struct hkpMoppLongRayVirtualMachine::QueryInt
{
    hkVector4 m_offset;
    int m_shift;
    float m_scale;
    unsigned int m_primitiveOffset;
    unsigned int m_properties[1];
};

struct hkpMoppLongRayVirtualMachine::QueryFloat
{
    hkVector4 m_p[2];
};
#endif

#endif // __HKPMOPPLONGRAYVIRTUALMACHINE_H__

