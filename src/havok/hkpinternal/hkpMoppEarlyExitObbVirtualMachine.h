#pragma once
#ifndef __HKPMOPPEARLYEXITOBBVIRTUALMACHINE_H__
#define __HKPMOPPEARLYEXITOBBVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMathTypes.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMoppEarlyExitObbVirtualMachineQuery
{
    int m_max[4];
    int m_min[4];
    int m_center[3];
    int m_radius;
    int m_offset[3];
    unsigned int m_primitiveOffset;
    int m_shift;
    unsigned int m_properties[1];
};

class hkpMoppEarlyExitObbVirtualMachine : public hkpMoppVirtualMachine
{
public:
    hkBool queryObb(const hkpMoppCode * code, const hkTransform & transform,
        const hkVector4 & halfExtents, const float & tolerance);

protected:
    void queryOBBOnTree(const hkpMoppEarlyExitObbVirtualMachineQuery * query, const unsigned char * code);
    void generateQueryFromNode(const hkVector4 & halfExtents, const hkTransform & transform,
        const float & tolerance, hkpMoppEarlyExitObbVirtualMachineQuery & query);
    void addHit(unsigned int primitiveId, const unsigned int properties[]);

    __declspec(align(16)) int m_max[4];
    int m_min[4];
    int m_center[3];
    int m_radius;
    hkBool m_hit;
    const hkpMoppCode * m_code;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPEARLYEXITOBBVIRTUALMACHINE_H__

