/* ---------- headers */

#include "havok\hkpdynamics\hkpHingeConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const AxisItems[] =
{
    { hkpHingeConstraintData::Atoms::AXIS_AXLE, "AXIS_AXLE" }
};

static hkInternalClassEnum const hkpHingeConstraintDataAtomsEnums[] =
{
    { "Axis", AxisItems, 1, 0, 0 }
};

hkClassEnum const * hkpHingeConstraintDataAtomsAxisEnum = reinterpret_cast<hkClassEnum const *>(hkpHingeConstraintDataAtomsEnums);

static hkInternalClassMember const hkpHingeConstraintDataAtomsClass_Members[] =
{
    { "transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpHingeConstraintData::Atoms, m_transforms), 0 },
    { "2dAng", &hkp2dAngConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpHingeConstraintData::Atoms, m_2dAng), 0 },
    { "ballSocket", &hkpBallSocketConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpHingeConstraintData::Atoms, m_ballSocket), 0 }
};

hkClass const hkpHingeConstraintDataAtomsClass(
    "hkpHingeConstraintDataAtoms", 0, sizeof(hkpHingeConstraintData::Atoms), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpHingeConstraintDataAtomsEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpHingeConstraintDataAtomsClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpHingeConstraintData::Atoms::staticClass()
{
    return hkpHingeConstraintDataAtomsClass;
}

void finishLoadedObjecthkpHingeConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpHingeConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpHingeConstraintDataAtoms(void * object)
{
    static_cast<hkpHingeConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpHingeConstraintDataAtomsTypeInfo("hkpHingeConstraintDataAtoms", finishLoadedObjecthkpHingeConstraintDataAtoms, cleanupLoadedObjecthkpHingeConstraintDataAtoms, 0);

static hkInternalClassMember const hkpHingeConstraintDataClass_Members[] =
{
    { "atoms", &hkpHingeConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpHingeConstraintData, m_atoms), 0 }
};

hkClass const hkpHingeConstraintDataClass(
    "hkpHingeConstraintData", &hkpConstraintDataClass, sizeof(hkpHingeConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpHingeConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpHingeConstraintData::staticClass()
{
    return hkpHingeConstraintDataClass;
}

void finishLoadedObjecthkpHingeConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpHingeConstraintData(flag);
}

void cleanupLoadedObjecthkpHingeConstraintData(void * object)
{
    static_cast<hkpHingeConstraintData *>(object)->~hkpHingeConstraintData();
}

void const * getVtablehkpHingeConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpHingeConstraintData)];
    } storage;
    new (storage.bytes) hkpHingeConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpHingeConstraintDataTypeInfo("hkpHingeConstraintData", finishLoadedObjecthkpHingeConstraintData, cleanupLoadedObjecthkpHingeConstraintData, getVtablehkpHingeConstraintData());

/* ---------- reverse engineering */

// const hkpHingeConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpHingeConstraintData@@6B@"
// hkpHingeConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpHingeConstraintData@@8"
// hkpHingeConstraintData::`RTTI Base Class Array'; // "??_R2hkpHingeConstraintData@@8"
// hkpHingeConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpHingeConstraintData@@8"
// class hkClassEnum const *const hkpHingeConstraintDataAtomsAxisEnum; // "?hkpHingeConstraintDataAtomsAxisEnum@@3PBVhkClassEnum@@B"
// class hkpHingeConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpHingeConstraintData@@@8"
// class hkClass const hkpHingeConstraintDataAtomsClass; // "?hkpHingeConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpHingeConstraintDataAtomsTypeInfo; // "?hkpHingeConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpHingeConstraintDataClass; // "?hkpHingeConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpHingeConstraintDataTypeInfo; // "?hkpHingeConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpHingeConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpHingeConstraintData::staticClass(void);
// void finishLoadedObjecthkpHingeConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpHingeConstraintDataAtoms(void *);
// void finishLoadedObjecthkpHingeConstraintData(void *, int);
// void cleanupLoadedObjecthkpHingeConstraintData(void *);
// void const * getVtablehkpHingeConstraintData(void);
// public: static void * hkpHingeConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpHingeConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpHingeConstraintData::hkpHingeConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400EDD8;
// public: virtual hkpHingeConstraintData::~hkpHingeConstraintData(void);

//public: static class hkClass const & hkpHingeConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpHingeConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpHingeConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpHingeConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpHingeConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpHingeConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpHingeConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpHingeConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpHingeConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpHingeConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpHingeConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpHingeConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpHingeConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpHingeConstraintData@@YAPBXXZ");
//};

//public: static void * hkpHingeConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpHingeConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpHingeConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpHingeConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpHingeConstraintData::hkpHingeConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpHingeConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400EDD8
//{
//    mangled_ppc("merged_8400EDD8");
//};

//public: virtual hkpHingeConstraintData::~hkpHingeConstraintData(void)
//{
//    mangled_ppc("??1hkpHingeConstraintData@@UAA@XZ");
//};

