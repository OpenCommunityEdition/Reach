#pragma once
#ifndef __HKPHINGELIMITSDATA_H__
#define __HKPHINGELIMITSDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"

class hkpHingeLimitsData : public hkpConstraintData
{
public:
    hkpHingeLimitsData();
    void setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & axis);
    void setInBodySpace(hkVector4 const & axisA, hkVector4 const & axisB, hkVector4 const & perpA, hkVector4 const & perpB);

    struct Runtime
    {
        hkpSolverResults m_solverResults[3];
        float m_lastAngle;
    };

    float getMaxAngularLimit() const;
    float getMinAngularLimit() const;
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct Atoms
    {
        enum Axis
        {
            AXIS_AXLE,
            AXIS_PERP_TO_AXLE_1,
            AXIS_PERP_TO_AXLE_2
        };

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpHingeLimitsData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpHingeLimitsData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Chain/HingeLimits/hkpHingeLimitsData.h", 93))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        Atoms() {}
        hkpConstraintAtom const * getAtoms() const { return &m_rotations; }
        int getSizeOfAllAtoms() const { return hkGetByteOffsetInt(this, &m_2dAng + 1); }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_rotations(flag),
              m_angLimit(flag),
              m_2dAng(flag)
        {
        }

        hkpSetLocalRotationsConstraintAtom m_rotations;
        hkpAngLimitConstraintAtom m_angLimit;
        hkp2dAngConstraintAtom m_2dAng;
    };

    static hkClass const & staticClass();

    explicit hkpHingeLimitsData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }


    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPHINGELIMITSDATA_H__

