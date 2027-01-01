#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpdynamics\hkpBallAndSocketConstraintData.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\BallAndSocket\\hkpBallAndSocketConstraintData.cpp"

hkpBallAndSocketConstraintData::hkpBallAndSocketConstraintData()
{
    m_atoms.m_pivots.m_translationA.setZero4();
    m_atoms.m_pivots.m_translationB.setZero4();
}

hkpSetLocalTranslationsConstraintAtom::hkpSetLocalTranslationsConstraintAtom()
    : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSLATIONS)
{
}

void hkpBallAndSocketConstraintData::setInWorldSpace(hkTransform const & transformA, hkTransform const & transformB, hkVector4 const & pivot)
{
    m_atoms.m_pivots.m_translationA.setTransformedInversePos(transformA, pivot);
    m_atoms.m_pivots.m_translationB.setTransformedInversePos(transformB, pivot);
}

void hkpBallAndSocketConstraintData::setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB)
{
    m_atoms.m_pivots.m_translationA = pivotA;
    m_atoms.m_pivots.m_translationB = pivotB;
}

void hkpBallAndSocketConstraintData::setMaxLinearImpulse(float impulse)
{
    m_atoms.m_ballSocket.m_maxImpulse = impulse;
}

float hkpBallAndSocketConstraintData::getMaxLinearImpulse() const
{
    return m_atoms.m_ballSocket.m_maxImpulse;
}

void hkpBallAndSocketConstraintData::setBodyToNotify(int bodyIdx)
{
#line 51
    HK_ASSERT2(0xad808071, bodyIdx >= 0 && bodyIdx <= 1, "Notify body index must be 0 or 1.");
    m_atoms.m_ballSocket.m_bodiesToNotify = static_cast<unsigned char>(1 << bodyIdx);
}

unsigned char hkpBallAndSocketConstraintData::getNotifiedBodyIndex() const
{
#line 58
    HK_ASSERT2(0xad809032, m_atoms.m_ballSocket.m_bodiesToNotify & 0x3, "Body to be notified not set.");
    return static_cast<unsigned char>(m_atoms.m_ballSocket.m_bodiesToNotify >> 1);
}

void hkpBallAndSocketConstraintData::getConstraintInfo(ConstraintInfo & info) const
{
    getConstraintInfoUtil(m_atoms.getAtoms(), m_atoms.getSizeOfAllAtoms(), info);
}

void hkpBallAndSocketConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    if (wantRuntime || m_atoms.m_ballSocket.m_maxImpulse != 3.40282e38f)
    {
        info.m_numSolverResults = 3;
        info.m_sizeOfExternalRuntime = 24;
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

hkBool hkpBallAndSocketConstraintData::isValid() const
{
    return true;
}

int hkpBallAndSocketConstraintData::getType() const
{
    return 0;
}

hkpBallAndSocketConstraintData::Atoms::Atoms()
{
}

hkpConstraintAtom const * hkpBallAndSocketConstraintData::Atoms::getAtoms() const
{
    return &m_pivots;
}

int hkpBallAndSocketConstraintData::Atoms::getSizeOfAllAtoms() const
{
    return hkGetByteOffsetInt(this, &m_ballSocket + 1);
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpBallAndSocketConstraintData::hkpBallAndSocketConstraintData(void);
// public: void hkpBallAndSocketConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &);
// public: void hkpBallAndSocketConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &);
// public: virtual void hkpBallAndSocketConstraintData::setMaxLinearImpulse(float);
// public: virtual float hkpBallAndSocketConstraintData::getMaxLinearImpulse(void) const;
// public: virtual void hkpBallAndSocketConstraintData::setBodyToNotify(int);
// public: virtual unsigned char hkpBallAndSocketConstraintData::getNotifiedBodyIndex(void) const;
// public: virtual void hkpBallAndSocketConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const;
// public: virtual void hkpBallAndSocketConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const;
// public: virtual class hkBool hkpBallAndSocketConstraintData::isValid(void) const;
// public: virtual int hkpBallAndSocketConstraintData::getType(void) const;
// public: hkpBallAndSocketConstraintData::Atoms::Atoms(void);
// public: hkpSetLocalTranslationsConstraintAtom::hkpSetLocalTranslationsConstraintAtom(void);
// public: struct hkpConstraintAtom const * hkpBallAndSocketConstraintData::Atoms::getAtoms(void) const;
// public: int hkpBallAndSocketConstraintData::Atoms::getSizeOfAllAtoms(void) const;

//public: hkpBallAndSocketConstraintData::hkpBallAndSocketConstraintData(void)
//{
//    mangled_ppc("??0hkpBallAndSocketConstraintData@@QAA@XZ");
//};

//public: void hkpBallAndSocketConstraintData::setInWorldSpace(class hkTransform const &, class hkTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?setInWorldSpace@hkpBallAndSocketConstraintData@@QAAXABVhkTransform@@0ABVhkVector4@@@Z");
//};

//public: void hkpBallAndSocketConstraintData::setInBodySpace(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setInBodySpace@hkpBallAndSocketConstraintData@@QAAXABVhkVector4@@0@Z");
//};

//public: virtual void hkpBallAndSocketConstraintData::setMaxLinearImpulse(float)
//{
//    mangled_ppc("?setMaxLinearImpulse@hkpBallAndSocketConstraintData@@UAAXM@Z");
//};

//public: virtual float hkpBallAndSocketConstraintData::getMaxLinearImpulse(void) const
//{
//    mangled_ppc("?getMaxLinearImpulse@hkpBallAndSocketConstraintData@@UBAMXZ");
//};

//public: virtual void hkpBallAndSocketConstraintData::setBodyToNotify(int)
//{
//    mangled_ppc("?setBodyToNotify@hkpBallAndSocketConstraintData@@UAAXH@Z");
//};

//public: virtual unsigned char hkpBallAndSocketConstraintData::getNotifiedBodyIndex(void) const
//{
//    mangled_ppc("?getNotifiedBodyIndex@hkpBallAndSocketConstraintData@@UBAEXZ");
//};

//public: virtual void hkpBallAndSocketConstraintData::getConstraintInfo(struct hkpConstraintData::ConstraintInfo &) const
//{
//    mangled_ppc("?getConstraintInfo@hkpBallAndSocketConstraintData@@UBAXAAUConstraintInfo@hkpConstraintData@@@Z");
//};

//public: virtual void hkpBallAndSocketConstraintData::getRuntimeInfo(class hkBool, struct hkpConstraintData::RuntimeInfo &) const
//{
//    mangled_ppc("?getRuntimeInfo@hkpBallAndSocketConstraintData@@UBAXVhkBool@@AAURuntimeInfo@hkpConstraintData@@@Z");
//};

//public: virtual class hkBool hkpBallAndSocketConstraintData::isValid(void) const
//{
//    mangled_ppc("?isValid@hkpBallAndSocketConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual int hkpBallAndSocketConstraintData::getType(void) const
//{
//    mangled_ppc("?getType@hkpBallAndSocketConstraintData@@UBAHXZ");
//};

//public: hkpBallAndSocketConstraintData::Atoms::Atoms(void)
//{
//    mangled_ppc("??0Atoms@hkpBallAndSocketConstraintData@@QAA@XZ");
//};

//public: hkpSetLocalTranslationsConstraintAtom::hkpSetLocalTranslationsConstraintAtom(void)
//{
//    mangled_ppc("??0hkpSetLocalTranslationsConstraintAtom@@QAA@XZ");
//};

//public: struct hkpConstraintAtom const * hkpBallAndSocketConstraintData::Atoms::getAtoms(void) const
//{
//    mangled_ppc("?getAtoms@Atoms@hkpBallAndSocketConstraintData@@QBAPBUhkpConstraintAtom@@XZ");
//};

//public: int hkpBallAndSocketConstraintData::Atoms::getSizeOfAllAtoms(void) const
//{
//    mangled_ppc("?getSizeOfAllAtoms@Atoms@hkpBallAndSocketConstraintData@@QBAHXZ");
//};

