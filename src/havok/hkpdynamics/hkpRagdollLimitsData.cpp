/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpdynamics\hkpRagdollLimitsData.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkVector4Util.h"
#include <stddef.h>

#define __FILE_HAVOK__ ".\\Constraint\\Chain\\RagdollLimits\\hkpRagdollLimitsData.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpRagdollLimitsData::hkpRagdollLimitsData()
{
    m_atoms.m_rotations.m_rotationA.setIdentity();
    m_atoms.m_rotations.m_rotationB.setIdentity();
    m_atoms.m_twistLimit.m_twistAxis = Atoms::AXIS_TWIST;
    m_atoms.m_twistLimit.m_refAxis = Atoms::AXIS_PLANES;
    m_atoms.m_twistLimit.m_minAngle = -0.5236f;
    m_atoms.m_twistLimit.m_maxAngle = 0.5236f;
    m_atoms.m_twistLimit.m_angularLimitsTauFactor = 0.8f;
    m_atoms.m_coneLimit.m_twistAxisInA = Atoms::AXIS_TWIST;
    m_atoms.m_coneLimit.m_refAxisInB = Atoms::AXIS_TWIST;
    m_atoms.m_coneLimit.m_angleMeasurementMode = hkpConeLimitConstraintAtom::ZERO_WHEN_VECTORS_ALIGNED;
    m_atoms.m_coneLimit.m_minAngle = -100.0f;
    m_atoms.m_coneLimit.m_maxAngle = 1.0f;
    m_atoms.m_coneLimit.m_angularLimitsTauFactor = 0.8f;
    setConeLimitStabilization(true);
    m_atoms.m_planesLimit.m_twistAxisInA = Atoms::AXIS_TWIST;
    m_atoms.m_planesLimit.m_refAxisInB = Atoms::AXIS_PLANES;
    m_atoms.m_planesLimit.m_angleMeasurementMode = hkpConeLimitConstraintAtom::ZERO_WHEN_VECTORS_PERPENDICULAR;
    m_atoms.m_planesLimit.m_minAngle = -0.025f;
    m_atoms.m_planesLimit.m_maxAngle = 0.025f;
    m_atoms.m_planesLimit.m_angularLimitsTauFactor = 0.8f;
}

void hkpRagdollLimitsData::setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & twistAxisW, hkVector4 const & planeAxisW)
{
#line 49
    HK_ASSERT2(0x51e44d43, hkMath::equal( twistAxisW.dot3(planeAxisW), 0.0f), "twistAxisW && planeAxisW shoudl be perpendicular");
    {
        hkVector4 constraintBaseInW[3];
        constraintBaseInW[0] = twistAxisW;
        constraintBaseInW[0].normalize3();
        constraintBaseInW[1] = planeAxisW;
        constraintBaseInW[1].normalize3();
        constraintBaseInW[2].setCross(constraintBaseInW[0], constraintBaseInW[1]);
        hkVector4Util::rotateInversePoints(bodyA.getRotation(), constraintBaseInW, 3, &m_atoms.m_rotations.m_rotationA.getColumn(0));
        hkVector4Util::rotateInversePoints(bodyB.getRotation(), constraintBaseInW, 3, &m_atoms.m_rotations.m_rotationB.getColumn(0));
    }
#line 63
    HK_ASSERT2(0xadea65ff, isValid(), "Members of ragdoll constraint inconsistent.");
}

void hkpRagdollLimitsData::setInBodySpace(hkVector4 const & planeAxisA, hkVector4 const & planeAxisB, hkVector4 const & twistAxisA, hkVector4 const & twistAxisB)
{
    hkVector4 * baseA = &m_atoms.m_rotations.m_rotationA.getColumn(0);
    baseA[0] = twistAxisA;
    baseA[0].normalize3();
    baseA[1] = planeAxisA;
    baseA[1].normalize3();
    baseA[2].setCross(baseA[0], baseA[1]);
    hkVector4 * baseB = &m_atoms.m_rotations.m_rotationB.getColumn(0);
    baseB[0] = twistAxisB;
    baseB[0].normalize3();
    baseB[1] = planeAxisB;
    baseB[1].normalize3();
    baseB[2].setCross(baseB[0], baseB[1]);
#line 85
    HK_ASSERT2(0xadea65fa, isValid(), "Members of ragdoll constraint inconsistent.");
}

void hkpRagdollLimitsData::setConeLimitStabilization(hkBool enabled)
{
    // The atom stores the byte offset relative to the cone solver result.
    enum { SOLVER_RESULT_CONE = 1, RUNTIME_ALIGNMENT = __alignof(hkVector4) };
    int memOffset = offsetof(Runtime, m_coneAngleOffset) -
        (reinterpret_cast<int>(&reinterpret_cast<Runtime *>(RUNTIME_ALIGNMENT)->m_solverResults[SOLVER_RESULT_CONE]) - RUNTIME_ALIGNMENT);
#line 127
    HK_ASSERT2(0xad8755aa, memOffset == (memOffset & 0xff), "Offset doesn't fit into hkUint8.");
    m_atoms.m_coneLimit.m_memOffsetToAngleOffset = static_cast<hkUint8>(enabled * memOffset);
}

void hkpRagdollLimitsData::getConstraintFrameA(hkMatrix3 & frame) const
{
    frame = m_atoms.m_rotations.m_rotationA;
}

void hkpRagdollLimitsData::getConstraintFrameB(hkMatrix3 & frame) const
{
    frame = m_atoms.m_rotations.m_rotationB;
}

void hkpRagdollLimitsData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpRagdollLimitsData::getRuntimeInfo(hkBool, RuntimeInfo & info) const
{
    info.m_numSolverResults = 3;
    info.m_sizeOfExternalRuntime = sizeof(Runtime);
}

hkBool hkpRagdollLimitsData::isValid() const
{
    hkBool valid = true;
    valid = valid && m_atoms.m_rotations.m_rotationA.isOrthonormal();
    valid = valid && m_atoms.m_rotations.m_rotationB.isOrthonormal();
    valid = valid && m_atoms.m_coneLimit.m_minAngle == -100.0f;
    valid = valid && m_atoms.m_coneLimit.m_maxAngle >= 0.0f;
    valid = valid && m_atoms.m_coneLimit.m_maxAngle < 3.14159265f;
    valid = valid && m_atoms.m_planesLimit.m_minAngle <= m_atoms.m_planesLimit.m_maxAngle;
    valid = valid && m_atoms.m_twistLimit.m_minAngle <= m_atoms.m_twistLimit.m_maxAngle;
    return valid;
}

int hkpRagdollLimitsData::getType() const
{
    return CONSTRAINT_TYPE_RAGDOLL_LIMITS;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpRagdollLimitsData::hkpRagdollLimitsData(void);
// public: void hkpRagdollLimitsData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &);
// public: void hkpRagdollLimitsData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpRagdollLimitsData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpRagdollLimitsData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpRagdollLimitsData::isValid(void) const;
// public: void hkpRagdollLimitsData::setConeLimitStabilization(class hkBool);
// public: void hkpRagdollLimitsData::getConstraintFrameA(class hkMatrix3&) const;
// public: void hkpRagdollLimitsData::getConstraintFrameB(class hkMatrix3&) const;
// public: virtual int hkpRagdollLimitsData::getType(void) const;
// public: hkpRagdollLimitsData::Atoms::Atoms(void);
// public: struct hkpConstraintAtom const * hkpRagdollLimitsData::Atoms::getAtoms(void) const;
// public: int hkpRagdollLimitsData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpRagdollLimitsData::hkpRagdollLimitsData(void)
//{
//    mangled_ppc("??0hkpRagdollLimitsData@@QAA@XZ");
//};

//public: void hkpRagdollLimitsData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpRagdollLimitsData@@QAAXABVhkTransform@@0ABVhkVector4@@1@Z");
//};

//public: void hkpRagdollLimitsData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInBodySpace@hkpRagdollLimitsData@@QAAXABVhkVector4@@000@Z");
//};

//public: virtual void hkpRagdollLimitsData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpRagdollLimitsData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpRagdollLimitsData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpRagdollLimitsData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpRagdollLimitsData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpRagdollLimitsData@@UBA?AVhkBool@@XZ");
//};

//public: void hkpRagdollLimitsData::setConeLimitStabilization(class hkBool)
//{
//    mangled_ppc("?setConeLimitStabilization@hkpRagdollLimitsData@@QAAXVhkBool@@@Z");
//};

//public: void hkpRagdollLimitsData::getConstraintFrameA(class hkMatrix3&) const
//{
//    mangled_ppc("?getConstraintFrameA@hkpRagdollLimitsData@@QBAXAAVhkMatrix3@@@Z");
//};

//public: void hkpRagdollLimitsData::getConstraintFrameB(class hkMatrix3&) const
//{
//    mangled_ppc("?getConstraintFrameB@hkpRagdollLimitsData@@QBAXAAVhkMatrix3@@@Z");
//};

//public: virtual int hkpRagdollLimitsData::getType(void) const
//{
//    mangled_ppc("?getType@hkpRagdollLimitsData@@UBAHXZ");
//};

//public: hkpRagdollLimitsData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpRagdollLimitsData@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpRagdollLimitsData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpRagdollLimitsData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpRagdollLimitsData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpRagdollLimitsData@@QBAHXZ");
//};

