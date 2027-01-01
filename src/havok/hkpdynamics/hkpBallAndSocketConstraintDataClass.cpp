/* ---------- headers */

#include "havok\hkpdynamics\hkpBallAndSocketConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpBallAndSocketConstraintDataAtomsClass_Members[] =
{
    { "pivots", &hkpSetLocalTranslationsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpBallAndSocketConstraintData::Atoms, m_pivots), 0 },
    { "ballSocket", &hkpBallSocketConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpBallAndSocketConstraintData::Atoms, m_ballSocket), 0 }
};

hkClass const hkpBallAndSocketConstraintDataAtomsClass(
    "hkpBallAndSocketConstraintDataAtoms", 0, sizeof(hkpBallAndSocketConstraintData::Atoms), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBallAndSocketConstraintDataAtomsClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpBallAndSocketConstraintData::Atoms::staticClass()
{
    return hkpBallAndSocketConstraintDataAtomsClass;
}

void finishLoadedObjecthkpBallAndSocketConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBallAndSocketConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms(void * object)
{
    static_cast<hkpBallAndSocketConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpBallAndSocketConstraintDataAtomsTypeInfo("hkpBallAndSocketConstraintDataAtoms", finishLoadedObjecthkpBallAndSocketConstraintDataAtoms, cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms, 0);

static hkInternalClassMember const hkpBallAndSocketConstraintDataClass_Members[] =
{
    { "atoms", &hkpBallAndSocketConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpBallAndSocketConstraintData, m_atoms), 0 }
};

hkClass const hkpBallAndSocketConstraintDataClass(
    "hkpBallAndSocketConstraintData", &hkpConstraintDataClass, sizeof(hkpBallAndSocketConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBallAndSocketConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpBallAndSocketConstraintData::staticClass()
{
    return hkpBallAndSocketConstraintDataClass;
}

void finishLoadedObjecthkpBallAndSocketConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBallAndSocketConstraintData(flag);
}

void cleanupLoadedObjecthkpBallAndSocketConstraintData(void * object)
{
    static_cast<hkpBallAndSocketConstraintData *>(object)->~hkpBallAndSocketConstraintData();
}

void const * getVtablehkpBallAndSocketConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpBallAndSocketConstraintData)];
    } storage;
    new (storage.bytes) hkpBallAndSocketConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpBallAndSocketConstraintDataTypeInfo("hkpBallAndSocketConstraintData", finishLoadedObjecthkpBallAndSocketConstraintData, cleanupLoadedObjecthkpBallAndSocketConstraintData, getVtablehkpBallAndSocketConstraintData());

/* ---------- reverse engineering */

// const hkpBallAndSocketConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpBallAndSocketConstraintData@@6B@"
// hkpBallAndSocketConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpBallAndSocketConstraintData@@8"
// hkpBallAndSocketConstraintData::`RTTI Base Class Array'; // "??_R2hkpBallAndSocketConstraintData@@8"
// hkpBallAndSocketConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpBallAndSocketConstraintData@@8"
// class hkpBallAndSocketConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpBallAndSocketConstraintData@@@8"
// class hkClass const hkpBallAndSocketConstraintDataAtomsClass; // "?hkpBallAndSocketConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBallAndSocketConstraintDataAtomsTypeInfo; // "?hkpBallAndSocketConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpBallAndSocketConstraintDataClass; // "?hkpBallAndSocketConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBallAndSocketConstraintDataTypeInfo; // "?hkpBallAndSocketConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpBallAndSocketConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpBallAndSocketConstraintData::staticClass(void);
// void finishLoadedObjecthkpBallAndSocketConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms(void *);
// void finishLoadedObjecthkpBallAndSocketConstraintData(void *, int);
// void cleanupLoadedObjecthkpBallAndSocketConstraintData(void *);
// void const * getVtablehkpBallAndSocketConstraintData(void);
// public: static void * hkpBallAndSocketConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpBallAndSocketConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpBallAndSocketConstraintData::hkpBallAndSocketConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400FFA8;
// public: virtual hkpBallAndSocketConstraintData::~hkpBallAndSocketConstraintData(void);

//public: static class hkClass const & hkpBallAndSocketConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpBallAndSocketConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpBallAndSocketConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpBallAndSocketConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpBallAndSocketConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpBallAndSocketConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpBallAndSocketConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpBallAndSocketConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpBallAndSocketConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBallAndSocketConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpBallAndSocketConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpBallAndSocketConstraintData@@YAPBXXZ");
//};

//public: static void * hkpBallAndSocketConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpBallAndSocketConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpBallAndSocketConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpBallAndSocketConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpBallAndSocketConstraintData::hkpBallAndSocketConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpBallAndSocketConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400FFA8
//{
//    mangled_ppc("merged_8400FFA8");
//};

//public: virtual hkpBallAndSocketConstraintData::~hkpBallAndSocketConstraintData(void)
//{
//    mangled_ppc("??1hkpBallAndSocketConstraintData@@UAA@XZ");
//};

