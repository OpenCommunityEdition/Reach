#pragma once
#ifndef __HKPMOPPRAYVIRTUALMACHINE_H__
#define __HKPMOPPRAYVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMoppRayVirtualMachineQuery
{
    int m_from[3];
    int m_radius;
    int m_to[4];
    int m_offset[3];
    int m_shift;
    unsigned int m_primitiveOffset;
    unsigned int m_properties[1];
};

class hkpMoppRayVirtualMachine : public hkpMoppVirtualMachine
{
public:
    void queryRay(const hkpMoppCode * code, const hkVector4 & from, const hkVector4 & to, float radius,
        hkArray<hkpMoppPrimitiveInfo> * primitives);

protected:
    void queryRayOnTree(const hkpMoppRayVirtualMachineQuery * query, const unsigned char * code);
    __declspec(align(16)) int m_from[3];
    int m_radius;
    int m_to[4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPRAYVIRTUALMACHINE_H__

