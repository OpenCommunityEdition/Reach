/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpdynamics\hkpHingeLimitsData.h"

#include "havok/hkbase/hkVector4Util.h"

#define __FILE_HAVOK__ ".\\Constraint\\Chain\\HingeLimits\\hkpHingeLimitsData.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpSetLocalRotationsConstraintAtom::hkpSetLocalRotationsConstraintAtom()
    : hkpConstraintAtom(TYPE_SET_LOCAL_ROTATIONS)
{
}

hkpHingeLimitsData::hkpHingeLimitsData()
{
    m_atoms.m_rotations.m_rotationA.setIdentity();
    m_atoms.m_rotations.m_rotationB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = Atoms::AXIS_AXLE;
    m_atoms.m_angLimit.m_limitAxis = Atoms::AXIS_AXLE;
    m_atoms.m_angLimit.m_minAngle = -3.14159265f;
    m_atoms.m_angLimit.m_maxAngle = 3.14159265f;
    m_atoms.m_angLimit.m_angularLimitsTauFactor = 1.0f;
}

void hkpHingeLimitsData::setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & axis)
{
    hkVector4 perpendicular;
    hkVector4 binormal;
    hkVector4Util::calculatePerpendicularVector(axis, perpendicular);
    perpendicular.normalize3();
    binormal.setCross(axis, perpendicular);

    m_atoms.m_rotations.m_rotationA.getColumn(0).setRotatedInverseDir(bodyA.getRotation(), axis);
    m_atoms.m_rotations.m_rotationA.getColumn(1).setRotatedInverseDir(bodyA.getRotation(), perpendicular);
    m_atoms.m_rotations.m_rotationA.getColumn(2).setRotatedInverseDir(bodyA.getRotation(), binormal);

    m_atoms.m_rotations.m_rotationB.getColumn(0).setRotatedInverseDir(bodyB.getRotation(), axis);
    m_atoms.m_rotations.m_rotationB.getColumn(1).setRotatedInverseDir(bodyB.getRotation(), perpendicular);
    m_atoms.m_rotations.m_rotationB.getColumn(2).setRotatedInverseDir(bodyB.getRotation(), binormal);
#line 50
    HK_ASSERT2(0x3a0a5284, isValid(), "Members of HingeLimits constraint inconsistent after World Space constructor..");
}

void hkpHingeLimitsData::setInBodySpace(hkVector4 const & axisA, hkVector4 const & axisB, hkVector4 const & perpA, hkVector4 const & perpB)
{
    m_atoms.m_rotations.m_rotationA.getColumn(0) = axisA;
    m_atoms.m_rotations.m_rotationA.getColumn(0).normalize3();
    m_atoms.m_rotations.m_rotationA.getColumn(1) = perpA;
    m_atoms.m_rotations.m_rotationA.getColumn(1).normalize3();
    m_atoms.m_rotations.m_rotationA.getColumn(2).setCross(axisA, perpA);

    m_atoms.m_rotations.m_rotationB.getColumn(0) = axisB;
    m_atoms.m_rotations.m_rotationB.getColumn(0).normalize3();
    m_atoms.m_rotations.m_rotationB.getColumn(1) = perpB;
    m_atoms.m_rotations.m_rotationB.getColumn(1).normalize3();
    m_atoms.m_rotations.m_rotationB.getColumn(2).setCross(axisB, perpB);
#line 77
    HK_ASSERT2(0x3a0a5385, isValid(), "Members of LimitedHinge constraint inconsistent after Body Space constructor..");
}

void hkpHingeLimitsData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpHingeLimitsData::getRuntimeInfo(hkBool, RuntimeInfo & info) const
{
    info.m_numSolverResults = 3;
    info.m_sizeOfExternalRuntime = sizeof(Runtime);
}

hkBool hkpHingeLimitsData::isValid() const
{
    return m_atoms.m_rotations.m_rotationA.isOrthonormal() &&
        m_atoms.m_rotations.m_rotationB.isOrthonormal();
}

int hkpHingeLimitsData::getType() const
{
    return CONSTRAINT_TYPE_HINGE_LIMITS;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpHingeLimitsData::hkpHingeLimitsData(void);
// public: void hkpHingeLimitsData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &);
// public: void hkpHingeLimitsData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpHingeLimitsData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpHingeLimitsData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpHingeLimitsData::isValid(void) const;
// public: virtual int hkpHingeLimitsData::getType(void) const;
// public: hkpHingeLimitsData::Atoms::Atoms(void);
// public: hkpSetLocalRotationsConstraintAtom::hkpSetLocalRotationsConstraintAtom(void);
// public: struct hkpConstraintAtom const * hkpHingeLimitsData::Atoms::getAtoms(void) const;
// public: int hkpHingeLimitsData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpHingeLimitsData::hkpHingeLimitsData(void)
//{
//    mangled_ppc("??0hkpHingeLimitsData@@QAA@XZ");
//};

//public: void hkpHingeLimitsData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpHingeLimitsData@@QAAXABVhkTransform@@0ABVhkVector4@@@Z");
//};

//public: void hkpHingeLimitsData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInBodySpace@hkpHingeLimitsData@@QAAXABVhkVector4@@000@Z");
//};

//public: virtual void hkpHingeLimitsData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpHingeLimitsData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpHingeLimitsData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpHingeLimitsData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpHingeLimitsData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpHingeLimitsData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpHingeLimitsData::getType(void) const
//{
//    mangled_ppc("?getType@hkpHingeLimitsData@@UBAHXZ");
//};

//public: hkpHingeLimitsData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpHingeLimitsData@@QAA@XZ");
//};

//public: hkpSetLocalRotationsConstraintAtom::hkpSetLocalRotationsConstraintAtom(void)
//{
//    mangled_ppc("??0hkpSetLocalRotationsConstraintAtom@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpHingeLimitsData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpHingeLimitsData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpHingeLimitsData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpHingeLimitsData@@QBAHXZ");
//};

