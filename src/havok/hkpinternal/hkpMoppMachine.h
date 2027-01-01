#pragma once
#ifndef __HKPMOPPMACHINE_H__
#define __HKPMOPPMACHINE_H__

/* ---------- headers */

#include "havok\hkbase\hkArrayInline.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppPrimitiveInfo;

class hkpMoppVirtualMachine
{
protected:
    void addHit(unsigned int primitiveId, const unsigned int properties[]);
    hkArray<hkpMoppPrimitiveInfo> * m_primitives;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPMACHINE_H__

