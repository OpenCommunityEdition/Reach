/* ---------- headers */

#include "havok\hkpdynamics\hkpRotationalConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpRotationalConstraintDataAtomsClass_Members[] =
{
    { "rotations", &hkpSetLocalRotationsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRotationalConstraintData::Atoms, m_rotations), 0 },
    { "ang", &hkpAngConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRotationalConstraintData::Atoms, m_ang), 0 }
};

hkClass const hkpRotationalConstraintDataAtomsClass(
    "hkpRotationalConstraintDataAtoms", 0, sizeof(hkpRotationalConstraintData::Atoms), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpRotationalConstraintDataAtomsClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpRotationalConstraintData::Atoms::staticClass()
{
    return hkpRotationalConstraintDataAtomsClass;
}

void finishLoadedObjecthkpRotationalConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRotationalConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpRotationalConstraintDataAtoms(void * object)
{
    static_cast<hkpRotationalConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpRotationalConstraintDataAtomsTypeInfo("hkpRotationalConstraintDataAtoms", finishLoadedObjecthkpRotationalConstraintDataAtoms, cleanupLoadedObjecthkpRotationalConstraintDataAtoms, 0);

static hkInternalClassMember const hkpRotationalConstraintDataClass_Members[] =
{
    { "atoms", &hkpRotationalConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpRotationalConstraintData, m_atoms), 0 }
};

hkClass const hkpRotationalConstraintDataClass(
    "hkpRotationalConstraintData", &hkpConstraintDataClass, sizeof(hkpRotationalConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpRotationalConstraintDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpRotationalConstraintData::staticClass()
{
    return hkpRotationalConstraintDataClass;
}

void finishLoadedObjecthkpRotationalConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRotationalConstraintData(flag);
}

void cleanupLoadedObjecthkpRotationalConstraintData(void * object)
{
    static_cast<hkpRotationalConstraintData *>(object)->~hkpRotationalConstraintData();
}

void const * getVtablehkpRotationalConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpRotationalConstraintData)];
    } storage;
    new (storage.bytes) hkpRotationalConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpRotationalConstraintDataTypeInfo("hkpRotationalConstraintData", finishLoadedObjecthkpRotationalConstraintData, cleanupLoadedObjecthkpRotationalConstraintData, getVtablehkpRotationalConstraintData());

/* ---------- reverse engineering */

// const hkpRotationalConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpRotationalConstraintData@@6B@"
// hkpRotationalConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRotationalConstraintData@@8"
// hkpRotationalConstraintData::`RTTI Base Class Array'; // "??_R2hkpRotationalConstraintData@@8"
// hkpRotationalConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRotationalConstraintData@@8"
// class hkpRotationalConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpRotationalConstraintData@@@8"
// class hkClass const hkpRotationalConstraintDataAtomsClass; // "?hkpRotationalConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRotationalConstraintDataAtomsTypeInfo; // "?hkpRotationalConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpRotationalConstraintDataClass; // "?hkpRotationalConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRotationalConstraintDataTypeInfo; // "?hkpRotationalConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpRotationalConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpRotationalConstraintData::staticClass(void);
// void finishLoadedObjecthkpRotationalConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpRotationalConstraintDataAtoms(void *);
// void finishLoadedObjecthkpRotationalConstraintData(void *, int);
// void cleanupLoadedObjecthkpRotationalConstraintData(void *);
// void const * getVtablehkpRotationalConstraintData(void);
// public: static void * hkpRotationalConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpRotationalConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpRotationalConstraintData::hkpRotationalConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400CEB0;
// public: virtual hkpRotationalConstraintData::~hkpRotationalConstraintData(void);

//public: static class hkClass const & hkpRotationalConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpRotationalConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpRotationalConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpRotationalConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpRotationalConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRotationalConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRotationalConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRotationalConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpRotationalConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRotationalConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRotationalConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRotationalConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpRotationalConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpRotationalConstraintData@@YAPBXXZ");
//};

//public: static void * hkpRotationalConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpRotationalConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpRotationalConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpRotationalConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpRotationalConstraintData::hkpRotationalConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpRotationalConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400CEB0
//{
//    mangled_ppc("merged_8400CEB0");
//};

//public: virtual hkpRotationalConstraintData::~hkpRotationalConstraintData(void)
//{
//    mangled_ppc("??1hkpRotationalConstraintData@@UAA@XZ");
//};

