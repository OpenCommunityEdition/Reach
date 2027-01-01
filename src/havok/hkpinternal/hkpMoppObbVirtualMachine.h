#pragma once
#ifndef __HKPMOPPOBBVIRTUALMACHINE_H__
#define __HKPMOPPOBBVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMathTypes.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMoppObbVirtualMachineQuery
{
    __declspec(align(16)) int m_max[3];
    __declspec(align(16)) int m_min[3];
    __declspec(align(16)) int m_offset[3];
    unsigned int m_primitiveOffset;
    int m_shift;
    unsigned int m_properties[1];
};

class hkpMoppObbVirtualMachine : public hkpMoppVirtualMachine
{
public:

    hkpMoppObbVirtualMachine();
    ~hkpMoppObbVirtualMachine();
    void queryObb(const hkpMoppCode * code, const hkTransform & transform,
        const hkVector4 & halfExtents, float tolerance, hkArray<hkpMoppPrimitiveInfo> * primitives);
    void queryAabb(const hkpMoppCode * code, const hkAabb & aabb, hkArray<hkpMoppPrimitiveInfo> * primitives);

protected:
    void queryAabbOnTree(const hkpMoppObbVirtualMachineQuery * query, const unsigned char * code, int chunkOffset);
    void generateQueryFromNode(const hkVector4 & halfExtents, const hkTransform & transform,
        float tolerance, hkpMoppObbVirtualMachineQuery & query);
    void generateQueryFromAabb(const hkVector4 & aabbMin, const hkVector4 & aabbMax,
        hkpMoppObbVirtualMachineQuery & query);

    __declspec(align(16)) int m_max[3];
    __declspec(align(16)) int m_min[3];
    __declspec(align(16)) hkPadSpu<const hkpMoppCode *> m_code;
    hkPadSpu<int> m_chunkMask;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPOBBVIRTUALMACHINE_H__

