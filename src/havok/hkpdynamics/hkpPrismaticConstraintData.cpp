/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpdynamics\hkpPrismaticConstraintData.h"

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include <stddef.h>

#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\Prismatic\\hkpPrismaticConstraintData.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpLinConstraintAtom::hkpLinConstraintAtom() : hkpConstraintAtom(TYPE_LIN) {}
hkpLinLimitConstraintAtom::hkpLinLimitConstraintAtom() : hkpConstraintAtom(TYPE_LIN_LIMIT) {}
hkpAngConstraintAtom::hkpAngConstraintAtom() : hkpConstraintAtom(TYPE_ANG) {}
hkpLinFrictionConstraintAtom::hkpLinFrictionConstraintAtom() : hkpConstraintAtom(TYPE_LIN_FRICTION), m_isEnabled(true) {}

hkpLinMotorConstraintAtom::hkpLinMotorConstraintAtom() : hkpConstraintAtom(TYPE_LIN_MOTOR)
{
    m_isEnabled = true;
    m_initializedOffset = 0;
    m_previousTargetPositionOffset = 0;
}

hkpPrismaticConstraintData::hkpPrismaticConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_linLimit.m_min = -3.40282e38f;
    m_atoms.m_linLimit.m_max = 3.40282e38f;
    m_atoms.m_linLimit.m_axisIndex = Atoms::AXIS_SHAFT;
    m_atoms.m_friction.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction.m_frictionAxis = Atoms::AXIS_SHAFT;
    m_atoms.m_motor.m_motorAxis = Atoms::AXIS_SHAFT;
    m_atoms.m_motor.m_isEnabled = false;
    m_atoms.m_motor.m_targetPosition = 0.0f;
    m_atoms.m_motor.m_motor = HK_NULL;
    m_atoms.m_motor.m_motorAxis = Atoms::AXIS_SHAFT;
    m_atoms.m_motor.m_initializedOffset = offsetof(Runtime, m_initialized);
    m_atoms.m_motor.m_previousTargetPositionOffset = offsetof(Runtime, m_previousTargetPosition);
    m_atoms.m_ang.m_firstConstrainedAxis = 0;
    m_atoms.m_ang.m_numConstrainedAxes = 3;
    m_atoms.m_lin0.m_axisIndex = 1;
    m_atoms.m_lin1.m_axisIndex = 2;
}

hkpPrismaticConstraintData::~hkpPrismaticConstraintData()
{
    if (m_atoms.m_motor.m_motor)
        m_atoms.m_motor.m_motor->removeReference();
}

void hkpPrismaticConstraintData::setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & pivot, hkVector4 const & axis)
{
    hkVector4 constraintBaseInW[3];
    constraintBaseInW[0] = axis;
    constraintBaseInW[0].normalize3();
    hkVector4Util::calculatePerpendicularVector(constraintBaseInW[0], constraintBaseInW[1]);
    constraintBaseInW[1].normalize3();
#line 64
    HK_ASSERT2(0xadbbc333, hkMath::equal( 1.0f, constraintBaseInW[1].lengthSquared3() ), "Vector perpendicular to axis is not normalized");
    constraintBaseInW[2].setCross(constraintBaseInW[0], constraintBaseInW[1]);
    hkVector4Util::rotateInversePoints(bodyA.getRotation(), constraintBaseInW, 3, &m_atoms.m_transforms.m_transformA.getRotation().getColumn(0));
    hkVector4Util::rotateInversePoints(bodyB.getRotation(), constraintBaseInW, 3, &m_atoms.m_transforms.m_transformB.getRotation().getColumn(0));
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyA, pivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyB, pivot);
#line 75
    HK_ASSERT2(0x4b2bf185, isValid(), "Members of prismatic constraint inconsistent.");
}

void hkpPrismaticConstraintData::setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & axisA, hkVector4 const & axisB, hkVector4 const & perpA, hkVector4 const & perpB)
{
    m_atoms.m_transforms.m_transformA.getTranslation() = pivotA;
    m_atoms.m_transforms.m_transformB.getTranslation() = pivotB;
    hkVector4 * baseA = &m_atoms.m_transforms.m_transformA.getColumn(0);
    baseA[0] = axisA;
    baseA[0].normalize3();
    baseA[1] = perpA;
    baseA[1].normalize3();
    baseA[2].setCross(baseA[0], baseA[1]);
    hkVector4 * baseB = &m_atoms.m_transforms.m_transformB.getColumn(0);
    baseB[0] = axisB;
    baseB[0].normalize3();
    baseB[1] = perpB;
    baseB[1].normalize3();
    baseB[2].setCross(baseB[0], baseB[1]);
#line 96
    HK_ASSERT2(0x4b2bf185, isValid(), "Members of prismatic constraint inconsistent.");
}

void hkpPrismaticConstraintData::setMotor(hkpConstraintMotor * motor)
{
    if (motor)
        motor->addReference();
    if (m_atoms.m_motor.m_motor)
        m_atoms.m_motor.m_motor->removeReference();
    m_atoms.m_motor.m_motor = motor;
}

void hkpPrismaticConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpPrismaticConstraintData::getRuntimeInfo(hkBool, RuntimeInfo & info) const
{
    info.m_numSolverResults = 8;
    info.m_sizeOfExternalRuntime = sizeof(Runtime);
}

hkBool hkpPrismaticConstraintData::isValid() const
{
    return m_atoms.m_transforms.m_transformA.getRotation().isOrthonormal() &&
        m_atoms.m_transforms.m_transformB.getRotation().isOrthonormal() &&
        m_atoms.m_linLimit.m_min <= m_atoms.m_linLimit.m_max;
}

int hkpPrismaticConstraintData::getType() const
{
    return CONSTRAINT_TYPE_PRISMATIC;
}

void hkpPrismaticConstraintData::setMotorActive(hkpConstraintInstance * instance, hkBool active)
{
    m_atoms.m_motor.m_isEnabled = active;
    m_atoms.m_friction.m_isEnabled = !active;
    if (instance && instance->m_internal && instance->getRuntime())
    {
        Runtime * runtime = getRuntime(instance->getRuntime());
        runtime->m_solverResults[0].m_impulse = 0.0f;
        runtime->m_solverResults[0].m_internalSolverData = 0.0f;
        runtime->m_solverResults[1].m_impulse = 0.0f;
        runtime->m_solverResults[1].m_internalSolverData = 0.0f;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpPrismaticConstraintData::hkpPrismaticConstraintData(void);
// public: virtual hkpPrismaticConstraintData::~hkpPrismaticConstraintData(void);
// public: void hkpPrismaticConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &);
// public: void hkpPrismaticConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: void hkpPrismaticConstraintData::setMotor(class hkpConstraintMotor *);
// public: virtual void hkpPrismaticConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpPrismaticConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpPrismaticConstraintData::isValid(void) const;
// public: virtual int hkpPrismaticConstraintData::getType(void) const;
// public: void hkpPrismaticConstraintData::setMotorActive(class hkpConstraintInstance *, class hkBool);
// public: hkpPrismaticConstraintData::Atoms::Atoms(void);
// public: hkpLinConstraintAtom::hkpLinConstraintAtom(void);
// public: hkpLinLimitConstraintAtom::hkpLinLimitConstraintAtom(void);
// public: hkpAngConstraintAtom::hkpAngConstraintAtom(void);
// public: hkpLinFrictionConstraintAtom::hkpLinFrictionConstraintAtom(void);
// public: hkpLinMotorConstraintAtom::hkpLinMotorConstraintAtom(void);
// public: struct hkpConstraintAtom const * hkpPrismaticConstraintData::Atoms::getAtoms(void) const;
// public: int hkpPrismaticConstraintData::Atoms::getSizeOfAllAtoms(void) const;
// public: static struct hkpPrismaticConstraintData::Runtime * hkpPrismaticConstraintData::getRuntime(void *);

//public: hkpPrismaticConstraintData::hkpPrismaticConstraintData(void)
//{
//    mangled_ppc("??0hkpPrismaticConstraintData@@QAA@XZ");
//};

//public: virtual hkpPrismaticConstraintData::~hkpPrismaticConstraintData(void)
//{
//    mangled_ppc("??1hkpPrismaticConstraintData@@UAA@XZ");
//};

//public: void hkpPrismaticConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpPrismaticConstraintData@@QAAXABVhkTransform@@0ABVhkVector4@@1@Z");
//};

//public: void hkpPrismaticConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInBodySpace@hkpPrismaticConstraintData@@QAAXABVhkVector4@@00000@Z");
//};

//public: void hkpPrismaticConstraintData::setMotor(class hkpConstraintMotor *)
//{
//    mangled_ppc("?setMotor@hkpPrismaticConstraintData@@QAAXPAVhkpConstraintMotor@@@Z");
//};

//public: virtual void hkpPrismaticConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpPrismaticConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpPrismaticConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpPrismaticConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpPrismaticConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpPrismaticConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpPrismaticConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpPrismaticConstraintData@@UBAHXZ");
//};

//public: void hkpPrismaticConstraintData::setMotorActive(class hkpConstraintInstance *, class hkBool)
//{
//    mangled_ppc("?setMotorActive@hkpPrismaticConstraintData@@QAAXPAVhkpConstraintInstance@@VhkBool@@@Z");
//};

//public: hkpPrismaticConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpPrismaticConstraintData@@QAA@XZ");
//};

//public: hkpLinConstraintAtom::hkpLinConstraintAtom(void)
//{
//    mangled_ppc("??0hkpLinConstraintAtom@@QAA@XZ");
//};

//public: hkpLinLimitConstraintAtom::hkpLinLimitConstraintAtom(void)
//{
//    mangled_ppc("??0hkpLinLimitConstraintAtom@@QAA@XZ");
//};

//public: hkpAngConstraintAtom::hkpAngConstraintAtom(void)
//{
//    mangled_ppc("??0hkpAngConstraintAtom@@QAA@XZ");
//};

//public: hkpLinFrictionConstraintAtom::hkpLinFrictionConstraintAtom(void)
//{
//    mangled_ppc("??0hkpLinFrictionConstraintAtom@@QAA@XZ");
//};

//public: hkpLinMotorConstraintAtom::hkpLinMotorConstraintAtom(void)
//{
//    mangled_ppc("??0hkpLinMotorConstraintAtom@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpPrismaticConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpPrismaticConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpPrismaticConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpPrismaticConstraintData@@QBAHXZ");
//};

//public: static struct hkpPrismaticConstraintData::Runtime * hkpPrismaticConstraintData::getRuntime(void *)
//{
//    mangled_ppc("?getRuntime@hkpPrismaticConstraintData@@SAPAURuntime@1@PAX@Z");
//};

