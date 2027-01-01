#pragma once
#ifndef __HKPROTATIONALCONSTRAINTDATA_H__
#define __HKPROTATIONALCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"

class hkpRotationalConstraintData : public hkpConstraintData
{
public:
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct Atoms
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpRotationalConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpRotationalConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/rotational/hkpRotationalConstraintData.h", 63))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_rotations(flag),
              m_ang(flag)
        {
        }

        hkpSetLocalRotationsConstraintAtom m_rotations;
        hkpAngConstraintAtom m_ang;
    };

    static hkClass const & staticClass();

    explicit hkpRotationalConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }


    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPROTATIONALCONSTRAINTDATA_H__

