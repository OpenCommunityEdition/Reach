/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpdynamics\hkpWheelConstraintData.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkVector4Util.h"

#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\Wheel\\hkpWheelConstraintData.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpLinSoftConstraintAtom::hkpLinSoftConstraintAtom() : hkpConstraintAtom(TYPE_LIN_SOFT)
{
}

hkpConstraintAtom const * hkpWheelConstraintData::Atoms::getAtoms() const
{
    return &m_suspensionBase;
}

int hkpWheelConstraintData::Atoms::getSizeOfAllAtoms() const
{
    return hkGetByteOffsetInt(this, &m_2dAng + 1);
}

hkpWheelConstraintData::hkpWheelConstraintData()
{
    m_atoms.m_lin0Limit.m_axisIndex = Atoms::AXIS_SUSPENSION;
    m_atoms.m_lin0Soft.m_axisIndex = Atoms::AXIS_SUSPENSION;
    m_atoms.m_lin1.m_axisIndex = 1;
    m_atoms.m_lin2.m_axisIndex = 2;
    m_atoms.m_lin0Limit.m_min = -0.5f;
    m_atoms.m_lin0Limit.m_max = 0.5f;
    m_atoms.m_lin0Soft.m_tau = 0.0f;
    m_atoms.m_lin0Soft.m_damping = 0.0f;
    m_atoms.m_steeringBase.m_rotationA.setIdentity();
    m_atoms.m_steeringBase.m_rotationB.setIdentity();
    m_atoms.m_suspensionBase.m_transformA.setIdentity();
    m_atoms.m_suspensionBase.m_transformB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = Atoms::AXIS_AXLE;
}

void hkpWheelConstraintData::setInWorldSpace(hkTransform const & bodyA, hkTransform const & bodyB, hkVector4 const & pivot, hkVector4 const & axleW, hkVector4 const & suspensionAxisW, hkVector4 const & steeringAxisW)
{
    hkVector4 axle;
    reinterpret_cast<__vector4 &>(axle) = reinterpret_cast<__vector4 const &>(axleW);
    axle.normalize3();
    hkVector4 steeringAxis;
    reinterpret_cast<__vector4 &>(steeringAxis) = reinterpret_cast<__vector4 const &>(steeringAxisW);
    steeringAxis.normalize3();
#line 44
    HK_ASSERT2(0x4ac33b29, hkMath::equal( axle.dot3(steeringAxis), 0), "Wheel axle and steering axis must be perpendicular.");
    {
        hkVector4 pivotOffset;
        pivotOffset.setSub4(pivot, bodyA.getTranslation());
        m_atoms.m_suspensionBase.m_transformA.getTranslation().setRotatedInverseDir(bodyA.getRotation(), pivotOffset);
    }
    {
        hkVector4 pivotOffset;
        pivotOffset.setSub4(pivot, bodyB.getTranslation());
        m_atoms.m_suspensionBase.m_transformB.getTranslation().setRotatedInverseDir(bodyB.getRotation(), pivotOffset);
    }

    m_atoms.m_suspensionBase.m_transformA.getRotation().setIdentity();
    m_atoms.m_suspensionBase.m_transformB.getColumn(0).setRotatedInverseDir(bodyB.getRotation(), suspensionAxisW);
    hkVector4Util::calculatePerpendicularVector(m_atoms.m_suspensionBase.m_transformB.getColumn(0), m_atoms.m_suspensionBase.m_transformB.getColumn(1));
    m_atoms.m_suspensionBase.m_transformB.getColumn(1).normalize3();
    m_atoms.m_suspensionBase.m_transformB.getColumn(2).setCross(m_atoms.m_suspensionBase.m_transformB.getColumn(0), m_atoms.m_suspensionBase.m_transformB.getColumn(1));

    hkVector4 * baseA = &m_atoms.m_steeringBase.m_rotationA.getColumn(0);
    hkVector4 * baseB = &m_atoms.m_steeringBase.m_rotationB.getColumn(0);
    baseA[0].setRotatedInverseDir(bodyA.getRotation(), axle);
    baseB[0].setRotatedInverseDir(bodyB.getRotation(), axle);
    reinterpret_cast<hkVector4 &>(m_initialAxleInB) = baseB[0];
    baseA[1].setRotatedInverseDir(bodyA.getRotation(), steeringAxis);
    baseB[1].setRotatedInverseDir(bodyB.getRotation(), steeringAxis);
    reinterpret_cast<hkVector4 &>(m_initialSteeringAxisInB) = baseB[1];
    baseA[2].setCross(baseA[0], baseA[1]);
    baseB[2].setCross(baseB[0], baseB[1]);
#line 79
    HK_ASSERT2(0xad8b7aaa, isValid(), "Members of wheel constraint inconsistent.");
}

void hkpWheelConstraintData::setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & axleA, hkVector4 const & axleB, hkVector4 const & suspensionAxisB, hkVector4 const & steeringAxisB)
{
    m_atoms.m_suspensionBase.m_transformA.getTranslation() = pivotA;
    m_atoms.m_suspensionBase.m_transformB.getTranslation() = pivotB;
    m_atoms.m_suspensionBase.m_transformA.getRotation().setIdentity();
    hkVector4 * susp = &m_atoms.m_suspensionBase.m_transformB.getColumn(0);
    susp[0] = suspensionAxisB;
    hkVector4Util::calculatePerpendicularVector(susp[0], susp[1]);
    susp[1].normalize3();
    susp[2].setCross(susp[0], susp[1]);

    hkVector4 * baseA = &m_atoms.m_steeringBase.m_rotationA.getColumn(0);
    hkVector4 * baseB = &m_atoms.m_steeringBase.m_rotationB.getColumn(0);
    baseA[0] = axleA;
    baseA[0].normalize3();
    baseB[0] = axleB;
    baseB[0].normalize3();
    reinterpret_cast<hkVector4 &>(m_initialAxleInB) = baseB[0];

    hkVector4Util::calculatePerpendicularVector(baseA[0], baseA[1]);
    baseA[1].normalize3();
    baseB[1] = steeringAxisB;
    baseB[1].normalize3();
    reinterpret_cast<hkVector4 &>(m_initialSteeringAxisInB) = baseB[1];
#line 113
    HK_ASSERT2(0xad78dd9a, hkMath::equal( baseB[0].dot3(baseB[1]), 0), "Wheel axle and steering axis must be perpendicular.");
    baseA[2].setCross(baseA[0], baseA[1]);
    baseB[2].setCross(baseB[0], baseB[1]);
#line 118
    HK_ASSERT2(0xad8b7aab, isValid(), "Members of wheel constraint inconsistent.");
}

void hkpWheelConstraintData::setSteeringAngle(float angle)
{
    float sinA = hkMath::sin(angle);
    float cosA = hkMath::sqrt(1.0f - sinA * sinA);
    hkVector4 perp;
    perp.setCross(reinterpret_cast<hkVector4 const &>(m_initialSteeringAxisInB), reinterpret_cast<hkVector4 const &>(m_initialAxleInB));
    hkVector4 newAxle;
    newAxle.setMul4(cosA, reinterpret_cast<hkVector4 const &>(m_initialAxleInB));
    newAxle.addMul4(sinA, perp);
    m_atoms.m_steeringBase.m_rotationB.getColumn(0) = newAxle;
    m_atoms.m_steeringBase.m_rotationB.getColumn(2).setCross(newAxle, reinterpret_cast<hkVector4 const &>(m_initialSteeringAxisInB));
}

void hkpWheelConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpWheelConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    if (wantRuntime)
    {
        info.m_numSolverResults = 6;
        info.m_sizeOfExternalRuntime = sizeof(Runtime);
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

hkBool hkpWheelConstraintData::isValid() const
{
    hkTransform const steeringA(m_atoms.m_steeringBase.m_rotationA, hkVector4::getZero());
    hkTransform const steeringB(m_atoms.m_steeringBase.m_rotationB, hkVector4::getZero());
    return m_atoms.m_suspensionBase.m_transformA.getRotation().isOrthonormal() &&
        m_atoms.m_suspensionBase.m_transformB.getRotation().isOrthonormal() &&
        steeringA.getRotation().isOrthonormal() && steeringB.getRotation().isOrthonormal() &&
        m_atoms.m_lin0Limit.m_min <= m_atoms.m_lin0Limit.m_max;
}

int hkpWheelConstraintData::getType() const
{
    return CONSTRAINT_TYPE_WHEEL;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpWheelConstraintData::hkpWheelConstraintData(void);
// public: void hkpWheelConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: void hkpWheelConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: void hkpWheelConstraintData::setSteeringAngle(float);
// public: virtual void hkpWheelConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpWheelConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpWheelConstraintData::isValid(void) const;
// public: virtual int hkpWheelConstraintData::getType(void) const;
// public: hkpWheelConstraintData::Atoms::Atoms(void);
// public: struct hkpConstraintAtom * hkpLinConstraintAtom::next(void) const;
// public: hkpLinSoftConstraintAtom::hkpLinSoftConstraintAtom(void);
// public: struct hkpConstraintAtom const * hkpWheelConstraintData::Atoms::getAtoms(void) const;
// public: int hkpWheelConstraintData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpWheelConstraintData::hkpWheelConstraintData(void)
//{
//    mangled_ppc("??0hkpWheelConstraintData@@QAA@XZ");
//};

//public: void hkpWheelConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpWheelConstraintData@@QAAXABVhkTransform@@0ABVhkVector4@@111@Z");
//};

//public: void hkpWheelConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInBodySpace@hkpWheelConstraintData@@QAAXABVhkVector4@@00000@Z");
//};

//public: void hkpWheelConstraintData::setSteeringAngle(float)
//{
//    mangled_ppc("?setSteeringAngle@hkpWheelConstraintData@@QAAXM@Z");
//};

//public: virtual void hkpWheelConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpWheelConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpWheelConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpWheelConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpWheelConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpWheelConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpWheelConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpWheelConstraintData@@UBAHXZ");
//};

//public: hkpWheelConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpWheelConstraintData@@QAA@XZ");
//};

//public: struct hkpConstraintAtom * hkpLinConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpLinConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: hkpLinSoftConstraintAtom::hkpLinSoftConstraintAtom(void)
//{
//    mangled_ppc("??0hkpLinSoftConstraintAtom@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpWheelConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpWheelConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpWheelConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpWheelConstraintData@@QBAHXZ");
//};
