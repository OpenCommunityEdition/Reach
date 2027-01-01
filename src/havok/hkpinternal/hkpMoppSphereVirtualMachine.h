#pragma once
#ifndef __HKPMOPPSPHEREVIRTUALMACHINE_H__
#define __HKPMOPPSPHEREVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkbase/hkSphereClass.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppSphereVirtualMachine : public hkpMoppVirtualMachine
{
public:
    void querySphere(const hkpMoppCode * code, const hkSphere & sphere, hkArray<hkpMoppPrimitiveInfo> * primitives);

protected:
    struct hkpMoppSphereVirtualMachineQuery
    {
        int m_center[3];
        int m_radius;
        int m_offset[3];
        unsigned int m_primitiveOffset;
        int m_shift;
        unsigned int m_properties[1];
    };

    void querySphereOnTree(const hkpMoppSphereVirtualMachineQuery * query, const unsigned char * code);
    __declspec(align(16)) int m_center[3];
    int m_radius;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPSPHEREVIRTUALMACHINE_H__

