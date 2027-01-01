#pragma once
#ifndef __HKPCONSTRAINTATOM_H__
#define __HKPCONSTRAINTATOM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkTransform.h"

struct hkpConstraintAtom
{
    enum AtomType
    {
        TYPE_SET_LOCAL_TRANSLATIONS = 3,
        TYPE_STIFF_SPRING = 6,
        TYPE_PULLEY = 20
    };

protected:
    explicit hkpConstraintAtom(AtomType type);

public:

    unsigned short m_type;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkpSetLocalTranslationsConstraintAtom();

    explicit hkpSetLocalTranslationsConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkVector4 m_translationA;
    hkVector4 m_translationB;
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
    hkpBallSocketConstraintAtom();

    explicit hkpBallSocketConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_bodiesToNotify;
    unsigned char m_stabilizationFactor;
    float m_maxImpulse;
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkpSetLocalTransformsConstraintAtom();

    explicit hkpSetLocalTransformsConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkTransform m_transformA;
    hkTransform m_transformB;
};

struct hkpLinConstraintAtom : public hkpConstraintAtom
{
    hkpLinConstraintAtom();

    explicit hkpLinConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_axisIndex;
};

class hkpConstraintData;
class hkpConstraintMotor;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

struct hkpBridgeConstraintAtom : public hkpConstraintAtom
{
    typedef void (*BuildJacobianFunc)(hkpConstraintData *, hkpConstraintQueryIn const &, hkpConstraintQueryOut &);

    BuildJacobianFunc m_buildJacobianFunc;
    hkpConstraintData * m_constraintData;
};

struct hkpBridgeAtoms
{
    explicit hkpBridgeAtoms(hkFinishLoadedObjectFlag flag);

    hkpBridgeConstraintAtom m_bridgeAtom;
};

struct hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
    explicit hkpLinMotorConstraintAtom(hkFinishLoadedObjectFlag flag);

    bool m_isEnabled;
    unsigned char m_motorAxis;
    short m_initializedOffset;
    short m_previousTargetPositionOffset;
    float m_targetPosition;
    hkpConstraintMotor * m_motor;
};

struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom
{
    explicit hkpLinFrictionConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_frictionAxis;
    float m_maxFrictionForce;
};

struct hkpAngConstraintAtom : public hkpConstraintAtom
{
    explicit hkpAngConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_firstConstrainedAxis;
    unsigned char m_numConstrainedAxes;
};

struct hkpLinLimitConstraintAtom : public hkpConstraintAtom
{
    explicit hkpLinLimitConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_axisIndex;
    float m_min;
    float m_max;
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
    explicit hkpAngMotorConstraintAtom(hkFinishLoadedObjectFlag flag);

    bool m_isEnabled;
    unsigned char m_motorAxis;
    short m_initializedOffset;
    short m_previousTargetAngleOffset;
    short m_correspondingAngLimitSolverResultOffset;
    float m_targetAngle;
    hkpConstraintMotor * m_motor;
};

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
    explicit hkpAngFrictionConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_firstFrictionAxis;
    unsigned char m_numFrictionAxes;
    float m_maxFrictionTorque;
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
    explicit hkpAngLimitConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_limitAxis;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom
{
    hkp2dAngConstraintAtom();

    explicit hkp2dAngConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_freeRotationAxis;
};

struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
    explicit hkpSetLocalRotationsConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkVector4 m_rotationA[3];
    hkVector4 m_rotationB[3];
};

struct hkpPulleyConstraintAtom : public hkpConstraintAtom
{
    hkpPulleyConstraintAtom();

    explicit hkpPulleyConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkVector4 m_fixedPivotAinWorld;
    hkVector4 m_fixedPivotBinWorld;
    float m_ropeLength;
    float m_leverageOnBodyB;
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom
{
    hkpStiffSpringConstraintAtom();

    explicit hkpStiffSpringConstraintAtom(hkFinishLoadedObjectFlag flag);

    float m_length;
};

struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
    explicit hkpTwistLimitConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_twistAxis;
    unsigned char m_refAxis;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
    explicit hkpConeLimitConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_twistAxisInA;
    unsigned char m_refAxisInB;
    unsigned char m_angleMeasurementMode;
    unsigned char m_memOffsetToAngleOffset;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
};

struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
    explicit hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkBool m_isEnabled;
    short m_initializedOffset;
    short m_previousTargetAnglesOffset;
    hkVector4 m_target_bRca[3];
    hkpConstraintMotor * m_motors[3];
};

struct hkpLinSoftConstraintAtom : public hkpConstraintAtom
{
    explicit hkpLinSoftConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_axisIndex;
    float m_tau;
    float m_damping;
};

/* ---------- prototypes */

int hkGetByteOffsetInt(void const * base, void const * end);


/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTATOM_H__

