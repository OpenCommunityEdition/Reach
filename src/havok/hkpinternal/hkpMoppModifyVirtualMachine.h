#pragma once
#ifndef __HKPMOPPMODIFYVIRTUALMACHINE_H__
#define __HKPMOPPMODIFYVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppObbVirtualMachine.h"

#include "havok/hkpcollide/hkpRemoveTerminalsMoppModifier.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppModifyVirtualMachine : public hkpMoppObbVirtualMachine
{
public:
    void queryAabb(const hkpMoppCode * code, const hkAabb & aabb, hkpMoppModifier * modifier);

protected:
    hkBool queryModicationPointsRecursive(const hkpMoppObbVirtualMachineQuery * query,
        const unsigned char * code, int chunkOffset);
    void addHit(unsigned int primitiveId, const unsigned int properties[], unsigned long key);

    hkBool m_remove;
    hkpMoppModifier * m_modifier;
    hkPadSpu<int> m_chunkIdMask;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPMODIFYVIRTUALMACHINE_H__

