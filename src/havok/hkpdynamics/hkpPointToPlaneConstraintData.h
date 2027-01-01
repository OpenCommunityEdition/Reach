#pragma once
#ifndef __HKPPOINTTOPLANECONSTRAINTDATA_H__
#define __HKPPOINTTOPLANECONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    hkpPointToPlaneConstraintData();
    void setInWorldSpace(hkTransform const & transformA, hkTransform const & transformB, hkVector4 const & pivot, hkVector4 const & normal);
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & normalB);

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
            if (n != sizeof(hkpPointToPlaneConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpPointToPlaneConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/PointToPlane/hkpPointToPlaneConstraintData.h", 66))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_transforms(flag), m_lin(flag)
        {
        }

        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinConstraintAtom m_lin;
    };

    static hkClass const & staticClass();

    explicit hkpPointToPlaneConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }

    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPOINTTOPLANECONSTRAINTDATA_H__

