#pragma once
#ifndef __HKPMOPPAABBCASTVIRTUALMACHINE_H__
#define __HKPMOPPAABBCASTVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShapeType.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCdBody;
class hkpCdPointCollector;
class hkpMoppCode;
struct hkpCollisionInput;

class hkpMoppAabbCastVirtualMachine : public hkpMoppVirtualMachine
{
public:
    struct hkpAabbCastInput
    {
        hkVector4 m_from;
        hkVector4 m_to;
        hkVector4 m_halfExtents;
        const hkpCollisionInput * m_collisionInput;
        const hkpCdBody * m_bodyA;
        const hkpCdBody * m_bodyB;
    };

    hkpMoppAabbCastVirtualMachine() {}
    ~hkpMoppAabbCastVirtualMachine() {}

    void aabbCast(const hkpAabbCastInput & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);

protected:
    __declspec(align(16)) const hkpMoppCode * m_code;
    float m_scale;
    hkpShapeType m_shapeType;
    float m_earlyOutDistance;
    float m_startEarlyOutDistance;
    hkpCdPointCollector * m_collector;
    hkpCdPointCollector * m_startCollector;
    const hkpAabbCastInput * m_input;
    int m_useChunks;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPAABBCASTVIRTUALMACHINE_H__

