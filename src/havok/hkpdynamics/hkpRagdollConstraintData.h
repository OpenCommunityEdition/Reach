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
    hkpRagdollConstraintData();
    void setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & pivot, hkVector4 const & twistAxisW, hkVector4 const & planeAxisW);
    void setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & planeAxisA, hkVector4 const & planeAxisB, hkVector4 const & twistAxisA, hkVector4 const & twistAxisB);
    void setMaxFrictionTorque(float torque);
    void setAsymmetricConeAngle(float minAngle, float maxAngle);
    void setConeAngularLimit(float angle);
    float getConeAngularLimit() const;
    void getConstraintFrameA(hkMatrix3 & frame) const;
    void getConstraintFrameB(hkMatrix3 & frame) const;
    void setTarget(hkMatrix3 const & target);
    void setTargetRelativeOrientationOfBodies(hkRotation const & rotation);
    void getTarget(hkMatrix3 & target);
    hkpConstraintMotor * getTwistMotor() const;
    hkpConstraintMotor * getConeMotor() const;
    hkpConstraintMotor * getPlaneMotor() const;
    void setTwistMotor(hkpConstraintMotor * motor);
    void setConeMotor(hkpConstraintMotor * motor);
    void setPlaneMotor(hkpConstraintMotor * motor);
    hkBool getMotorsActive() const;
    void setMotorsActive(hkpConstraintInstance * instance, hkBool active);

    struct __declspec(align(16)) Runtime
    {
        struct SolverResult
        {
            float m_impulse;
            float m_internalSolverData;
        };

        SolverResult m_solverResults[12];
        hkBool m_initialized[3];
        float m_previousTargetAngles[3];
        float m_coneAngleOffset;
    };

    static Runtime * getRuntime(void * runtime) { return static_cast<Runtime *>(runtime); }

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

    void setMotor(MotorIndex index, hkpConstraintMotor * motor);

    struct Atoms
    {
        Atoms();
        hkpConstraintAtom const * getAtoms() const;
        int getSizeOfAllAtoms() const;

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

