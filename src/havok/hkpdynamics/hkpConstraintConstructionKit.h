#pragma once
#ifndef __HKPCONSTRAINTCONSTRUCTIONKIT_H__
#define __HKPCONSTRAINTCONSTRUCTIONKIT_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    void clear();
    void addHeader();
};

class hkpConstraintConstructionKit
{
public:
    static void computeConstraintInfo(hkArray<int> const & commands, hkpConstraintInfo & info);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTCONSTRUCTIONKIT_H__

