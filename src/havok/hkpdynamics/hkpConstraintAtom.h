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
#include "havok/hkbase/hkError.h"

class hkClass;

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
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 42))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpConstraintAtom(hkFinishLoadedObjectFlag flag) {}

    AtomType getType() const { return m_type; }
    int isModifierType() const { return m_type >= TYPE_MODIFIER_SOFT_CONTACT ? 1 : 0; }

    hkEnum<AtomType, unsigned short> m_type;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 0; }
    hkpConstraintAtom * next() const { return const_cast<hkpSetLocalTranslationsConstraintAtom *>(this + 1); }

    hkpSetLocalTranslationsConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpSetLocalTranslationsConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpSetLocalTranslationsConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 370))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpSetLocalTranslationsConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    hkVector4 m_translationA;
    hkVector4 m_translationB;
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 3; }
    hkpConstraintAtom * next() const { return const_cast<hkpBallSocketConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpBallSocketConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpBallSocketConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpBallSocketConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 299))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpBallSocketConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_bodiesToNotify;
    hkUFloat8 m_stabilizationFactor;
    float m_maxImpulse;
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 0; }
    hkpConstraintAtom * next() const { return const_cast<hkpSetLocalTransformsConstraintAtom *>(this + 1); }

    hkpSetLocalTransformsConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpSetLocalTransformsConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpSetLocalTransformsConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 349))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpSetLocalTransformsConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    hkTransform m_transformA;
    hkTransform m_transformB;
};

struct hkpLinConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpLinConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpLinConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpLinConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpLinConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 424))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpLinConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_axisIndex;
};

class hkpConstraintData;
class hkpConstraintMotor;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

struct hkpBridgeConstraintAtom : public hkpConstraintAtom
{
    typedef void (*BuildJacobianFunc)(hkpConstraintData *, hkpConstraintQueryIn const &, hkpConstraintQueryOut &);

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpBridgeConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpBridgeConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 130))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    hkpBridgeConstraintAtom() : hkpConstraintAtom(TYPE_BRIDGE) {}
    explicit hkpBridgeConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag)
    {
        if (flag.m_finishing)
        {
            init(m_constraintData);
        }
    }
    void init(hkpConstraintData * data);
    int numSolverResults() const { return 100000; }

    BuildJacobianFunc m_buildJacobianFunc;
    hkpConstraintData * m_constraintData;
};

struct hkpBridgeAtoms
{
    hkpBridgeAtoms() {}
    hkpConstraintAtom const * getAtoms() const { return &m_bridgeAtom; }
    int getSizeOfAllAtoms() const { return hkGetByteOffsetInt(this, &m_bridgeAtom + 1); }

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpBridgeAtoms))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpBridgeAtoms)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 162))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpBridgeAtoms(hkFinishLoadedObjectFlag flag) : m_bridgeAtom(flag) {}

    hkpBridgeConstraintAtom m_bridgeAtom;
};

struct hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpLinMotorConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpLinMotorConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpLinMotorConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpLinMotorConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 780))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpLinMotorConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    hkBool m_isEnabled;
    unsigned char m_motorAxis;
    short m_initializedOffset;
    short m_previousTargetPositionOffset;
    float m_targetPosition;
    hkpConstraintMotor * m_motor;
};

struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpLinFrictionConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpLinFrictionConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpLinFrictionConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpLinFrictionConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 753))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpLinFrictionConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_isEnabled;
    unsigned char m_frictionAxis;
    float m_maxFrictionForce;
};

struct hkpAngConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return m_numConstrainedAxes; }
    hkpConstraintAtom * next() const { return const_cast<hkpAngConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpAngConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpAngConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpAngConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 506))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpAngConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_firstConstrainedAxis;
    unsigned char m_numConstrainedAxes;
};

struct hkpLinLimitConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpLinLimitConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpLinLimitConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpLinLimitConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpLinLimitConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 464))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpLinLimitConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_axisIndex;
    float m_min;
    float m_max;
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpAngMotorConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpAngMotorConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpAngMotorConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 680))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    hkpAngMotorConstraintAtom();
    explicit hkpAngMotorConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    hkBool m_isEnabled;
    unsigned char m_motorAxis;
    short m_initializedOffset;
    short m_previousTargetAngleOffset;
    short m_correspondingAngLimitSolverResultOffset;
    float m_targetAngle;
    hkpConstraintMotor * m_motor;
};

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return m_numFrictionAxes; }
    hkpConstraintAtom * next() const { return const_cast<hkpAngFrictionConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpAngFrictionConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpAngFrictionConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpAngFrictionConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 648))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpAngFrictionConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_isEnabled;
    unsigned char m_firstFrictionAxis;
    unsigned char m_numFrictionAxes;
    float m_maxFrictionTorque;
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpAngLimitConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpAngLimitConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpAngLimitConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpAngLimitConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 528))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpAngLimitConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_isEnabled;
    unsigned char m_limitAxis;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 2; }
    hkpConstraintAtom * next() const { return const_cast<hkp2dAngConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkp2dAngConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkp2dAngConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkp2dAngConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 487))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkp2dAngConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_freeRotationAxis;
};

struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 0; }
    hkpConstraintAtom * next() const { return const_cast<hkpSetLocalRotationsConstraintAtom *>(this + 1); }

    hkpSetLocalRotationsConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpSetLocalRotationsConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpSetLocalRotationsConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 391))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpSetLocalRotationsConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    hkRotation m_rotationA;
    hkRotation m_rotationB;
};

struct hkpPulleyConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpPulleyConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpPulleyConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpPulleyConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpPulleyConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 811))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpPulleyConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    hkVector4 m_fixedPivotAinWorld;
    hkVector4 m_fixedPivotBinWorld;
    float m_ropeLength;
    float m_leverageOnBodyB;
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpStiffSpringConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpStiffSpringConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpStiffSpringConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpStiffSpringConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 329))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpStiffSpringConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    float m_length;
};

struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpTwistLimitConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpTwistLimitConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpTwistLimitConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpTwistLimitConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 561))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpTwistLimitConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_isEnabled;
    unsigned char m_twistAxis;
    unsigned char m_refAxis;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpConeLimitConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpConeLimitConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpConeLimitConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpConeLimitConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 596))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpConeLimitConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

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
    int numSolverResults() const { return 3; }
    hkpConstraintAtom * next() const { return const_cast<hkpRagdollMotorConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpRagdollMotorConstraintAtom();
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpRagdollMotorConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpRagdollMotorConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 722))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    hkBool m_isEnabled;
    short m_initializedOffset;
    short m_previousTargetAnglesOffset;
    hkMatrix3 m_target_bRca;
    hkpConstraintMotor * m_motors[3];
};

struct hkpLinSoftConstraintAtom : public hkpConstraintAtom
{
    int numSolverResults() const { return 1; }
    hkpConstraintAtom * next() const { return const_cast<hkpLinSoftConstraintAtom *>(this + 1); }
    void addToConstraintInfo(hkpConstraintInfo & info) const;

    hkpLinSoftConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpLinSoftConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpLinSoftConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 442))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpLinSoftConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_axisIndex;
    float m_tau;
    float m_damping;
};

struct hkpModifierConstraintAtom : public hkpConstraintAtom
{
protected:
    hkpModifierConstraintAtom(AtomType type, int size);

public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpModifierConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpModifierConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 841))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}
    int addModifierDataToConstraintInfo(hkpConstraintInfo & info, hkUint8 & usedFlags) const;
    static int addAllModifierDataToConstraintInfo(hkpModifierConstraintAtom * modifier, hkpConstraintInfo & info, unsigned char & usedFlags);

    __declspec(align(16)) hkUint16 m_modifierAtomSize;
    hkUint16 m_childSize;
    hkpConstraintAtom * m_child;
    hkUint32 m_pad[2];
};

class hkContactPoint;
struct hkpSimpleConstraintInfoInitInput;
struct hkpBodyVelocity;

struct hkpSoftContactModifierConstraintAtom : public hkpModifierConstraintAtom
{
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpSoftContactModifierConstraintAtom) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpSoftContactModifierConstraintAtom)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 874))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    hkpSoftContactModifierConstraintAtom()
        : hkpModifierConstraintAtom(TYPE_MODIFIER_SOFT_CONTACT, sizeof(hkpSoftContactModifierConstraintAtom))
    {
        m_tau = 0.1f;
        m_maxAcceleration = 20.0f;
    }

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpSoftContactModifierConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpSoftContactModifierConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 874))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpSoftContactModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}

    void collisionResponseBeginCallback(hkContactPoint const & cp, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);
    void collisionResponseEndCallback(hkContactPoint const & cp, float impulseApplied, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);

    int getConstraintInfo(hkpConstraintInfo & info) const;
    int numSolverResults() const { return 0; }

    float m_tau;
    float m_maxAcceleration;
};

struct hkpMassChangerModifierConstraintAtom : public hkpModifierConstraintAtom
{
    static void * operator new(unsigned int nbytes);
    hkpMassChangerModifierConstraintAtom();

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpMassChangerModifierConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpMassChangerModifierConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 906))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpMassChangerModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}

    void collisionResponseBeginCallback(hkContactPoint const & cp, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);
    void collisionResponseEndCallback(hkContactPoint const & cp, float impulseApplied, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);

    int getConstraintInfo(hkpConstraintInfo & info) const;
    int numSolverResults() const { return 0; }

    hkVector4 m_factorA;
    hkVector4 m_factorB;
};

