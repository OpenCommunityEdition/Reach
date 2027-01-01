#pragma once
#ifndef __HKPMOPPKDOPGEOMETRIESVIRTUALMACHINE_H__
#define __HKPMOPPKDOPGEOMETRIESVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkpinternal/hkp26Dop.h"
#include "havok/hkbase/hkMath.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMoppInfo
{
    hkp26Dop m_dop;
    unsigned int m_primitiveId;
    signed char m_depth;
    hkBool m_isTerminal;
};

struct hkpMoppKDopQuery
{
    hkpMoppKDopQuery();

    hkBool m_found;
    int m_maxDepth;
    hkBool m_filter;
    unsigned int m_primitiveId;
};

class hkpMoppKDopGeometriesVirtualMachine : public hkpMoppVirtualMachine
{
public:
    hkpMoppKDopGeometriesVirtualMachine();
    ~hkpMoppKDopGeometriesVirtualMachine();
    void queryMopp(const hkpMoppCode * code, const hkpMoppKDopQuery & query, hkpMoppInfo * output);

protected:
    struct hkpMoppKDopGeometriesVirtualMachineQuery
    {
        int m_offset[3];
        int m_shift;
        unsigned int m_primitiveOffset;
        unsigned int m_properties[1];
    };

    void addHit(unsigned int primitiveId, const unsigned int properties[]);
    void pushKDop(hkBool terminal, unsigned int primitiveId);
    void popKDop();
    void queryMoppKDopGeometriesRecurse(
        const hkpMoppKDopGeometriesVirtualMachineQuery * query, const unsigned char * code);

    __declspec(align(16)) float m_inverseScale;
    hkVector4 m_offset;
    unsigned int m_primitiveId;
    hkArray<unsigned int> m_visited;
    hkpMoppInfo * m_output;
    hkp26Dop m_kdop;
    int m_depth;
    hkpMoppKDopQuery m_query;
    hkBool m_done;
    hkBool m_flag193;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPKDOPGEOMETRIESVIRTUALMACHINE_H__

