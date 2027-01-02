#pragma once
#ifndef __HKPMOPPFINDALLVIRTUALMACHINE_H__
#define __HKPMOPPFINDALLVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok\hkpinternal\hkpMoppMachine.h"

/* ---------- constants */

/* ---------- definitions */

class __declspec(align(16)) hkpMoppFindAllVirtualMachine : public hkpMoppVirtualMachine
{
public:
    struct hkpMoppFindAllVirtualMachineQuery
    {
        unsigned int m_primitiveOffset;
        // The compiler emits only property zero for this single-property format.
        unsigned int m_properties[1];
    };

    void queryOnTree(const hkpMoppFindAllVirtualMachineQuery * query, const unsigned char * code);
    void queryOnTreeRight(const hkpMoppFindAllVirtualMachineQuery * query, const unsigned char * code);
    void queryOnTreeLeft(const hkpMoppFindAllVirtualMachineQuery * query, const unsigned char * code);
    void queryAll(const class hkpMoppCode * code, hkArray<hkpMoppPrimitiveInfo> * primitives);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPFINDALLVIRTUALMACHINE_H__

