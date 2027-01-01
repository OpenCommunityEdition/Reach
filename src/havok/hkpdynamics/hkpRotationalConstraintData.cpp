/* ---------- headers */

#include "havok\hkpdynamics\hkpRotationalConstraintData.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpRotationalConstraintData::hkpRotationalConstraintData()
{
    m_atoms.m_rotations.m_rotationA.setIdentity();
    m_atoms.m_rotations.m_rotationB.setIdentity();
    m_atoms.m_ang.m_firstConstrainedAxis = 0;
    m_atoms.m_ang.m_numConstrainedAxes = 3;
}

void hkpRotationalConstraintData::setInWorldSpace(hkQuaternion const & rotationA, hkQuaternion const & rotationB)
{
    m_atoms.m_rotations.m_rotationA.set(rotationA);
    m_atoms.m_rotations.m_rotationB.set(rotationB);
}

void hkpRotationalConstraintData::setInBodySpace(hkQuaternion const & rotationB)
{
    m_atoms.m_rotations.m_rotationA.setIdentity();
    m_atoms.m_rotations.m_rotationB.set(rotationB);
}

void hkpRotationalConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpRotationalConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    if (wantRuntime)
    {
        info.m_numSolverResults = 3;
        info.m_sizeOfExternalRuntime = sizeof(Runtime);
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

hkBool hkpRotationalConstraintData::isValid() const
{
    return m_atoms.m_rotations.m_rotationA.isOrthonormal() &&
        m_atoms.m_rotations.m_rotationB.isOrthonormal();
}

int hkpRotationalConstraintData::getType() const
{
    return CONSTRAINT_TYPE_ROTATIONAL;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpRotationalConstraintData::hkpRotationalConstraintData(void);
// public: void hkpRotationalConstraintData::setInWorldSpace(class hkQuaternion const &, class hkQuaternion const &);
// public: void hkpRotationalConstraintData::setInBodySpace(class hkQuaternion const &);
// public: virtual void hkpRotationalConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpRotationalConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpRotationalConstraintData::isValid(void) const;
// public: virtual int hkpRotationalConstraintData::getType(void) const;
// public: hkpRotationalConstraintData::Atoms::Atoms(void);
// public: struct hkpConstraintAtom const * hkpRotationalConstraintData::Atoms::getAtoms(void) const;
// public: int hkpRotationalConstraintData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpRotationalConstraintData::hkpRotationalConstraintData(void)
//{
//    mangled_ppc("??0hkpRotationalConstraintData@@QAA@XZ");
//};

//public: void hkpRotationalConstraintData::setInWorldSpace(class hkQuaternion const &, class hkQuaternion const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpRotationalConstraintData@@QAAXABVhkQuaternion@@0@Z");
//};

//public: void hkpRotationalConstraintData::setInBodySpace(class hkQuaternion const &)
//{
//    mangled_ppc("?setInBodySpace@hkpRotationalConstraintData@@QAAXABVhkQuaternion@@@Z");
//};

//public: virtual void hkpRotationalConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpRotationalConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpRotationalConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpRotationalConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpRotationalConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpRotationalConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpRotationalConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpRotationalConstraintData@@UBAHXZ");
//};

//public: hkpRotationalConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpRotationalConstraintData@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpRotationalConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpRotationalConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpRotationalConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpRotationalConstraintData@@QBAHXZ");
//};

