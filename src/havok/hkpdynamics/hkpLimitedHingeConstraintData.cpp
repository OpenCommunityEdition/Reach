/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpdynamics\hkpLimitedHingeConstraintData.h"

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include <stddef.h>

#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\LimitedHinge\\hkpLimitedHingeConstraintData.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkp2dAngConstraintAtom::hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
hkpAngLimitConstraintAtom::hkpAngLimitConstraintAtom() : hkpConstraintAtom(TYPE_ANG_LIMIT), m_isEnabled(true) {}

hkpAngMotorConstraintAtom::hkpAngMotorConstraintAtom() : hkpConstraintAtom(TYPE_ANG_MOTOR)
{
    m_isEnabled = true;
    m_initializedOffset = 0;
    m_previousTargetAngleOffset = 0;
}

hkpLimitedHingeConstraintData::hkpLimitedHingeConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = Atoms::AXIS_AXLE;
    m_atoms.m_angLimit.m_limitAxis = Atoms::AXIS_AXLE;
    m_atoms.m_angLimit.m_minAngle = -3.14159265f;
    m_atoms.m_angLimit.m_maxAngle = 3.14159265f;
    m_atoms.m_angLimit.m_angularLimitsTauFactor = 1.0f;
    m_atoms.m_angFriction.m_firstFrictionAxis = Atoms::AXIS_AXLE;
    m_atoms.m_angFriction.m_numFrictionAxes = 1;
    m_atoms.m_angFriction.m_maxFrictionTorque = 0.0f;
    m_atoms.m_angMotor.m_initializedOffset = offsetof(Runtime, m_initialized);
    m_atoms.m_angMotor.m_previousTargetAngleOffset = offsetof(Runtime, m_previousTargetAngle);
    m_atoms.m_angMotor.m_correspondingAngLimitSolverResultOffset = 2 * sizeof(Runtime::SolverResult);
    m_atoms.m_angMotor.m_isEnabled = false;
    m_atoms.m_angMotor.m_targetAngle = 0.0f;
    m_atoms.m_angMotor.m_motor = HK_NULL;
    m_atoms.m_angMotor.m_motorAxis = Atoms::AXIS_AXLE;
}

hkpLimitedHingeConstraintData::~hkpLimitedHingeConstraintData()
{
    if (m_atoms.m_angMotor.m_motor)
        m_atoms.m_angMotor.m_motor->removeReference();
}

void hkpLimitedHingeConstraintData::setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & pivot, hkVector4 const & axis)
{
    hkVector4 axisW;
    reinterpret_cast<__vector4 &>(axisW) = reinterpret_cast<__vector4 const &>(axis);
    axisW.normalize3();
    hkVector4 perpW;
    hkVector4Util::calculatePerpendicularVector(axisW, perpW);
    perpW.normalize3();
    {
        hkVector4 crossW;
        crossW.setCross(axisW, perpW);
        m_atoms.m_transforms.m_transformA.getColumn(0).setRotatedInverseDir(bodyA.getRotation(), axisW);
        m_atoms.m_transforms.m_transformA.getColumn(1).setRotatedInverseDir(bodyA.getRotation(), perpW);
        m_atoms.m_transforms.m_transformA.getColumn(2).setRotatedInverseDir(bodyA.getRotation(), crossW);
        m_atoms.m_transforms.m_transformA.getColumn(3).setTransformedInversePos(bodyA, pivot);
        m_atoms.m_transforms.m_transformB.getColumn(0).setRotatedInverseDir(bodyB.getRotation(), axisW);
        m_atoms.m_transforms.m_transformB.getColumn(1).setRotatedInverseDir(bodyB.getRotation(), perpW);
        m_atoms.m_transforms.m_transformB.getColumn(2).setRotatedInverseDir(bodyB.getRotation(), crossW);
        m_atoms.m_transforms.m_transformB.getColumn(3).setTransformedInversePos(bodyB, pivot);
    }
#line 85
    HK_ASSERT2(0x3a0a5294, isValid(), "Members of LimitedHinge constraint inconsistent after World Space constructor..");
}

void hkpLimitedHingeConstraintData::setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & axisA, hkVector4 const & axisB, hkVector4 const & perpA, hkVector4 const & perpB)
{
    hkTransform & transformA = m_atoms.m_transforms.m_transformA;
    transformA.getColumn(0) = axisA;
    transformA.getColumn(0).normalize3();
    transformA.getColumn(1) = perpA;
    transformA.getColumn(1).normalize3();
    transformA.getColumn(2).setCross(transformA.getColumn(0), transformA.getColumn(1));
    transformA.getColumn(3) = pivotA;
    hkTransform & transformB = m_atoms.m_transforms.m_transformB;
    transformB.getColumn(0) = axisB;
    transformB.getColumn(0).normalize3();
    transformB.getColumn(1) = perpB;
    transformB.getColumn(1).normalize3();
    transformB.getColumn(2).setCross(transformB.getColumn(0), transformB.getColumn(1));
    transformB.getColumn(3) = pivotB;
#line 112
    HK_ASSERT2(0x3a0a5394, isValid(), "Members of LimitedHinge constraint inconsistent after Body Space constructor..");
}

void hkpLimitedHingeConstraintData::setMaxLinearImpulse(float impulse)
{
    m_atoms.m_ballSocket.m_maxImpulse = impulse;
}

float hkpLimitedHingeConstraintData::getMaxLinearImpulse() const
{
    return m_atoms.m_ballSocket.m_maxImpulse;
}

void hkpLimitedHingeConstraintData::setBodyToNotify(int bodyIdx)
{
#line 129
    HK_ASSERT2(0xad808071, bodyIdx >= 0 && bodyIdx <= 1, "Notify body index must be 0 or 1.");
    m_atoms.m_ballSocket.m_bodiesToNotify = static_cast<unsigned char>(1 << bodyIdx);
}

unsigned char hkpLimitedHingeConstraintData::getNotifiedBodyIndex() const
{
#line 136
    HK_ASSERT2(0xad809032, m_atoms.m_ballSocket.m_bodiesToNotify & 0x3, "Body to be notified not set.");
    return static_cast<unsigned char>(m_atoms.m_ballSocket.m_bodiesToNotify >> 1);
}

void hkpLimitedHingeConstraintData::setMotor(hkpConstraintMotor * motor)
{
    if (motor)
        motor->addReference();
    if (m_atoms.m_angMotor.m_motor)
        m_atoms.m_angMotor.m_motor->removeReference();
    m_atoms.m_angMotor.m_motor = motor;
}

void hkpLimitedHingeConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpLimitedHingeConstraintData::getRuntimeInfo(hkBool, RuntimeInfo & info) const
{
    info.m_numSolverResults = 8;
    info.m_sizeOfExternalRuntime = sizeof(Runtime);
}

hkBool hkpLimitedHingeConstraintData::isValid() const
{
    return m_atoms.m_transforms.m_transformA.getRotation().isOrthonormal() &&
        m_atoms.m_transforms.m_transformB.getRotation().isOrthonormal() &&
        (!m_atoms.m_angMotor.m_isEnabled || m_atoms.m_angLimit.m_isEnabled);
}

int hkpLimitedHingeConstraintData::getType() const
{
    return CONSTRAINT_TYPE_LIMITED_HINGE;
}

void hkpLimitedHingeConstraintData::setMotorActive(hkpConstraintInstance * instance, hkBool active)
{
    m_atoms.m_angMotor.m_isEnabled = active;
    m_atoms.m_angFriction.m_isEnabled = !active;
    if (instance && instance->m_internal && instance->getRuntime())
    {
        Runtime * runtime = getRuntime(instance->getRuntime());
        runtime->m_solverResults[0].m_impulse = 0.0f;
        runtime->m_solverResults[0].m_internalSolverData = 0.0f;
        runtime->m_solverResults[1].m_impulse = 0.0f;
        runtime->m_solverResults[1].m_internalSolverData = 0.0f;
    }
}


hkpLimitedHingeConstraintData::Atoms::Atoms() {}
hkpConstraintAtom const * hkpLimitedHingeConstraintData::Atoms::getAtoms() const { return &m_transforms; }
int hkpLimitedHingeConstraintData::Atoms::getSizeOfAllAtoms() const { return hkGetByteOffsetInt(this, &m_ballSocket + 1); }
hkpLimitedHingeConstraintData::Runtime * hkpLimitedHingeConstraintData::getRuntime(void * runtime) { return static_cast<Runtime *>(runtime); }

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpLimitedHingeConstraintData::hkpLimitedHingeConstraintData(void);
// public: virtual hkpLimitedHingeConstraintData::~hkpLimitedHingeConstraintData(void);
// public: void hkpLimitedHingeConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &);
// public: void hkpLimitedHingeConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpLimitedHingeConstraintData::setMaxLinearImpulse(float);
// public: virtual float hkpLimitedHingeConstraintData::getMaxLinearImpulse(void) const;
// public: virtual void hkpLimitedHingeConstraintData::setBodyToNotify(int);
// public: virtual unsigned char hkpLimitedHingeConstraintData::getNotifiedBodyIndex(void) const;
// public: void hkpLimitedHingeConstraintData::setMotorActive(class hkpConstraintInstance *, class hkBool);
// public: void hkpLimitedHingeConstraintData::setMotor(class hkpConstraintMotor *);
// public: virtual void hkpLimitedHingeConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpLimitedHingeConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpLimitedHingeConstraintData::isValid(void) const;
// public: virtual int hkpLimitedHingeConstraintData::getType(void) const;
// public: hkpLimitedHingeConstraintData::Atoms::Atoms(void);
// public: hkp2dAngConstraintAtom::hkp2dAngConstraintAtom(void);
// public: hkpAngLimitConstraintAtom::hkpAngLimitConstraintAtom(void);
// public: hkpAngMotorConstraintAtom::hkpAngMotorConstraintAtom(void);
// public: static struct hkpLimitedHingeConstraintData::Runtime * hkpLimitedHingeConstraintData::getRuntime(void *);
// public: struct hkpConstraintAtom const * hkpLimitedHingeConstraintData::Atoms::getAtoms(void) const;
// public: int hkpLimitedHingeConstraintData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpLimitedHingeConstraintData::hkpLimitedHingeConstraintData(void)
//{
//    mangled_ppc("??0hkpLimitedHingeConstraintData@@QAA@XZ");
//};

//public: virtual hkpLimitedHingeConstraintData::~hkpLimitedHingeConstraintData(void)
//{
//    mangled_ppc("??1hkpLimitedHingeConstraintData@@UAA@XZ");
//};

//public: void hkpLimitedHingeConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpLimitedHingeConstraintData@@QAAXABVhkTransform@@0ABVhkVector4@@1@Z");
//};

//public: void hkpLimitedHingeConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInBodySpace@hkpLimitedHingeConstraintData@@QAAXABVhkVector4@@00000@Z");
//};

//public: virtual void hkpLimitedHingeConstraintData::setMaxLinearImpulse(float)
//{
//    mangled_ppc("?setMaxLinearImpulse@hkpLimitedHingeConstraintData@@UAAXM@Z");
//};

//public: virtual float hkpLimitedHingeConstraintData::getMaxLinearImpulse(void) const
//{
//    mangled_ppc("?getMaxLinearImpulse@hkpLimitedHingeConstraintData@@UBAMXZ");
//};

//public: virtual void hkpLimitedHingeConstraintData::setBodyToNotify(int)
//{
//    mangled_ppc("?setBodyToNotify@hkpLimitedHingeConstraintData@@UAAXH@Z");
//};

//public: virtual unsigned char hkpLimitedHingeConstraintData::getNotifiedBodyIndex(void) const
//{
//    mangled_ppc("?getNotifiedBodyIndex@hkpLimitedHingeConstraintData@@UBAEXZ");
//};

//public: void hkpLimitedHingeConstraintData::setMotorActive(class hkpConstraintInstance *, class hkBool)
//{
//    mangled_ppc("?setMotorActive@hkpLimitedHingeConstraintData@@QAAXPAVhkpConstraintInstance@@VhkBool@@@Z");
//};

//public: void hkpLimitedHingeConstraintData::setMotor(class hkpConstraintMotor *)
//{
//    mangled_ppc("?setMotor@hkpLimitedHingeConstraintData@@QAAXPAVhkpConstraintMotor@@@Z");
//};

//public: virtual void hkpLimitedHingeConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpLimitedHingeConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpLimitedHingeConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpLimitedHingeConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpLimitedHingeConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpLimitedHingeConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpLimitedHingeConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpLimitedHingeConstraintData@@UBAHXZ");
//};

//public: hkpLimitedHingeConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpLimitedHingeConstraintData@@QAA@XZ");
//};

//public: hkp2dAngConstraintAtom::hkp2dAngConstraintAtom(void)
//{
//    mangled_ppc("??0hkp2dAngConstraintAtom@@QAA@XZ");
//};

//public: hkpAngLimitConstraintAtom::hkpAngLimitConstraintAtom(void)
//{
//    mangled_ppc("??0hkpAngLimitConstraintAtom@@QAA@XZ");
//};

//public: hkpAngMotorConstraintAtom::hkpAngMotorConstraintAtom(void)
//{
//    mangled_ppc("??0hkpAngMotorConstraintAtom@@QAA@XZ");
//};

//public: static struct hkpLimitedHingeConstraintData::Runtime * hkpLimitedHingeConstraintData::getRuntime(void *)
//{
//    mangled_ppc("?getRuntime@hkpLimitedHingeConstraintData@@SAPAURuntime@1@PAX@Z");
//};

//public: struct hkpConstraintAtom const * hkpLimitedHingeConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpLimitedHingeConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpLimitedHingeConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpLimitedHingeConstraintData@@QBAHXZ");
//};

