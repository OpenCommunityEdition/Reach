/* ---------- headers */

#include "havok\hkpdynamics\hkpPulleyConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpPulleyConstraintDataAtomsClass_Members[] =
{
    { "translations", &hkpSetLocalTranslationsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPulleyConstraintData::Atoms, m_translations), 0 },
    { "pulley", &hkpPulleyConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpPulleyConstraintData::Atoms, m_pulley), 0 }
};

hkClass const hkpPulleyConstraintDataAtomsClass(
    "hkpPulleyConstraintDataAtoms", 0, sizeof(hkpPulleyConstraintData::Atoms), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPulleyConstraintDataAtomsClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpPulleyConstraintData::Atoms::staticClass()
{
    return hkpPulleyConstraintDataAtomsClass;
}

void finishLoadedObjecthkpPulleyConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPulleyConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpPulleyConstraintDataAtoms(void * object)
{
    static_cast<hkpPulleyConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpPulleyConstraintDataAtomsTypeInfo("hkpPulleyConstraintDataAtoms", finishLoadedObjecthkpPulleyConstraintDataAtoms, cleanupLoadedObjecthkpPulleyConstraintDataAtoms, 0);

static hkInternalClassMember const hkpPulleyConstraintDataClass_Members[] =
{
    { "atoms", &hkpPulleyConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpPulleyConstraintData, m_atoms), 0 }
};

hkClass const hkpPulleyConstraintDataClass(
    "hkpPulleyConstraintData", &hkpConstraintDataClass, sizeof(hkpPulleyConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPulleyConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpPulleyConstraintData::staticClass()
{
    return hkpPulleyConstraintDataClass;
}

void finishLoadedObjecthkpPulleyConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPulleyConstraintData(flag);
}

void cleanupLoadedObjecthkpPulleyConstraintData(void * object)
{
    static_cast<hkpPulleyConstraintData *>(object)->~hkpPulleyConstraintData();
}

void const * getVtablehkpPulleyConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPulleyConstraintData)];
    } storage;
    new (storage.bytes) hkpPulleyConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPulleyConstraintDataTypeInfo("hkpPulleyConstraintData", finishLoadedObjecthkpPulleyConstraintData, cleanupLoadedObjecthkpPulleyConstraintData, getVtablehkpPulleyConstraintData());

/* ---------- reverse engineering */

// const hkpPulleyConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpPulleyConstraintData@@6B@"
// hkpPulleyConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPulleyConstraintData@@8"
// hkpPulleyConstraintData::`RTTI Base Class Array'; // "??_R2hkpPulleyConstraintData@@8"
// hkpPulleyConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPulleyConstraintData@@8"
// class hkpPulleyConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpPulleyConstraintData@@@8"
// class hkClass const hkpPulleyConstraintDataAtomsClass; // "?hkpPulleyConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPulleyConstraintDataAtomsTypeInfo; // "?hkpPulleyConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPulleyConstraintDataClass; // "?hkpPulleyConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPulleyConstraintDataTypeInfo; // "?hkpPulleyConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPulleyConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpPulleyConstraintData::staticClass(void);
// void finishLoadedObjecthkpPulleyConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpPulleyConstraintDataAtoms(void *);
// void finishLoadedObjecthkpPulleyConstraintData(void *, int);
// void cleanupLoadedObjecthkpPulleyConstraintData(void *);
// void const * getVtablehkpPulleyConstraintData(void);
// public: static void * hkpPulleyConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpPulleyConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpPulleyConstraintData::hkpPulleyConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400D978;
// public: virtual hkpPulleyConstraintData::~hkpPulleyConstraintData(void);

//public: static class hkClass const & hkpPulleyConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpPulleyConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpPulleyConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPulleyConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPulleyConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPulleyConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPulleyConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPulleyConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpPulleyConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPulleyConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPulleyConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPulleyConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpPulleyConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpPulleyConstraintData@@YAPBXXZ");
//};

//public: static void * hkpPulleyConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpPulleyConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpPulleyConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpPulleyConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpPulleyConstraintData::hkpPulleyConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPulleyConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400D978
//{
//    mangled_ppc("merged_8400D978");
//};

//public: virtual hkpPulleyConstraintData::~hkpPulleyConstraintData(void)
//{
//    mangled_ppc("??1hkpPulleyConstraintData@@UAA@XZ");
//};

