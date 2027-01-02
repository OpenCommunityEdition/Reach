#pragma once
#ifndef __HKPRAGDOLLLIMITSDATA_H__
#define __HKPRAGDOLLLIMITSDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"

class hkpRagdollLimitsData : public hkpConstraintData
{
public:
    hkpRagdollLimitsData();
    void setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & twistAxisW, hkVector4 const & planeAxisW);
    void setInBodySpace(hkVector4 const & planeAxisA, hkVector4 const & planeAxisB, hkVector4 const & twistAxisA, hkVector4 const & twistAxisB);
    void getConstraintFrameA(hkMatrix3 & frame) const;
    void getConstraintFrameB(hkMatrix3 & frame) const;
    float getConeAngularLimit() const;

    struct Runtime
    {
        hkpSolverResults m_solverResults[3];
        float m_coneAngleOffset;
    };

    struct Atoms
    {
        enum Axis
        {
            AXIS_TWIST,
            AXIS_PLANES,
            AXIS_CROSS_PRODUCT
        };

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpRagdollLimitsData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpRagdollLimitsData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Chain/RagdollLimits/hkpRagdollLimitsData.h", 146))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        Atoms() {}
        hkpConstraintAtom const * getAtoms() const { return &m_rotations; }
        int getSizeOfAllAtoms() const { return hkGetByteOffsetInt(this, &m_planesLimit + 1); }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_rotations(flag),
              m_twistLimit(flag),
              m_coneLimit(flag),
              m_planesLimit(flag)
        {
        }

        hkpSetLocalRotationsConstraintAtom m_rotations;
        hkpTwistLimitConstraintAtom m_twistLimit;
        hkpConeLimitConstraintAtom m_coneLimit;
        hkpConeLimitConstraintAtom m_planesLimit;
    };

    static hkClass const & staticClass();

    explicit hkpRagdollLimitsData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
        if (flag.m_finishing && getConeLimitStabilization())
        {
            setConeLimitStabilization(true);
        }
    }


    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(ConstraintInfo & info) const;

    void setConeLimitStabilization(hkBool enabled);
    hkBool getConeLimitStabilization() const
    {
        return 0 != m_atoms.m_coneLimit.m_memOffsetToAngleOffset;
    }
    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAGDOLLLIMITSDATA_H__

