/* ---------- headers */

#include "havok\hkpdynamics\hkpStiffSpringConstraintData.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpStiffSpringConstraintData::hkpStiffSpringConstraintData()
{
    m_atoms.m_pivots.m_translationA.setZero4();
    m_atoms.m_pivots.m_translationB.setZero4();
    m_atoms.m_spring.m_length = 0.0f;
}

hkpStiffSpringConstraintAtom::hkpStiffSpringConstraintAtom()
    : hkpConstraintAtom(TYPE_STIFF_SPRING)
{
}

void hkpStiffSpringConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpStiffSpringConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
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

hkBool hkpStiffSpringConstraintData::isValid() const
{
    return m_atoms.m_spring.m_length > 0.0f;
}

int hkpStiffSpringConstraintData::getType() const
{
    return 8;
}

hkpStiffSpringConstraintData::Atoms::Atoms()
{
}

hkpConstraintAtom const * hkpStiffSpringConstraintData::Atoms::getAtoms() const
{
    return &m_pivots;
}

int hkpStiffSpringConstraintData::Atoms::getSizeOfAllAtoms() const
{
    return hkGetByteOffsetInt(this, &m_spring + 1);
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpStiffSpringConstraintData::hkpStiffSpringConstraintData(void);
// public: virtual void hkpStiffSpringConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpStiffSpringConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpStiffSpringConstraintData::isValid(void) const;
// public: virtual int hkpStiffSpringConstraintData::getType(void) const;
// public: hkpStiffSpringConstraintData::Atoms::Atoms(void);
// public: hkpStiffSpringConstraintAtom::hkpStiffSpringConstraintAtom(void);
// public: struct hkpConstraintAtom const * hkpStiffSpringConstraintData::Atoms::getAtoms(void) const;
// public: int hkpStiffSpringConstraintData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpStiffSpringConstraintData::hkpStiffSpringConstraintData(void)
//{
//    mangled_ppc("??0hkpStiffSpringConstraintData@@QAA@XZ");
//};

//public: virtual void hkpStiffSpringConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpStiffSpringConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpStiffSpringConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpStiffSpringConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpStiffSpringConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpStiffSpringConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpStiffSpringConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpStiffSpringConstraintData@@UBAHXZ");
//};

//public: hkpStiffSpringConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpStiffSpringConstraintData@@QAA@XZ");
//};

//public: hkpStiffSpringConstraintAtom::hkpStiffSpringConstraintAtom(void)
//{
//    mangled_ppc("??0hkpStiffSpringConstraintAtom@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpStiffSpringConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpStiffSpringConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpStiffSpringConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpStiffSpringConstraintData@@QBAHXZ");
//};