struct hkpCenterOfMassChangerModifierConstraintAtom : public hkpModifierConstraintAtom
{
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpCenterOfMassChangerModifierConstraintAtom) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpMassChangerModifierConstraintAtom)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 940))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    hkpCenterOfMassChangerModifierConstraintAtom()
        : hkpModifierConstraintAtom(TYPE_MODIFIER_CENTER_OF_MASS_CHANGER, sizeof(hkpCenterOfMassChangerModifierConstraintAtom))
    {
    }

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpCenterOfMassChangerModifierConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpMassChangerModifierConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 940))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpCenterOfMassChangerModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}

    void collisionResponseBeginCallback(hkContactPoint const & cp, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);
    void collisionResponseEndCallback(hkContactPoint const & cp, float impulseApplied, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);

    int getConstraintInfo(hkpConstraintInfo & info) const;
    int numSolverResults() const { return 0; }

    hkVector4 m_displacementA;
    hkVector4 m_displacementB;
};

struct hkpMovingSurfaceModifierConstraintAtom : public hkpModifierConstraintAtom
{
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpMovingSurfaceModifierConstraintAtom) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpMovingSurfaceModifierConstraintAtom)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 1001))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    hkpMovingSurfaceModifierConstraintAtom()
        : hkpModifierConstraintAtom(TYPE_MODIFIER_MOVING_SURFACE, sizeof(hkpMovingSurfaceModifierConstraintAtom))
    {
    }

    hkVector4 & getVelocity();
    hkVector4 const & getVelocity() const { return m_velocity; }

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpMovingSurfaceModifierConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpMovingSurfaceModifierConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 1001))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpMovingSurfaceModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}

    void collisionResponseBeginCallback(hkContactPoint const & cp, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);
    void collisionResponseEndCallback(hkContactPoint const & cp, float impulseApplied, hkpSimpleConstraintInfoInitInput & inA, hkpBodyVelocity & velA, hkpSimpleConstraintInfoInitInput & inB, hkpBodyVelocity & velB);

    int getConstraintInfo(hkpConstraintInfo & info) const;
    int numSolverResults() const { return 0; }

    hkVector4 m_velocity;
};


struct hkpOverwritePivotConstraintAtom : public hkpConstraintAtom
{
    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpOverwritePivotConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpOverwritePivotConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 408))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpOverwritePivotConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}

    unsigned char m_copyToPivotBFromPivotA;
};

struct hkpViscousSurfaceModifierConstraintAtom : public hkpModifierConstraintAtom
{
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpViscousSurfaceModifierConstraintAtom) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpViscousSurfaceModifierConstraintAtom)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 976))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    hkpViscousSurfaceModifierConstraintAtom()
        : hkpModifierConstraintAtom(TYPE_MODIFIER_VISCOUS_SURFACE, sizeof(hkpViscousSurfaceModifierConstraintAtom))
    {
    }

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpViscousSurfaceModifierConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpViscousSurfaceModifierConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 976))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpViscousSurfaceModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}
    int getConstraintInfo(hkpConstraintInfo & info) const;
    int numSolverResults() const { return 0; }
};

struct hkpIgnoreModifierConstraintAtom : public hkpModifierConstraintAtom
{
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpIgnoreModifierConstraintAtom) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpIgnoreModifierConstraintAtom)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 1037))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    hkpIgnoreModifierConstraintAtom()
        : hkpModifierConstraintAtom(TYPE_MODIFIER_IGNORE, sizeof(hkpIgnoreModifierConstraintAtom))
    {
    }

    static hkClass const & staticClass();
    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpIgnoreModifierConstraintAtom))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpIgnoreModifierConstraintAtom)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 1037))
            {
                __debugbreak();
            }
        }
        return storage;
    }
    explicit hkpIgnoreModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}
    int getConstraintInfo(hkpConstraintInfo & info) const;
    int numSolverResults() const { return 0; }
};

/* ---------- prototypes */

int hkGetByteOffsetInt(void const * base, void const * end);


/* ---------- globals */

/* ---------- public code */

inline hkpModifierConstraintAtom::hkpModifierConstraintAtom(AtomType type, int size)
    : hkpConstraintAtom(type),
      m_modifierAtomSize(hkUint16(size))
{
}

inline void * hkpMassChangerModifierConstraintAtom::operator new(unsigned int nbytes)
{
    if (nbytes != sizeof(hkpMassChangerModifierConstraintAtom) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpMassChangerModifierConstraintAtom)",
        "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Atom/hkpConstraintAtom.h", 906))
    {
        __debugbreak();
    }
    void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
    return p;
}

inline hkpMassChangerModifierConstraintAtom::hkpMassChangerModifierConstraintAtom()
    : hkpModifierConstraintAtom(TYPE_MODIFIER_MASS_CHANGER, sizeof(hkpMassChangerModifierConstraintAtom))
{
}

#endif // __HKPCONSTRAINTATOM_H__

