#pragma once
#ifndef __HKPSTIFFSPRINGCONSTRAINTDATA_H__
#define __HKPSTIFFSPRINGCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    float getSpringLength() const;
    hkpStiffSpringConstraintData();
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, float restLength);

    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct Atoms
    {
        Atoms();
        hkpConstraintAtom const * getAtoms() const;
        int getSizeOfAllAtoms() const;

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpStiffSpringConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpStiffSpringConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/StiffSpring/hkpStiffSpringConstraintData.h", 74))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_pivots(flag),
              m_spring(flag)
        {
        }

        hkpSetLocalTranslationsConstraintAtom m_pivots;
        hkpStiffSpringConstraintAtom m_spring;
    };

    static hkClass const & staticClass();

    explicit hkpStiffSpringConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }


    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSTIFFSPRINGCONSTRAINTDATA_H__

