#pragma once
#ifndef __HKPPRISMATICCONSTRAINTDATA_H__
#define __HKPPRISMATICCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    hkpPrismaticConstraintData();
    void setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & pivot, hkVector4 const & axis);
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & axisA, hkVector4 const & axisB, hkVector4 const & perpA, hkVector4 const & perpB);
    void setMotor(hkpConstraintMotor * motor);
    void setMotorActive(hkpConstraintInstance * instance, hkBool active);
    float getMaxLinearLimit() const;
    float getMinLinearLimit() const;

    struct Runtime
    {
        struct SolverResult
        {
            float m_impulse;
            float m_internalSolverData;
        };

        SolverResult m_solverResults[8];
        hkBool m_initialized;
        float m_previousTargetPosition;
    };

    static Runtime * getRuntime(void * runtime) { return static_cast<Runtime *>(runtime); }

    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct Atoms
    {
        enum Axis
        {
            AXIS_SHAFT,
            AXIS_PERP_TO_SHAFT
        };

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpPrismaticConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpPrismaticConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/Prismatic/hkpPrismaticConstraintData.h", 124))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        Atoms() {}
        hkpConstraintAtom const * getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return hkGetByteOffsetInt(this, &m_linLimit + 1); }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_transforms(flag),
              m_motor(flag),
              m_friction(flag),
              m_ang(flag),
              m_lin0(flag),
              m_lin1(flag),
              m_linLimit(flag)
        {
        }

        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinMotorConstraintAtom m_motor;
        hkpLinFrictionConstraintAtom m_friction;
        hkpAngConstraintAtom m_ang;
        hkpLinConstraintAtom m_lin0;
        hkpLinConstraintAtom m_lin1;
        hkpLinLimitConstraintAtom m_linLimit;
    };

    static hkClass const & staticClass();

    explicit hkpPrismaticConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }

    virtual ~hkpPrismaticConstraintData();

    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPRISMATICCONSTRAINTDATA_H__

