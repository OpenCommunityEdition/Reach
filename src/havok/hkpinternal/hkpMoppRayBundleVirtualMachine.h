#pragma once
#ifndef __HKPMOPPRAYBUNDLEVIRTUALMACHINE_H__
#define __HKPMOPPRAYBUNDLEVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShapeContainer;
struct hkpShapeRayBundleCastInput;

struct hkpShapeRayBundleCastOutput
{
    inline void reset();

    hkpShapeRayCastOutput m_outputs[4];
};

inline void hkpShapeRayBundleCastOutput::reset()
{
    m_outputs[0].reset();
    m_outputs[1].reset();
    m_outputs[2].reset();
    m_outputs[3].reset();
}

class hkpMoppRayBundleVirtualMachine : public hkpMoppVirtualMachine
{
public:
    struct QueryInt;
    struct QueryBundle;

    hkpMoppRayBundleVirtualMachine();
    ~hkpMoppRayBundleVirtualMachine();

    hkVector4Comparison queryRayBundle(hkpShapeContainer const * container, hkpMoppCode const * code, hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask);

protected:
    void queryRayOnTree(QueryInt const * query, unsigned char const * code, QueryBundle * queryBundle, int chunkOffset);
    void addHit(unsigned int primitiveId, unsigned int const properties[], QueryBundle * queryBundle);
    void queryRayBundleSub(hkpMoppCode const * code, hkpShapeRayBundleCastInput const & input, hkVector4Comparison const & mask);

    __declspec(align(16)) hkpMoppCode const * m_mopp;
    hkVector4 m_invScale;
    hkpShapeRayBundleCastInput const * m_input;
    hkVector4 m_to[3];
    hkVector4 m_from[3];
    hkVector4Comparison m_hitMask;
    hkVector4 m_earlyOutHitFraction;
    hkpShapeRayBundleCastOutput * m_rayResultPtr;
    hkpRayHitCollector * m_collector;
    hkpCdBody const * m_parent;
    hkpShapeContainer const * m_shapeContainer;
    int m_chunkMask;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPRAYBUNDLEVIRTUALMACHINE_H__

