/* ---------- headers */

#include "havok\hkpdynamics\hkpLimitedHingeConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const AxisItems[] =
{
    { hkpLimitedHingeConstraintData::Atoms::AXIS_AXLE, "AXIS_AXLE" },
    { hkpLimitedHingeConstraintData::Atoms::AXIS_PERP_TO_AXLE_1, "AXIS_PERP_TO_AXLE_1" },
    { hkpLimitedHingeConstraintData::Atoms::AXIS_PERP_TO_AXLE_2, "AXIS_PERP_TO_AXLE_2" }
};

static hkInternalClassEnum const hkpLimitedHingeConstraintDataAtomsEnums[] =
{
    { "Axis", AxisItems, 3, 0, 0 }
};

hkClassEnum const * hkpLimitedHingeConstraintDataAtomsAxisEnum = reinterpret_cast<hkClassEnum const *>(hkpLimitedHingeConstraintDataAtomsEnums);

static hkInternalClassMember const hkpLimitedHingeConstraintDataAtomsClass_Members[] =
{
    { "transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpLimitedHingeConstraintData::Atoms, m_transforms), 0 },
    { "angMotor", &hkpAngMotorConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpLimitedHingeConstraintData::Atoms, m_angMotor), 0 },
    { "angFriction", &hkpAngFrictionConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpLimitedHingeConstraintData::Atoms, m_angFriction), 0 },
    { "angLimit", &hkpAngLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpLimitedHingeConstraintData::Atoms, m_angLimit), 0 },
    { "2dAng", &hkp2dAngConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpLimitedHingeConstraintData::Atoms, m_2dAng), 0 },
    { "ballSocket", &hkpBallSocketConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpLimitedHingeConstraintData::Atoms, m_ballSocket), 0 }
};

hkClass const hkpLimitedHingeConstraintDataAtomsClass(
    "hkpLimitedHingeConstraintDataAtoms", 0, sizeof(hkpLimitedHingeConstraintData::Atoms), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpLimitedHingeConstraintDataAtomsEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpLimitedHingeConstraintDataAtomsClass_Members), 6,
    0, 0, 0, 0);

hkClass const & hkpLimitedHingeConstraintData::Atoms::staticClass()
{
    return hkpLimitedHingeConstraintDataAtomsClass;
}

void finishLoadedObjecthkpLimitedHingeConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLimitedHingeConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms(void * object)
{
    static_cast<hkpLimitedHingeConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpLimitedHingeConstraintDataAtomsTypeInfo("hkpLimitedHingeConstraintDataAtoms", finishLoadedObjecthkpLimitedHingeConstraintDataAtoms, cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms, 0);

static hkInternalClassMember const hkpLimitedHingeConstraintDataClass_Members[] =
{
    { "atoms", &hkpLimitedHingeConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpLimitedHingeConstraintData, m_atoms), 0 }
};

hkClass const hkpLimitedHingeConstraintDataClass(
    "hkpLimitedHingeConstraintData", &hkpConstraintDataClass, sizeof(hkpLimitedHingeConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpLimitedHingeConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpLimitedHingeConstraintData::staticClass()
{
    return hkpLimitedHingeConstraintDataClass;
}

void finishLoadedObjecthkpLimitedHingeConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLimitedHingeConstraintData(flag);
}

void cleanupLoadedObjecthkpLimitedHingeConstraintData(void * object)
{
    static_cast<hkpLimitedHingeConstraintData *>(object)->~hkpLimitedHingeConstraintData();
}

void const * getVtablehkpLimitedHingeConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpLimitedHingeConstraintData)];
    } storage;
    new (storage.bytes) hkpLimitedHingeConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpLimitedHingeConstraintDataTypeInfo("hkpLimitedHingeConstraintData", finishLoadedObjecthkpLimitedHingeConstraintData, cleanupLoadedObjecthkpLimitedHingeConstraintData, getVtablehkpLimitedHingeConstraintData());

/* ---------- reverse engineering */

// const hkpLimitedHingeConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpLimitedHingeConstraintData@@6B@"
// hkpLimitedHingeConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpLimitedHingeConstraintData@@8"
// hkpLimitedHingeConstraintData::`RTTI Base Class Array'; // "??_R2hkpLimitedHingeConstraintData@@8"
// hkpLimitedHingeConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpLimitedHingeConstraintData@@8"
// class hkClassEnum const *const hkpLimitedHingeConstraintDataAtomsAxisEnum; // "?hkpLimitedHingeConstraintDataAtomsAxisEnum@@3PBVhkClassEnum@@B"
// class hkpLimitedHingeConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpLimitedHingeConstraintData@@@8"
// class hkClass const hkpLimitedHingeConstraintDataAtomsClass; // "?hkpLimitedHingeConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpLimitedHingeConstraintDataAtomsTypeInfo; // "?hkpLimitedHingeConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpLimitedHingeConstraintDataClass; // "?hkpLimitedHingeConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpLimitedHingeConstraintDataTypeInfo; // "?hkpLimitedHingeConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpLimitedHingeConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpLimitedHingeConstraintData::staticClass(void);
// void finishLoadedObjecthkpLimitedHingeConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms(void *);
// void finishLoadedObjecthkpLimitedHingeConstraintData(void *, int);
// void cleanupLoadedObjecthkpLimitedHingeConstraintData(void *);
// void const * getVtablehkpLimitedHingeConstraintData(void);
// public: static void * hkpLimitedHingeConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpLimitedHingeConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpLimitedHingeConstraintData::hkpLimitedHingeConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400E770;

//public: static class hkClass const & hkpLimitedHingeConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpLimitedHingeConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpLimitedHingeConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpLimitedHingeConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpLimitedHingeConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpLimitedHingeConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpLimitedHingeConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpLimitedHingeConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpLimitedHingeConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpLimitedHingeConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpLimitedHingeConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpLimitedHingeConstraintData@@YAPBXXZ");
//};

//public: static void * hkpLimitedHingeConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpLimitedHingeConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpLimitedHingeConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpLimitedHingeConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpLimitedHingeConstraintData::hkpLimitedHingeConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpLimitedHingeConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400E770
//{
//    mangled_ppc("merged_8400E770");
//};

