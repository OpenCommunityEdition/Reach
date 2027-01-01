#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpdynamics\hkpHingeConstraintData.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkVector4Util.h"

#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\Hinge\\hkpHingeConstraintData.cpp"

hkpHingeConstraintData::hkpHingeConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = Atoms::AXIS_AXLE;
}

void hkpHingeConstraintData::setInWorldSpace(hkTransform const & transformA, hkTransform const & transformB, hkVector4 const & pivot, hkVector4 const & axis)
{
    hkVector4 perpendicular;
    hkVector4 binormal;
    hkVector4Util::calculatePerpendicularVector(axis, perpendicular);
    perpendicular.normalize3();
    binormal.setCross(axis, perpendicular);

    m_atoms.m_transforms.m_transformA.getColumn(0).setRotatedInverseDir(transformA.getRotation(), axis);
    m_atoms.m_transforms.m_transformA.getColumn(1).setRotatedInverseDir(transformA.getRotation(), perpendicular);
    m_atoms.m_transforms.m_transformA.getColumn(2).setRotatedInverseDir(transformA.getRotation(), binormal);
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(transformA, pivot);

    m_atoms.m_transforms.m_transformB.getColumn(0).setRotatedInverseDir(transformB.getRotation(), axis);
    m_atoms.m_transforms.m_transformB.getColumn(1).setRotatedInverseDir(transformB.getRotation(), perpendicular);
    m_atoms.m_transforms.m_transformB.getColumn(2).setRotatedInverseDir(transformB.getRotation(), binormal);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(transformB, pivot);

#line 46
    HK_ASSERT2(0x3a0a5292, isValid(), "Members of Hinge constraint inconsistent after World Space constructor.");
}

void hkpHingeConstraintData::setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & axisA, hkVector4 const & axisB)
{
    m_atoms.m_transforms.m_transformA.getTranslation() = pivotA;
    m_atoms.m_transforms.m_transformB.getTranslation() = pivotB;

    hkVector4 * basisA = &m_atoms.m_transforms.m_transformA.getColumn(0);
    basisA[0] = axisA;
    basisA[0].normalize3();
    hkVector4Util::calculatePerpendicularVector(basisA[0], basisA[1]);
    basisA[1].normalize3();
    basisA[2].setCross(basisA[0], basisA[1]);

    hkVector4 * basisB = &m_atoms.m_transforms.m_transformB.getColumn(0);
    basisB[0] = axisB;
    basisB[0].normalize3();
    hkVector4Util::calculatePerpendicularVector(basisB[0], basisB[1]);
    basisB[1].normalize3();
    basisB[2].setCross(basisB[0], basisB[1]);

#line 66
    HK_ASSERT2(0x3a0a5292, isValid(), "Members of Hinge constraint inconsistent after Body Space constructor..");
}

void hkpHingeConstraintData::setMaxLinearImpulse(float impulse)
{
    m_atoms.m_ballSocket.m_maxImpulse = impulse;
}

float hkpHingeConstraintData::getMaxLinearImpulse() const
{
    return m_atoms.m_ballSocket.m_maxImpulse;
}

void hkpHingeConstraintData::setBodyToNotify(int bodyIdx)
{
#line 83
    HK_ASSERT2(0xad808071, bodyIdx >= 0 && bodyIdx <= 1, "Notify body index must be 0 or 1.");
    m_atoms.m_ballSocket.m_bodiesToNotify = static_cast<unsigned char>(1 << bodyIdx);
}

unsigned char hkpHingeConstraintData::getNotifiedBodyIndex() const
{
#line 90
    HK_ASSERT2(0xad809032, m_atoms.m_ballSocket.m_bodiesToNotify & 0x3, "Body to be notified not set.");
    return static_cast<unsigned char>(m_atoms.m_ballSocket.m_bodiesToNotify >> 1);
}

void hkpHingeConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpHingeConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    if (wantRuntime)
    {
        info.m_numSolverResults = 5;
        info.m_sizeOfExternalRuntime = 40;
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

hkBool hkpHingeConstraintData::isValid() const
{
    return m_atoms.m_transforms.m_transformA.getRotation().isOrthonormal()
        && m_atoms.m_transforms.m_transformB.getRotation().isOrthonormal();
}

int hkpHingeConstraintData::getType() const
{
    return 1;
}

hkpHingeConstraintData::Atoms::Atoms()
{
}

hkpConstraintAtom const * hkpHingeConstraintData::Atoms::getAtoms() const
{
    return &m_transforms;
}

int hkpHingeConstraintData::Atoms::getSizeOfAllAtoms() const
{
    return hkGetByteOffsetInt(this, &m_ballSocket + 1);
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpHingeConstraintData::hkpHingeConstraintData(void);
// public: void hkpHingeConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &);
// public: void hkpHingeConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpHingeConstraintData::setMaxLinearImpulse(float);
// public: virtual float hkpHingeConstraintData::getMaxLinearImpulse(void) const;
// public: virtual void hkpHingeConstraintData::setBodyToNotify(int);
// public: virtual unsigned char hkpHingeConstraintData::getNotifiedBodyIndex(void) const;
// public: virtual void hkpHingeConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual void hkpHingeConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual class hkBool hkpHingeConstraintData::isValid(void) const;
// public: virtual int hkpHingeConstraintData::getType(void) const;
// public: hkpHingeConstraintData::Atoms::Atoms(void);
// public: struct hkpConstraintAtom const * hkpHingeConstraintData::Atoms::getAtoms(void) const;
// public: int hkpHingeConstraintData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpHingeConstraintData::hkpHingeConstraintData(void)
//{
//    mangled_ppc("??0hkpHingeConstraintData@@QAA@XZ");
//};

//public: void hkpHingeConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpHingeConstraintData@@QAAXABVhkTransform@@0ABVhkVector4@@1@Z");
//};

//public: void hkpHingeConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInBodySpace@hkpHingeConstraintData@@QAAXABVhkVector4@@000@Z");
//};

//public: virtual void hkpHingeConstraintData::setMaxLinearImpulse(float)
//{
//    mangled_ppc("?setMaxLinearImpulse@hkpHingeConstraintData@@UAAXM@Z");
//};

//public: virtual float hkpHingeConstraintData::getMaxLinearImpulse(void) const
//{
//    mangled_ppc("?getMaxLinearImpulse@hkpHingeConstraintData@@UBAMXZ");
//};

//public: virtual void hkpHingeConstraintData::setBodyToNotify(int)
//{
//    mangled_ppc("?setBodyToNotify@hkpHingeConstraintData@@UAAXH@Z");
//};

//public: virtual unsigned char hkpHingeConstraintData::getNotifiedBodyIndex(void) const
//{
//    mangled_ppc("?getNotifiedBodyIndex@hkpHingeConstraintData@@UBAEXZ");
//};

//public: virtual void hkpHingeConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpHingeConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpHingeConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpHingeConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpHingeConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpHingeConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpHingeConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpHingeConstraintData@@UBAHXZ");
//};

//public: hkpHingeConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpHingeConstraintData@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpHingeConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpHingeConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpHingeConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpHingeConstraintData@@QBAHXZ");
//};

