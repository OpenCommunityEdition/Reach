/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintData.h"

#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkRadixSort.h"

#define __FILE_HAVOK__ ".\\Constraint\\hkpConstraintData.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void hkpBallSocketConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(144, 3, 3);
}

inline void hkpStiffSpringConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(48, 1, 1);
}

inline void hkpLinConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(48, 1, 1);
}

inline void hkpLinSoftConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(64, 1, 1);
}

inline void hkpLinLimitConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(64, 1, 1);
}

inline void hkpLinFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(64, 1, 2);
}

inline void hkpLinMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(80, 1, 3);
}

inline void hkp2dAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(96, 2, 2);
}

inline void hkpAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(48 * m_numConstrainedAxes, m_numConstrainedAxes, m_numConstrainedAxes);
}

inline void hkpAngLimitConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(48, 1, 1);
}

inline void hkpConeLimitConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(48, 1, 1);
}

inline void hkpTwistLimitConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(48, 1, 1);
}

inline void hkpAngFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(48 * m_numFrictionAxes, m_numFrictionAxes, 2 * m_numFrictionAxes);
}

inline void hkpAngMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(64, 1, 3);
}

inline void hkpRagdollMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(192, 3, 9);
}

inline void hkpPulleyConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    info.add(64, 1, 1);
}

void hkpConstraintData::addInstance(hkpConstraintInstance *, void * runtime, int size) const
{
    if (runtime)
        hkString::memSet(runtime, 0, size);
}

hkpSolverResults * hkpConstraintData::getSolverResults(void * runtime)
{
    return static_cast<hkpSolverResults *>(runtime);
}

void hkpConstraintData::getConstraintInfoUtil(hkpConstraintAtom const * atoms, int size, ConstraintInfo & info)
{
    info.m_atoms = atoms;
    info.m_sizeOfAllAtoms = size;
    info.clear();
    if (atoms->m_type == hkpConstraintAtom::TYPE_CONTACT)
    {
        hkpSimpleContactConstraintAtom const * contact = static_cast<hkpSimpleContactConstraintAtom const *>(atoms);
        contact->addToConstraintInfo(info);
    }
    else
    {
        info.addHeader();
        hkpConstraintAtom const * end = hkAddByteOffsetConst<hkpConstraintAtom const>(atoms, size);
        hkpConstraintAtom const * atom = atoms;
        while (atom < end)
        {
        dispatch:
            switch (atom->m_type)
            {
            case hkpConstraintAtom::TYPE_INVALID:
                atom = reinterpret_cast<hkpConstraintAtom const *>((reinterpret_cast<hkUlong>(atom) + 15) & ~15);
                goto dispatch;
            case hkpConstraintAtom::TYPE_BALL_SOCKET:
            {
                hkpBallSocketConstraintAtom const * current = static_cast<hkpBallSocketConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_STIFF_SPRING:
            {
                hkpStiffSpringConstraintAtom const * current = static_cast<hkpStiffSpringConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_LIN:
            {
                hkpLinConstraintAtom const * current = static_cast<hkpLinConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_LIN_SOFT:
            {
                hkpLinSoftConstraintAtom const * current = static_cast<hkpLinSoftConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_LIN_LIMIT:
            {
                hkpLinLimitConstraintAtom const * current = static_cast<hkpLinLimitConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_LIN_FRICTION:
            {
                hkpLinFrictionConstraintAtom const * current = static_cast<hkpLinFrictionConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_LIN_MOTOR:
            {
                hkpLinMotorConstraintAtom const * current = static_cast<hkpLinMotorConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_2D_ANG:
            {
                hkp2dAngConstraintAtom const * current = static_cast<hkp2dAngConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_ANG:
            {
                hkpAngConstraintAtom const * current = static_cast<hkpAngConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_ANG_LIMIT:
            {
                hkpAngLimitConstraintAtom const * current = static_cast<hkpAngLimitConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_CONE_LIMIT:
            {
                hkpConeLimitConstraintAtom const * current = static_cast<hkpConeLimitConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_TWIST_LIMIT:
            {
                hkpTwistLimitConstraintAtom const * current = static_cast<hkpTwistLimitConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_ANG_FRICTION:
            {
                hkpAngFrictionConstraintAtom const * current = static_cast<hkpAngFrictionConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_ANG_MOTOR:
            {
                hkpAngMotorConstraintAtom const * current = static_cast<hkpAngMotorConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_RAGDOLL_MOTOR:
            {
                hkpRagdollMotorConstraintAtom const * current = static_cast<hkpRagdollMotorConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_PULLEY:
            {
                hkpPulleyConstraintAtom const * current = static_cast<hkpPulleyConstraintAtom const *>(atom);
                current->addToConstraintInfo(info);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_SET_LOCAL_TRANSFORMS:
            {
                hkpSetLocalTransformsConstraintAtom const * current = static_cast<hkpSetLocalTransformsConstraintAtom const *>(atom);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_SET_LOCAL_ROTATIONS:
            {
                hkpSetLocalRotationsConstraintAtom const * current = static_cast<hkpSetLocalRotationsConstraintAtom const *>(atom);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_SET_LOCAL_TRANSLATIONS:
            {
                hkpSetLocalTranslationsConstraintAtom const * current = static_cast<hkpSetLocalTranslationsConstraintAtom const *>(atom);
                atom = current->next();
                break;
            }
            case hkpConstraintAtom::TYPE_BRIDGE:
            case hkpConstraintAtom::TYPE_MODIFIER_SOFT_CONTACT:
            case hkpConstraintAtom::TYPE_MODIFIER_MASS_CHANGER:
            case hkpConstraintAtom::TYPE_MODIFIER_VISCOUS_SURFACE:
            case hkpConstraintAtom::TYPE_MODIFIER_MOVING_SURFACE:
            case hkpConstraintAtom::TYPE_MODIFIER_IGNORE:
                atom = end;
#line 120
                HK_ASSERT2(0x74890f9d, false, "What do we do here ?");
                break;
            default:
#line 125
                HK_ASSERT2(0xad67de77, 0, "Illegal atom.");
            }
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual void hkpConstraintData::addInstance(class hkpConstraintInstance *, void *, int) const;
// public: virtual class hkpSolverResults * hkpConstraintData::getSolverResults(void *);
// public: static void hkpConstraintData::getConstraintInfoUtil(struct hkpConstraintAtom const *, int, struct hkpConstraintData::ConstraintInfo &);
// public: struct hkpConstraintAtom * hkpBallSocketConstraintAtom::next(void) const;
// public: void hkpBallSocketConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpStiffSpringConstraintAtom::next(void) const;
// public: void hkpStiffSpringConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpSetLocalTransformsConstraintAtom::next(void) const;
// public: struct hkpConstraintAtom * hkpSetLocalTranslationsConstraintAtom::next(void) const;
// public: struct hkpConstraintAtom * hkpSetLocalRotationsConstraintAtom::next(void) const;
// public: void hkpLinConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpLinSoftConstraintAtom::next(void) const;
// public: void hkpLinSoftConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpLinLimitConstraintAtom::next(void) const;
// public: void hkpLinLimitConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkp2dAngConstraintAtom::next(void) const;
// public: void hkp2dAngConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpAngConstraintAtom::next(void) const;
// public: void hkpAngConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpAngLimitConstraintAtom::next(void) const;
// public: void hkpAngLimitConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpTwistLimitConstraintAtom::next(void) const;
// public: void hkpTwistLimitConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpConeLimitConstraintAtom::next(void) const;
// public: void hkpConeLimitConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpAngFrictionConstraintAtom::next(void) const;
// public: void hkpAngFrictionConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpAngMotorConstraintAtom::next(void) const;
// public: void hkpAngMotorConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpRagdollMotorConstraintAtom::next(void) const;
// public: void hkpRagdollMotorConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpLinFrictionConstraintAtom::next(void) const;
// public: void hkpLinFrictionConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpLinMotorConstraintAtom::next(void) const;
// public: void hkpLinMotorConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// public: struct hkpConstraintAtom * hkpPulleyConstraintAtom::next(void) const;
// public: void hkpPulleyConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const;
// struct hkpConstraintAtom const * hkAddByteOffsetConst<struct hkpConstraintAtom const>(struct hkpConstraintAtom const *, long);

//public: virtual void hkpConstraintData::addInstance(class hkpConstraintInstance *, void *, int) const
//{
//    mangled_ppc("?addInstance@hkpConstraintData@@UBAXPAVhkpConstraintInstance@@PAXH@Z");
//};

//public: virtual class hkpSolverResults * hkpConstraintData::getSolverResults(void *)
//{
//    mangled_ppc("?getSolverResults@hkpConstraintData@@UAAPAVhkpSolverResults@@PAX@Z");
//};

//public: static void hkpConstraintData::getConstraintInfoUtil(struct hkpConstraintAtom const *, int, struct hkpConstraintData::ConstraintInfo &)
//{
//    mangled_ppc("?getConstraintInfoUtil@hkpConstraintData@@SAXPBUhkpConstraintAtom@@HAAUConstraintInfo@1@@Z");
//};

//public: struct hkpConstraintAtom * hkpBallSocketConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpBallSocketConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpBallSocketConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpBallSocketConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpStiffSpringConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpStiffSpringConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpStiffSpringConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpStiffSpringConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpSetLocalTransformsConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpSetLocalTransformsConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: struct hkpConstraintAtom * hkpSetLocalTranslationsConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpSetLocalTranslationsConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: struct hkpConstraintAtom * hkpSetLocalRotationsConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpSetLocalRotationsConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpLinConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpLinConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpLinSoftConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpLinSoftConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpLinSoftConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpLinSoftConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpLinLimitConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpLinLimitConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpLinLimitConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpLinLimitConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkp2dAngConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkp2dAngConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkp2dAngConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkp2dAngConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpAngConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpAngConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpAngConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpAngConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpAngLimitConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpAngLimitConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpAngLimitConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpAngLimitConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpTwistLimitConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpTwistLimitConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpTwistLimitConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpTwistLimitConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpConeLimitConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpConeLimitConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpConeLimitConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpConeLimitConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpAngFrictionConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpAngFrictionConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpAngFrictionConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpAngFrictionConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpAngMotorConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpAngMotorConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpAngMotorConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpAngMotorConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpRagdollMotorConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpRagdollMotorConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpRagdollMotorConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpRagdollMotorConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpLinFrictionConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpLinFrictionConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpLinFrictionConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpLinFrictionConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpLinMotorConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpLinMotorConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpLinMotorConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpLinMotorConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//public: struct hkpConstraintAtom * hkpPulleyConstraintAtom::next(void) const
//{
//    mangled_ppc("?next@hkpPulleyConstraintAtom@@QBAPAUhkpConstraintAtom@@XZ");
//};

//public: void hkpPulleyConstraintAtom::addToConstraintInfo(struct hkpConstraintInfo &) const
//{
//    mangled_ppc("?addToConstraintInfo@hkpPulleyConstraintAtom@@QBAXAAUhkpConstraintInfo@@@Z");
//};

//struct hkpConstraintAtom const * hkAddByteOffsetConst<struct hkpConstraintAtom const>(struct hkpConstraintAtom const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@$$CBUhkpConstraintAtom@@@@YAPBUhkpConstraintAtom@@PBU0@J@Z");
//};

