/* ---------- headers */

#include "havok\hkpdynamics\hkpStiffSpringConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpStiffSpringConstraintDataAtomsClass_Members[] =
{
    { "pivots", &hkpSetLocalTranslationsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpStiffSpringConstraintData::Atoms, m_pivots), 0 },
    { "spring", &hkpStiffSpringConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpStiffSpringConstraintData::Atoms, m_spring), 0 }
};

hkClass const hkpStiffSpringConstraintDataAtomsClass(
    "hkpStiffSpringConstraintDataAtoms", 0, sizeof(hkpStiffSpringConstraintData::Atoms), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStiffSpringConstraintDataAtomsClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpStiffSpringConstraintData::Atoms::staticClass()
{
    return hkpStiffSpringConstraintDataAtomsClass;
}

void finishLoadedObjecthkpStiffSpringConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStiffSpringConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms(void * object)
{
    static_cast<hkpStiffSpringConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpStiffSpringConstraintDataAtomsTypeInfo("hkpStiffSpringConstraintDataAtoms", finishLoadedObjecthkpStiffSpringConstraintDataAtoms, cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms, 0);

static hkInternalClassMember const hkpStiffSpringConstraintDataClass_Members[] =
{
    { "atoms", &hkpStiffSpringConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpStiffSpringConstraintData, m_atoms), 0 }
};

hkClass const hkpStiffSpringConstraintDataClass(
    "hkpStiffSpringConstraintData", &hkpConstraintDataClass, sizeof(hkpStiffSpringConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStiffSpringConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpStiffSpringConstraintData::staticClass()
{
    return hkpStiffSpringConstraintDataClass;
}

void finishLoadedObjecthkpStiffSpringConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStiffSpringConstraintData(flag);
}

void cleanupLoadedObjecthkpStiffSpringConstraintData(void * object)
{
    static_cast<hkpStiffSpringConstraintData *>(object)->~hkpStiffSpringConstraintData();
}

void const * getVtablehkpStiffSpringConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpStiffSpringConstraintData)];
    } storage;
    new (storage.bytes) hkpStiffSpringConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpStiffSpringConstraintDataTypeInfo("hkpStiffSpringConstraintData", finishLoadedObjecthkpStiffSpringConstraintData, cleanupLoadedObjecthkpStiffSpringConstraintData, getVtablehkpStiffSpringConstraintData());

/* ---------- reverse engineering */

// const hkpStiffSpringConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpStiffSpringConstraintData@@6B@"
// hkpStiffSpringConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpStiffSpringConstraintData@@8"
// hkpStiffSpringConstraintData::`RTTI Base Class Array'; // "??_R2hkpStiffSpringConstraintData@@8"
// hkpStiffSpringConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpStiffSpringConstraintData@@8"
// class hkpStiffSpringConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpStiffSpringConstraintData@@@8"
// class hkClass const hkpStiffSpringConstraintDataAtomsClass; // "?hkpStiffSpringConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStiffSpringConstraintDataAtomsTypeInfo; // "?hkpStiffSpringConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpStiffSpringConstraintDataClass; // "?hkpStiffSpringConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStiffSpringConstraintDataTypeInfo; // "?hkpStiffSpringConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpStiffSpringConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpStiffSpringConstraintData::staticClass(void);
// void finishLoadedObjecthkpStiffSpringConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms(void *);
// void finishLoadedObjecthkpStiffSpringConstraintData(void *, int);
// void cleanupLoadedObjecthkpStiffSpringConstraintData(void *);
// void const * getVtablehkpStiffSpringConstraintData(void);
// public: static void * hkpStiffSpringConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpStiffSpringConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpStiffSpringConstraintData::hkpStiffSpringConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400C558;
// public: virtual hkpStiffSpringConstraintData::~hkpStiffSpringConstraintData(void);

//public: static class hkClass const & hkpStiffSpringConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpStiffSpringConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpStiffSpringConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpStiffSpringConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpStiffSpringConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStiffSpringConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpStiffSpringConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStiffSpringConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStiffSpringConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStiffSpringConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpStiffSpringConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpStiffSpringConstraintData@@YAPBXXZ");
//};

//public: static void * hkpStiffSpringConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpStiffSpringConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpStiffSpringConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpStiffSpringConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpStiffSpringConstraintData::hkpStiffSpringConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpStiffSpringConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400C558
//{
//    mangled_ppc("merged_8400C558");
//};

//public: virtual hkpStiffSpringConstraintData::~hkpStiffSpringConstraintData(void)
//{
//    mangled_ppc("??1hkpStiffSpringConstraintData@@UAA@XZ");
//};

