/* ---------- headers */

#include "havok\hkpdynamics\hkpPrismaticConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const AxisItems[] =
{
    { hkpPrismaticConstraintData::Atoms::AXIS_SHAFT, "AXIS_SHAFT" },
    { hkpPrismaticConstraintData::Atoms::AXIS_PERP_TO_SHAFT, "AXIS_PERP_TO_SHAFT" }
};

static hkInternalClassEnum const hkpPrismaticConstraintDataAtomsEnums[] =
{
    { "Axis", AxisItems, 2, 0, 0 }
};

hkClassEnum const * hkpPrismaticConstraintDataAtomsAxisEnum = reinterpret_cast<hkClassEnum const *>(hkpPrismaticConstraintDataAtomsEnums);

static hkInternalClassMember const hkpPrismaticConstraintDataAtomsClass_Members[] =
{
    { "transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPrismaticConstraintData::Atoms, m_transforms), 0 },
    { "motor", &hkpLinMotorConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPrismaticConstraintData::Atoms, m_motor), 0 },
    { "friction", &hkpLinFrictionConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPrismaticConstraintData::Atoms, m_friction), 0 },
    { "ang", &hkpAngConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPrismaticConstraintData::Atoms, m_ang), 0 },
    { "lin0", &hkpLinConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPrismaticConstraintData::Atoms, m_lin0), 0 },
    { "lin1", &hkpLinConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPrismaticConstraintData::Atoms, m_lin1), 0 },
    { "linLimit", &hkpLinLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPrismaticConstraintData::Atoms, m_linLimit), 0 }
};

hkClass const hkpPrismaticConstraintDataAtomsClass(
    "hkpPrismaticConstraintDataAtoms", 0, sizeof(hkpPrismaticConstraintData::Atoms), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpPrismaticConstraintDataAtomsEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpPrismaticConstraintDataAtomsClass_Members), 7,
    0, 0, 0, 0);

hkClass const & hkpPrismaticConstraintData::Atoms::staticClass()
{
    return hkpPrismaticConstraintDataAtomsClass;
}

void finishLoadedObjecthkpPrismaticConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPrismaticConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpPrismaticConstraintDataAtoms(void * object)
{
    static_cast<hkpPrismaticConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpPrismaticConstraintDataAtomsTypeInfo("hkpPrismaticConstraintDataAtoms", finishLoadedObjecthkpPrismaticConstraintDataAtoms, cleanupLoadedObjecthkpPrismaticConstraintDataAtoms, 0);

static hkInternalClassMember const hkpPrismaticConstraintDataClass_Members[] =
{
    { "atoms", &hkpPrismaticConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpPrismaticConstraintData, m_atoms), 0 }
};

hkClass const hkpPrismaticConstraintDataClass(
    "hkpPrismaticConstraintData", &hkpConstraintDataClass, sizeof(hkpPrismaticConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPrismaticConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpPrismaticConstraintData::staticClass()
{
    return hkpPrismaticConstraintDataClass;
}

void finishLoadedObjecthkpPrismaticConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPrismaticConstraintData(flag);
}

void cleanupLoadedObjecthkpPrismaticConstraintData(void * object)
{
    static_cast<hkpPrismaticConstraintData *>(object)->~hkpPrismaticConstraintData();
}

void const * getVtablehkpPrismaticConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPrismaticConstraintData)];
    } storage;
    new (storage.bytes) hkpPrismaticConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPrismaticConstraintDataTypeInfo("hkpPrismaticConstraintData", finishLoadedObjecthkpPrismaticConstraintData, cleanupLoadedObjecthkpPrismaticConstraintData, getVtablehkpPrismaticConstraintData());

/* ---------- reverse engineering */

// const hkpPrismaticConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpPrismaticConstraintData@@6B@"
// hkpPrismaticConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPrismaticConstraintData@@8"
// hkpPrismaticConstraintData::`RTTI Base Class Array'; // "??_R2hkpPrismaticConstraintData@@8"
// hkpPrismaticConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPrismaticConstraintData@@8"
// class hkClassEnum const *const hkpPrismaticConstraintDataAtomsAxisEnum; // "?hkpPrismaticConstraintDataAtomsAxisEnum@@3PBVhkClassEnum@@B"
// class hkpPrismaticConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpPrismaticConstraintData@@@8"
// class hkClass const hkpPrismaticConstraintDataAtomsClass; // "?hkpPrismaticConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPrismaticConstraintDataAtomsTypeInfo; // "?hkpPrismaticConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPrismaticConstraintDataClass; // "?hkpPrismaticConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPrismaticConstraintDataTypeInfo; // "?hkpPrismaticConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPrismaticConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpPrismaticConstraintData::staticClass(void);
// void finishLoadedObjecthkpPrismaticConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpPrismaticConstraintDataAtoms(void *);
// void finishLoadedObjecthkpPrismaticConstraintData(void *, int);
// void cleanupLoadedObjecthkpPrismaticConstraintData(void *);
// void const * getVtablehkpPrismaticConstraintData(void);
// public: static void * hkpPrismaticConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpPrismaticConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpPrismaticConstraintData::hkpPrismaticConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400DE58;

//public: static class hkClass const & hkpPrismaticConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpPrismaticConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpPrismaticConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPrismaticConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPrismaticConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPrismaticConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPrismaticConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPrismaticConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpPrismaticConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPrismaticConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPrismaticConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPrismaticConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpPrismaticConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpPrismaticConstraintData@@YAPBXXZ");
//};

//public: static void * hkpPrismaticConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpPrismaticConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpPrismaticConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpPrismaticConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpPrismaticConstraintData::hkpPrismaticConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPrismaticConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400DE58
//{
//    mangled_ppc("merged_8400DE58");
//};

