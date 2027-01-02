#pragma once
#ifndef __HKPMOPPMACHINE_H__
#define __HKPMOPPMACHINE_H__

/* ---------- headers */

#include "havok\hkbase\hkArrayInline.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppPrimitiveInfo;

class hkpMoppPrimitiveInfo
{
public:
    unsigned int m_primitiveId;
};

class hkpMoppVirtualMachine
{
public:
    hkpMoppVirtualMachine();
    ~hkpMoppVirtualMachine();
    int getNumHits() const;

protected:

    static int read24(unsigned char const * code);
    static int toIntMin(float value);
    static int toIntMax(float value);
    void initQuery(hkArray<hkpMoppPrimitiveInfo> * primitives);
    void addHit(unsigned int primitiveId, const unsigned int properties[]);
    hkArray<hkpMoppPrimitiveInfo> * m_primitives;
};

/* ---------- prototypes */

extern "C" void hkMoppModifyVirtualMachine_queryAabb(const class hkpMoppCode * code, const class hkAabb & bounds, class hkpMoppModifier * modifier);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPMACHINE_H__

