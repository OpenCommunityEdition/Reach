#pragma once
#ifndef __HKPRAGDOLLCONSTRAINTDATA_H__
#define __HKPRAGDOLLCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkbase/hkError.h"

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const;

    enum MotorIndex
    {
        MOTOR_TWIST,
        MOTOR_PLANE,
        MOTOR_CONE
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
            if (n != sizeof(hkpRagdollConstraintData::Atoms))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpRagdollConstraintData::Atoms)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Bilateral/Ragdoll/hkpRagdollConstraintData.h", 270))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        explicit Atoms(hkFinishLoadedObjectFlag flag)
            : m_transforms(flag),
              m_ragdollMotors(flag),
              m_angFriction(flag),
              m_twistLimit(flag),
              m_coneLimit(flag),
              m_planesLimit(flag),
              m_ballSocket(flag)
        {
        }

        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpRagdollMotorConstraintAtom m_ragdollMotors;
        hkpAngFrictionConstraintAtom m_angFriction;
        hkpTwistLimitConstraintAtom m_twistLimit;
        hkpConeLimitConstraintAtom m_coneLimit;
        hkpConeLimitConstraintAtom m_planesLimit;
        hkpBallSocketConstraintAtom m_ballSocket;
    };

    static hkClass const & staticClass();

    explicit hkpRagdollConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag)
    {
        if (flag.m_finishing && getConeLimitStabilization())
        {
            setConeLimitStabilization(true);
        }
    }


    virtual ~hkpRagdollConstraintData();
    virtual void setMaxLinearImpulse(float impulse);
    virtual float getMaxLinearImpulse() const;
    virtual void setBodyToNotify(int body);
    virtual unsigned char getNotifiedBodyIndex() const;

    void setConeLimitStabilization(hkBool enabled);
    hkBool getConeLimitStabilization() const;
    Atoms m_atoms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAGDOLLCONSTRAINTDATA_H__

