/* ---------- headers */

#include "havok\hkpdynamics\hkpRagdollConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const AxisItems[] =
{
    { hkpRagdollConstraintData::Atoms::AXIS_TWIST, "AXIS_TWIST" },
    { hkpRagdollConstraintData::Atoms::AXIS_PLANES, "AXIS_PLANES" },
    { hkpRagdollConstraintData::Atoms::AXIS_CROSS_PRODUCT, "AXIS_CROSS_PRODUCT" }
};

static hkInternalClassEnum const hkpRagdollConstraintDataAtomsEnums[] =
{
    { "Axis", AxisItems, 3, 0, 0 }
};

hkClassEnum const * hkpRagdollConstraintDataAtomsAxisEnum = reinterpret_cast<hkClassEnum const *>(hkpRagdollConstraintDataAtomsEnums);

static hkInternalClassMember const hkpRagdollConstraintDataAtomsClass_Members[] =
{
    { "transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollConstraintData::Atoms, m_transforms), 0 },
    { "ragdollMotors", &hkpRagdollMotorConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollConstraintData::Atoms, m_ragdollMotors), 0 },
    { "angFriction", &hkpAngFrictionConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollConstraintData::Atoms, m_angFriction), 0 },
    { "twistLimit", &hkpTwistLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollConstraintData::Atoms, m_twistLimit), 0 },
    { "coneLimit", &hkpConeLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollConstraintData::Atoms, m_coneLimit), 0 },
    { "planesLimit", &hkpConeLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollConstraintData::Atoms, m_planesLimit), 0 },
    { "ballSocket", &hkpBallSocketConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollConstraintData::Atoms, m_ballSocket), 0 }
};

hkClass const hkpRagdollConstraintDataAtomsClass(
    "hkpRagdollConstraintDataAtoms", 0, sizeof(hkpRagdollConstraintData::Atoms), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpRagdollConstraintDataAtomsEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpRagdollConstraintDataAtomsClass_Members), 7,
    0, 0, 0, 0);

hkClass const & hkpRagdollConstraintData::Atoms::staticClass()
{
    return hkpRagdollConstraintDataAtomsClass;
}

void finishLoadedObjecthkpRagdollConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRagdollConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpRagdollConstraintDataAtoms(void * object)
{
    static_cast<hkpRagdollConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpRagdollConstraintDataAtomsTypeInfo("hkpRagdollConstraintDataAtoms", finishLoadedObjecthkpRagdollConstraintDataAtoms, cleanupLoadedObjecthkpRagdollConstraintDataAtoms, 0);

static hkInternalClassEnumItem const MotorIndexItems[] =
{
    { hkpRagdollConstraintData::MOTOR_TWIST, "MOTOR_TWIST" },
    { hkpRagdollConstraintData::MOTOR_PLANE, "MOTOR_PLANE" },
    { hkpRagdollConstraintData::MOTOR_CONE, "MOTOR_CONE" }
};

static hkInternalClassEnum const hkpRagdollConstraintDataEnums[] =
{
    { "MotorIndex", MotorIndexItems, 3, 0, 0 }
};

hkClassEnum const * hkpRagdollConstraintDataMotorIndexEnum = reinterpret_cast<hkClassEnum const *>(hkpRagdollConstraintDataEnums);

static hkInternalClassMember const hkpRagdollConstraintDataClass_Members[] =
{
    { "atoms", &hkpRagdollConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpRagdollConstraintData, m_atoms), 0 }
};

hkClass const hkpRagdollConstraintDataClass(
    "hkpRagdollConstraintData", &hkpConstraintDataClass, sizeof(hkpRagdollConstraintData), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpRagdollConstraintDataEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpRagdollConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpRagdollConstraintData::staticClass()
{
    return hkpRagdollConstraintDataClass;
}

void finishLoadedObjecthkpRagdollConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRagdollConstraintData(flag);
}

void cleanupLoadedObjecthkpRagdollConstraintData(void * object)
{
    static_cast<hkpRagdollConstraintData *>(object)->~hkpRagdollConstraintData();
}

void const * getVtablehkpRagdollConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpRagdollConstraintData)];
    } storage;
    new (storage.bytes) hkpRagdollConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpRagdollConstraintDataTypeInfo("hkpRagdollConstraintData", finishLoadedObjecthkpRagdollConstraintData, cleanupLoadedObjecthkpRagdollConstraintData, getVtablehkpRagdollConstraintData());

/* ---------- reverse engineering */

// const hkpRagdollConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpRagdollConstraintData@@6B@"
// hkpRagdollConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRagdollConstraintData@@8"
// hkpRagdollConstraintData::`RTTI Base Class Array'; // "??_R2hkpRagdollConstraintData@@8"
// hkpRagdollConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRagdollConstraintData@@8"
// class hkClassEnum const *const hkpRagdollConstraintDataMotorIndexEnum; // "?hkpRagdollConstraintDataMotorIndexEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkpRagdollConstraintDataAtomsAxisEnum; // "?hkpRagdollConstraintDataAtomsAxisEnum@@3PBVhkClassEnum@@B"
// class hkpRagdollConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpRagdollConstraintData@@@8"
// class hkClass const hkpRagdollConstraintDataAtomsClass; // "?hkpRagdollConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRagdollConstraintDataAtomsTypeInfo; // "?hkpRagdollConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpRagdollConstraintDataClass; // "?hkpRagdollConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRagdollConstraintDataTypeInfo; // "?hkpRagdollConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpRagdollConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpRagdollConstraintData::staticClass(void);
// void finishLoadedObjecthkpRagdollConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpRagdollConstraintDataAtoms(void *);
// void finishLoadedObjecthkpRagdollConstraintData(void *, int);
// void cleanupLoadedObjecthkpRagdollConstraintData(void *);
// void const * getVtablehkpRagdollConstraintData(void);
// public: static void * hkpRagdollConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpRagdollConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpRagdollConstraintData::hkpRagdollConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400D668;

//public: static class hkClass const & hkpRagdollConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpRagdollConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpRagdollConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpRagdollConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpRagdollConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRagdollConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRagdollConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRagdollConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpRagdollConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRagdollConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRagdollConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRagdollConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpRagdollConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpRagdollConstraintData@@YAPBXXZ");
//};

//public: static void * hkpRagdollConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpRagdollConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpRagdollConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpRagdollConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpRagdollConstraintData::hkpRagdollConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpRagdollConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400D668
//{
//    mangled_ppc("merged_8400D668");
//};

