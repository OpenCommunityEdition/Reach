#pragma once
#ifndef __HKPWHEELCONSTRAINTDATA_H__
#define __HKPWHEELCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    hkpWheelConstraintData();
    void setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & pivot, hkVector4 const & axleW, hkVector4 const & suspensionAxisW, hkVector4 const & steeringAxisW);
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & axleA, hkVector4 const & axleB, hkVector4 const & suspensionAxisB, hkVector4 const & steeringAxisB);
    void setSteeringAngle(float angle);

    struct Runtime
    {
        hkpSolverResults m_solverResults[6];
    };

    struct Atoms
    {
        Atoms()
        {
            for (hkUint8 * ptr = reinterpret_cast<hkUint8 *>(m_lin2.next());
                ptr < reinterpret_cast<hkUint8 *>(&m_steeringBase); *(ptr++) = 0)
            {
            }
        }

        hkpConstraintAtom const * getAtoms() const;
        int getSizeOfAllAtoms() const;

        enum Axis
        {
            AXIS_SUSPENSION = 0,
            AXIS_PERP_SUSPENSION = 1,
            AXIS_AXLE = 0,
            AXIS_STEERING = 1
        };

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpWheelConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpWheelConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/Wheel/hkpWheelConstraintData.h", 76))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_suspensionBase(flag),
              m_lin0Limit(flag),
              m_lin0Soft(flag),
              m_lin1(flag),
              m_lin2(flag),
              m_steeringBase(flag),
              m_2dAng(flag)
        {
        }

        hkpSetLocalTransformsConstraintAtom m_suspensionBase;
        hkpLinLimitConstraintAtom m_lin0Limit;
        hkpLinSoftConstraintAtom m_lin0Soft;
        hkpLinConstraintAtom m_lin1;
        hkpLinConstraintAtom m_lin2;
        hkpSetLocalRotationsConstraintAtom m_steeringBase;
        hkp2dAngConstraintAtom m_2dAng;
    };

    static hkClass const & staticClass();

    explicit hkpWheelConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }

    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(ConstraintInfo & info) const;

    Atoms m_atoms;
    float m_initialAxleInB[4];
    float m_initialSteeringAxisInB[4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWHEELCONSTRAINTDATA_H__

