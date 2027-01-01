/* ---------- headers */

#include "havok\hkpdynamics\hkpPointToPlaneConstraintData.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkVector4Util.h"

#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\PointToPlane\\hkpPointToPlaneConstraintData.cpp"

hkpPointToPlaneConstraintData::hkpPointToPlaneConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_lin.m_axisIndex = 0;
}

void hkpPointToPlaneConstraintData::setInWorldSpace(hkTransform const & transformA, hkTransform const & transformB, hkVector4 const & pivot, hkVector4 const & normal)
{
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(transformA, pivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(transformB, pivot);
    m_atoms.m_transforms.m_transformA.getRotation().setIdentity();

    int axisIndex = m_atoms.m_lin.m_axisIndex;
    hkVector4 * basis = &m_atoms.m_transforms.m_transformB.getColumn(0);
    basis[axisIndex].setRotatedInverseDir(transformB.getRotation(), normal);
    hkVector4Util::calculatePerpendicularVector(basis[axisIndex], basis[(axisIndex + 1) % 3]);
    basis[(axisIndex + 1) % 3].normalize3();
    basis[(axisIndex + 2) % 3].setCross(basis[axisIndex], basis[(axisIndex + 1) % 3]);

#line 42
    HK_ASSERT2(0xad7bbd76, isValid(), "Members of PointToPlane constraint inconsistent after World Space constructor..");
}

void hkpPointToPlaneConstraintData::setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, hkVector4 const & normalB)
{
    m_atoms.m_transforms.m_transformA.getTranslation() = pivotA;
    m_atoms.m_transforms.m_transformB.getTranslation() = pivotB;
    m_atoms.m_transforms.m_transformA.getRotation().setIdentity();

    int axisIndex = m_atoms.m_lin.m_axisIndex;
    hkVector4 * basis = &m_atoms.m_transforms.m_transformB.getColumn(0);
    basis[axisIndex] = normalB;
    hkVector4Util::calculatePerpendicularVector(basis[axisIndex], basis[(axisIndex + 1) % 3]);
    basis[(axisIndex + 1) % 3].normalize3();
    basis[(axisIndex + 2) % 3].setCross(basis[axisIndex], basis[(axisIndex + 1) % 3]);

#line 59
    HK_ASSERT2(0xad7bbd78, isValid(), "Members of PointToPlane constraint inconsistent after Body Space constructor..");
}

void hkpPointToPlaneConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpPointToPlaneConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    if (wantRuntime)
    {
        info.m_numSolverResults = 1;
        info.m_sizeOfExternalRuntime = 8;
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

hkBool hkpPointToPlaneConstraintData::isValid() const
{
    return m_atoms.m_transforms.m_transformA.getRotation().isOrthonormal()
        && m_atoms.m_transforms.m_transformB.getRotation().isOrthonormal();
}

int hkpPointToPlaneConstraintData::getType() const
{
    return 14;
}

hkpPointToPlaneConstraintData::Atoms::Atoms()
{
}

hkpConstraintAtom const * hkpPointToPlaneConstraintData::Atoms::getAtoms() const
{
    return &m_transforms;
}

int hkpPointToPlaneConstraintData::Atoms::getSizeOfAllAtoms() const
{
    return hkGetByteOffsetInt(this, &m_lin + 1);
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpPointToPlaneConstraintData::hkpPointToPlaneConstraintData(void);
// public: void hkpPointToPlaneConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &);
// public: void hkpPointToPlaneConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: virtual void hkpPointToPlaneConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpPointToPlaneConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpPointToPlaneConstraintData::isValid(void) const;
// public: virtual int hkpPointToPlaneConstraintData::getType(void) const;
// public: hkpPointToPlaneConstraintData::Atoms::Atoms(void);
// public: struct hkpConstraintAtom const * hkpPointToPlaneConstraintData::Atoms::getAtoms(void) const;
// public: int hkpPointToPlaneConstraintData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpPointToPlaneConstraintData::hkpPointToPlaneConstraintData(void)
//{
//    mangled_ppc("??0hkpPointToPlaneConstraintData@@QAA@XZ");
//};

//public: void hkpPointToPlaneConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpPointToPlaneConstraintData@@QAAXABVhkTransform@@0ABVhkVector4@@1@Z");
//};

//public: void hkpPointToPlaneConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInBodySpace@hkpPointToPlaneConstraintData@@QAAXABVhkVector4@@00@Z");
//};

//public: virtual void hkpPointToPlaneConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpPointToPlaneConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpPointToPlaneConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpPointToPlaneConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpPointToPlaneConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpPointToPlaneConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpPointToPlaneConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpPointToPlaneConstraintData@@UBAHXZ");
//};

//public: hkpPointToPlaneConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpPointToPlaneConstraintData@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpPointToPlaneConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpPointToPlaneConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpPointToPlaneConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpPointToPlaneConstraintData@@QBAHXZ");
//};

