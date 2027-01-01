#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpdynamics\hkpPulleyConstraintData.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpPulleyConstraintData::hkpPulleyConstraintData()
{
    m_atoms.m_translations.m_translationA.setZero4();
    m_atoms.m_translations.m_translationB.setZero4();
    m_atoms.m_pulley.m_fixedPivotAinWorld.setZero4();
    m_atoms.m_pulley.m_fixedPivotBinWorld.setZero4();
    m_atoms.m_pulley.m_ropeLength = 0.0f;
    m_atoms.m_pulley.m_leverageOnBodyB = 1.0f;
}

hkpPulleyConstraintAtom::hkpPulleyConstraintAtom()
    : hkpConstraintAtom(TYPE_PULLEY)
{
}

void hkpPulleyConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpPulleyConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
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

hkBool hkpPulleyConstraintData::isValid() const
{
    return m_atoms.m_pulley.m_ropeLength > 0.0f && m_atoms.m_pulley.m_leverageOnBodyB > 0.0f;
}

int hkpPulleyConstraintData::getType() const
{
    return 15;
}

hkpPulleyConstraintData::Atoms::Atoms()
{
}

hkpConstraintAtom const * hkpPulleyConstraintData::Atoms::getAtoms() const
{
    return &m_translations;
}

int hkpPulleyConstraintData::Atoms::getSizeOfAllAtoms() const
{
    return hkGetByteOffsetInt(this, &m_pulley + 1);
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpPulleyConstraintData::hkpPulleyConstraintData(void);
// public: virtual void hkpPulleyConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpPulleyConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpPulleyConstraintData::isValid(void) const;
// public: virtual int hkpPulleyConstraintData::getType(void) const;
// public: hkpPulleyConstraintData::Atoms::Atoms(void);
// public: hkpPulleyConstraintAtom::hkpPulleyConstraintAtom(void);
// public: struct hkpConstraintAtom const * hkpPulleyConstraintData::Atoms::getAtoms(void) const;
// public: int hkpPulleyConstraintData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpPulleyConstraintData::hkpPulleyConstraintData(void)
//{
//    mangled_ppc("??0hkpPulleyConstraintData@@QAA@XZ");
//};

//public: virtual void hkpPulleyConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpPulleyConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpPulleyConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpPulleyConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpPulleyConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpPulleyConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpPulleyConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpPulleyConstraintData@@UBAHXZ");
//};

//public: hkpPulleyConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpPulleyConstraintData@@QAA@XZ");
//};

//public: hkpPulleyConstraintAtom::hkpPulleyConstraintAtom(void)
//{
//    mangled_ppc("??0hkpPulleyConstraintAtom@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpPulleyConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpPulleyConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpPulleyConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpPulleyConstraintData@@QBAHXZ");
//};

