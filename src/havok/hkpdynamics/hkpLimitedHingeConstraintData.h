#pragma once
#ifndef __HKPLIMITEDHINGECONSTRAINTDATA_H__
#define __HKPLIMITEDHINGECONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    hkpLimitedHingeConstraintData();
    void setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & pivot, hkVector4 const & axis);
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & axisA, hkVector4 const & axisB, hkVector4 const & perpA, hkVector4 const & perpB);
    struct Runtime
    {
        struct SolverResult
        {
            float m_impulse;
            float m_internalSolverData;
        };

        SolverResult m_solverResults[8];
        hkBool m_initialized;
        float m_previousTargetAngle;
        float m_lastAngle;
        float m_revolutions;
    };

    static Runtime * getRuntime(void * runtime);
    void setMotor(hkpConstraintMotor * motor);
    void setMotorActive(hkpConstraintInstance * instance, hkBool active);
    hkpConstraintMotor * getMotor() const;
    float getMaxAngularLimit() const;
    float getMinAngularLimit() const;
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    struct Atoms
    {
        Atoms();
        hkpConstraintAtom const * getAtoms() const;
        int getSizeOfAllAtoms() const;

        enum Axis
        {
            AXIS_AXLE,
            AXIS_PERP_TO_AXLE_1,
            AXIS_PERP_TO_AXLE_2
        };

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpLimitedHingeConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpLimitedHingeConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/LimitedHinge/hkpLimitedHingeConstraintData.h", 173))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_transforms(flag),
              m_angMotor(flag),
              m_angFriction(flag),
              m_angLimit(flag),
              m_2dAng(flag),
              m_ballSocket(flag)
        {
        }

        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpAngMotorConstraintAtom m_angMotor;
        hkpAngFrictionConstraintAtom m_angFriction;
        hkpAngLimitConstraintAtom m_angLimit;
        hkp2dAngConstraintAtom m_2dAng;
        hkpBallSocketConstraintAtom m_ballSocket;
    };

    static hkClass const & staticClass();

    explicit hkpLimitedHingeConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
    }

    virtual ~hkpLimitedHingeConstraintData();

    virtual void setMaxLinearImpulse(float impulse);
    virtual float getMaxLinearImpulse() const;
    virtual void setBodyToNotify(int body);
    virtual unsigned char getNotifiedBodyIndex() const;

    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLIMITEDHINGECONSTRAINTDATA_H__

