#pragma once
#ifndef __HKPCONSTRAINTATOM_H__
#define __HKPCONSTRAINTATOM_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMemoryRouter.h"

struct hkpConstraintInfo;

struct hkpConstraintAtom
{
    enum AtomType
    {
        TYPE_INVALID = 0,
        TYPE_BRIDGE = 1,
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_ROTATIONS = 4,
        TYPE_BALL_SOCKET = 5,
        TYPE_LIN = 7,
        TYPE_LIN_SOFT = 8,
        TYPE_LIN_LIMIT = 9,
        TYPE_LIN_FRICTION = 10,
        TYPE_LIN_MOTOR = 11,
        TYPE_2D_ANG = 12,
        TYPE_ANG = 13,
        TYPE_ANG_LIMIT = 14,
        TYPE_TWIST_LIMIT = 15,
        TYPE_CONE_LIMIT = 16,
        TYPE_ANG_FRICTION = 17,
        TYPE_ANG_MOTOR = 18,
        TYPE_RAGDOLL_MOTOR = 19,
        TYPE_OVERWRITE_PIVOT = 21,
        TYPE_CONTACT = 22,
        TYPE_MODIFIER_SOFT_CONTACT = 23,
        TYPE_MODIFIER_MASS_CHANGER = 24,
        TYPE_MODIFIER_VISCOUS_SURFACE = 25,
        TYPE_MODIFIER_MOVING_SURFACE = 26,
        TYPE_MODIFIER_IGNORE = 27,
        TYPE_MODIFIER_CENTER_OF_MASS_CHANGER = 28,
        TYPE_SET_LOCAL_TRANSLATIONS = 3,
        TYPE_STIFF_SPRING = 6,
        TYPE_PULLEY = 20
    };

protected:
    explicit hkpConstraintAtom(AtomType type);

public:

    AtomType getType() const { return m_type; }
    int isModifierType() const;

    hkEnum<AtomType, unsigned short> m_type;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpSetLocalTranslationsConstraintAtom *>(this + 1); }

    hkpSetLocalTranslationsConstraintAtom();

    explicit hkpSetLocalTranslationsConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkVector4 m_translationA;
    hkVector4 m_translationB;
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpBallSocketConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpBallSocketConstraintAtom();

    explicit hkpBallSocketConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_bodiesToNotify;
    hkUFloat8 m_stabilizationFactor;
    float m_maxImpulse;
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpSetLocalTransformsConstraintAtom *>(this + 1); }

    hkpSetLocalTransformsConstraintAtom();

    explicit hkpSetLocalTransformsConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkTransform m_transformA;
    hkTransform m_transformB;
};

struct hkpLinConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpLinConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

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

    hkpBridgeConstraintAtom() : hkpConstraintAtom(TYPE_BRIDGE) {}
    void init(hkpConstraintData * data);

    BuildJacobianFunc m_buildJacobianFunc;
    hkpConstraintData * m_constraintData;
};

struct hkpBridgeAtoms
{
    hkpBridgeAtoms() {}
    hkpConstraintAtom const * getAtoms() const { return &m_bridgeAtom; }
    int getSizeOfAllAtoms() const { return hkGetByteOffsetInt(this, &m_bridgeAtom + 1); }

    explicit hkpBridgeAtoms(hkFinishLoadedObjectFlag flag);

    hkpBridgeConstraintAtom m_bridgeAtom;
};

struct hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpLinMotorConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpLinMotorConstraintAtom();
    explicit hkpLinMotorConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkBool m_isEnabled;
    unsigned char m_motorAxis;
    short m_initializedOffset;
    short m_previousTargetPositionOffset;
    float m_targetPosition;
    hkpConstraintMotor * m_motor;
};

struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpLinFrictionConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpLinFrictionConstraintAtom();
    explicit hkpLinFrictionConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_frictionAxis;
    float m_maxFrictionForce;
};

struct hkpAngConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpAngConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpAngConstraintAtom();
    explicit hkpAngConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_firstConstrainedAxis;
    unsigned char m_numConstrainedAxes;
};

struct hkpLinLimitConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpLinLimitConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpLinLimitConstraintAtom();
    explicit hkpLinLimitConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_axisIndex;
    float m_min;
    float m_max;
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpAngMotorConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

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
    hkpConstraintAtom * next() const { return const_cast<hkpAngFrictionConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpAngFrictionConstraintAtom();
    explicit hkpAngFrictionConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_firstFrictionAxis;
    unsigned char m_numFrictionAxes;
    float m_maxFrictionTorque;
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpAngLimitConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpAngLimitConstraintAtom();
    explicit hkpAngLimitConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_limitAxis;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkp2dAngConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkp2dAngConstraintAtom();

    explicit hkp2dAngConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_freeRotationAxis;
};

struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpSetLocalRotationsConstraintAtom *>(this + 1); }

    hkpSetLocalRotationsConstraintAtom();
    explicit hkpSetLocalRotationsConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkRotation m_rotationA;
    hkRotation m_rotationB;
};

struct hkpPulleyConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpPulleyConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpPulleyConstraintAtom();

    explicit hkpPulleyConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkVector4 m_fixedPivotAinWorld;
    hkVector4 m_fixedPivotBinWorld;
    float m_ropeLength;
    float m_leverageOnBodyB;
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpStiffSpringConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpStiffSpringConstraintAtom();

    explicit hkpStiffSpringConstraintAtom(hkFinishLoadedObjectFlag flag);

    float m_length;
};

struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpTwistLimitConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpTwistLimitConstraintAtom();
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
    hkpConstraintAtom * next() const { return const_cast<hkpConeLimitConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpConeLimitConstraintAtom();
    explicit hkpConeLimitConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_isEnabled;
    unsigned char m_twistAxisInA;
    unsigned char m_refAxisInB;
    enum MeasurementMode
    {
        ZERO_WHEN_VECTORS_ALIGNED,
        ZERO_WHEN_VECTORS_PERPENDICULAR
    };

    hkEnum<MeasurementMode, unsigned char> m_angleMeasurementMode;
    unsigned char m_memOffsetToAngleOffset;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
};

struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpRagdollMotorConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpRagdollMotorConstraintAtom();
    explicit hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkBool m_isEnabled;
    short m_initializedOffset;
    short m_previousTargetAnglesOffset;
    hkMatrix3 m_target_bRca;
    hkpConstraintMotor * m_motors[3];
};

struct hkpLinSoftConstraintAtom : public hkpConstraintAtom
{
    hkpConstraintAtom * next() const { return const_cast<hkpLinSoftConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    explicit hkpLinSoftConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_axisIndex;
    float m_tau;
    float m_damping;
};

struct hkpModifierConstraintAtom : public hkpConstraintAtom
{
protected:
    hkpModifierConstraintAtom(AtomType type, int size);

public:
    explicit hkpModifierConstraintAtom(hkFinishLoadedObjectFlag flag);
    int addModifierDataToConstraintInfo(hkpConstraintInfo & info, hkUint8 & usedFlags) const;
    static int addAllModifierDataToConstraintInfo(hkpModifierConstraintAtom * modifier, hkpConstraintInfo & info, unsigned char & usedFlags);

    __declspec(align(16)) hkUint16 m_modifierAtomSize;
    hkUint16 m_childSize;
    hkpConstraintAtom * m_child;
    hkPadSpu<int> m_pad[2];
};

class hkContactPoint;
struct hkpSimpleConstraintInfoInitInput;
struct hkpBodyVelocity;

struct hkpSoftContactModifierConstraintAtom : public hkpModifierConstraintAtom
{
    void collisionResponseBeginCallback(hkContactPoint const & cp, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);
    void collisionResponseEndCallback(hkContactPoint const & cp, float impulseApplied, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);

    float m_tau;
    float m_maxAcceleration;
};

struct hkpMassChangerModifierConstraintAtom : public hkpModifierConstraintAtom
{
    void collisionResponseBeginCallback(hkContactPoint const & cp, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);
    void collisionResponseEndCallback(hkContactPoint const & cp, float impulseApplied, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);

    hkVector4 m_factorA;
    hkVector4 m_factorB;
};

struct hkpCenterOfMassChangerModifierConstraintAtom : public hkpModifierConstraintAtom
{
    void collisionResponseBeginCallback(hkContactPoint const & cp, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);
    void collisionResponseEndCallback(hkContactPoint const & cp, float impulseApplied, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);

    hkVector4 m_displacementA;
    hkVector4 m_displacementB;
};

struct hkpMovingSurfaceModifierConstraintAtom : public hkpModifierConstraintAtom
{
    void collisionResponseBeginCallback(hkContactPoint const & cp, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);
    void collisionResponseEndCallback(hkContactPoint const & cp, float impulseApplied, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);

    hkVector4 m_velocity;
};

/* ---------- prototypes */

int hkGetByteOffsetInt(void const * base, void const * end);


/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTATOM_H__

