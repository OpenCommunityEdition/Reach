#pragma once
#ifndef __HKPGENERICCONSTRAINTSCHEME_H__
#define __HKPGENERICCONSTRAINTSCHEME_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkVector4.h"

class hkpConstraintModifier;
class hkpConstraintMotor;

class hkpGenericConstraintDataScheme
{
public:
    struct ConstraintInfo
    {
        int m_maxSizeOfSchema;
        int m_sizeOfSchemas;
        int m_numSolverResults;
        int m_numSolverElemTemps;
    };

    explicit hkpGenericConstraintDataScheme(hkFinishLoadedObjectFlag flag);

    ConstraintInfo m_info;
    hkArray<hkVector4> m_data;
    hkArray<int> m_commands;
    hkArray<hkpConstraintModifier *> m_modifiers;
    hkArray<hkpConstraintMotor *> m_motors;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGENERICCONSTRAINTSCHEME_H__

