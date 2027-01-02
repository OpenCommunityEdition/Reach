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
    enum Command
    {
        e_end,
        e_setPivotA,
        e_setPivotB,
        e_setLinearDofA,
        e_setLinearDofB,
        e_setLinearDofWorld,
        e_constrainLinearDof,
        e_constrainAllLinearDof,
        e_setAngularBasisA,
        e_setAngularBasisB,
        e_setAngularBasisABodyFrame,
        e_setAngularBasisBBodyFrame,
        e_constrainToAngularDof,
        e_constrainAllAngularDof,
        e_setAngularMotor,
        e_setLinearMotor,
        e_setLinearLimit,
        e_setAngularLimit,
        e_setConeLimit,
        e_setTwistLimit,
        e_setAngularFriction,
        e_setLinearFriction,
        e_setStrength,
        e_restoreStrength,
        e_addConstraintModifierCallback,
        e_numCommands
    };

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

    hkpGenericConstraintDataScheme() {}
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


