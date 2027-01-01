/* ---------- headers */

#include "havok\hkpdynamics\hkpPointToPlaneConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpPointToPlaneConstraintDataAtomsClass_Members[] =
{
    { "transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPointToPlaneConstraintData::Atoms, m_transforms), 0 },
    { "lin", &hkpLinConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPointToPlaneConstraintData::Atoms, m_lin), 0 }
};

hkClass const hkpPointToPlaneConstraintDataAtomsClass(
    "hkpPointToPlaneConstraintDataAtoms", 0, sizeof(hkpPointToPlaneConstraintData::Atoms), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPointToPlaneConstraintDataAtomsClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpPointToPlaneConstraintData::Atoms::staticClass()
{
    return hkpPointToPlaneConstraintDataAtomsClass;
}

void finishLoadedObjecthkpPointToPlaneConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPointToPlaneConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms(void * object)
{
    static_cast<hkpPointToPlaneConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpPointToPlaneConstraintDataAtomsTypeInfo("hkpPointToPlaneConstraintDataAtoms", finishLoadedObjecthkpPointToPlaneConstraintDataAtoms, cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms, 0);

static hkInternalClassMember const hkpPointToPlaneConstraintDataClass_Members[] =
{
    { "atoms", &hkpPointToPlaneConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpPointToPlaneConstraintData, m_atoms), 0 }
};

hkClass const hkpPointToPlaneConstraintDataClass(
    "hkpPointToPlaneConstraintData", &hkpConstraintDataClass, sizeof(hkpPointToPlaneConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPointToPlaneConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpPointToPlaneConstraintData::staticClass()
{
    return hkpPointToPlaneConstraintDataClass;
}

void finishLoadedObjecthkpPointToPlaneConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPointToPlaneConstraintData(flag);
}

void cleanupLoadedObjecthkpPointToPlaneConstraintData(void * object)
{
    static_cast<hkpPointToPlaneConstraintData *>(object)->~hkpPointToPlaneConstraintData();
}

void const * getVtablehkpPointToPlaneConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPointToPlaneConstraintData)];
    } storage;
    new (storage.bytes) hkpPointToPlaneConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPointToPlaneConstraintDataTypeInfo("hkpPointToPlaneConstraintData", finishLoadedObjecthkpPointToPlaneConstraintData, cleanupLoadedObjecthkpPointToPlaneConstraintData, getVtablehkpPointToPlaneConstraintData());

/* ---------- reverse engineering */

// const hkpPointToPlaneConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpPointToPlaneConstraintData@@6B@"
// hkpPointToPlaneConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPointToPlaneConstraintData@@8"
// hkpPointToPlaneConstraintData::`RTTI Base Class Array'; // "??_R2hkpPointToPlaneConstraintData@@8"
// hkpPointToPlaneConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPointToPlaneConstraintData@@8"
// class hkpPointToPlaneConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpPointToPlaneConstraintData@@@8"
// class hkClass const hkpPointToPlaneConstraintDataAtomsClass; // "?hkpPointToPlaneConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPointToPlaneConstraintDataAtomsTypeInfo; // "?hkpPointToPlaneConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPointToPlaneConstraintDataClass; // "?hkpPointToPlaneConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPointToPlaneConstraintDataTypeInfo; // "?hkpPointToPlaneConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPointToPlaneConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpPointToPlaneConstraintData::staticClass(void);
// void finishLoadedObjecthkpPointToPlaneConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms(void *);
// void finishLoadedObjecthkpPointToPlaneConstraintData(void *, int);
// void cleanupLoadedObjecthkpPointToPlaneConstraintData(void *);
// void const * getVtablehkpPointToPlaneConstraintData(void);
// public: static void * hkpPointToPlaneConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpPointToPlaneConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpPointToPlaneConstraintData::hkpPointToPlaneConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400E2B0;
// public: virtual hkpPointToPlaneConstraintData::~hkpPointToPlaneConstraintData(void);

//public: static class hkClass const & hkpPointToPlaneConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpPointToPlaneConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpPointToPlaneConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPointToPlaneConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPointToPlaneConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPointToPlaneConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpPointToPlaneConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPointToPlaneConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPointToPlaneConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPointToPlaneConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpPointToPlaneConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpPointToPlaneConstraintData@@YAPBXXZ");
//};

//public: static void * hkpPointToPlaneConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpPointToPlaneConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpPointToPlaneConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpPointToPlaneConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpPointToPlaneConstraintData::hkpPointToPlaneConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPointToPlaneConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400E2B0
//{
//    mangled_ppc("merged_8400E2B0");
//};

//public: virtual hkpPointToPlaneConstraintData::~hkpPointToPlaneConstraintData(void)
//{
//    mangled_ppc("??1hkpPointToPlaneConstraintData@@UAA@XZ");
//};

