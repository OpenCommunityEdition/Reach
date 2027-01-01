#pragma once
#ifndef __HKPGENERICCONSTRAINTSCHEME_H__
#define __HKPGENERICCONSTRAINTSCHEME_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintConstructionKit.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkVector4.h"

class hkpConstraintModifier;
class hkpConstraintMotor;

class hkpGenericConstraintDataScheme
{
public:
    struct ConstraintInfo
    {
        static hkClass const & staticClass();

        int m_maxSizeOfSchema;
        int m_sizeOfSchemas;
        int m_numSolverResults;
        int m_numSolverElemTemps;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpGenericConstraintDataScheme) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkpGenericConstraintDataScheme)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/ConstraintKit/hkpGenericConstraintScheme.h", 24))
        {
            __debugbreak();
        }
        return storage;
    }

    static void operator delete(void * object)
    {
        if (object)
        {
            hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(hkpGenericConstraintDataScheme));
        }
    }

    explicit hkpGenericConstraintDataScheme(hkFinishLoadedObjectFlag flag);

    // The serialized member and the solver use the same four counters.
    union
    {
    ConstraintInfo m_info;
        hkpConstraintInfo m_solverInfo;
    };
    hkArray<hkVector4> m_data;
    hkArray<int> m_commands;
    hkArray<hkpConstraintModifier *> m_modifiers;
    hkArray<hkpConstraintMotor *> m_motors;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGENERICCONSTRAINTSCHEME_H__

