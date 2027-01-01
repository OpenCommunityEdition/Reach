/* ---------- headers */

#include "havok\hkpdynamics\hkpHingeLimitsDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const AxisItems[] =
{
    { hkpHingeLimitsData::Atoms::AXIS_AXLE, "AXIS_AXLE" },
    { hkpHingeLimitsData::Atoms::AXIS_PERP_TO_AXLE_1, "AXIS_PERP_TO_AXLE_1" },
    { hkpHingeLimitsData::Atoms::AXIS_PERP_TO_AXLE_2, "AXIS_PERP_TO_AXLE_2" }
};

static hkInternalClassEnum const hkpHingeLimitsDataAtomsEnums[] =
{
    { "Axis", AxisItems, 3, 0, 0 }
};

hkClassEnum const * hkpHingeLimitsDataAtomsAxisEnum = reinterpret_cast<hkClassEnum const *>(hkpHingeLimitsDataAtomsEnums);

static hkInternalClassMember const hkpHingeLimitsDataAtomsClass_Members[] =
{
    { "rotations", &hkpSetLocalRotationsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpHingeLimitsData::Atoms, m_rotations), 0 },
    { "angLimit", &hkpAngLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpHingeLimitsData::Atoms, m_angLimit), 0 },
    { "2dAng", &hkp2dAngConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpHingeLimitsData::Atoms, m_2dAng), 0 }
};

hkClass const hkpHingeLimitsDataAtomsClass(
    "hkpHingeLimitsDataAtoms", 0, sizeof(hkpHingeLimitsData::Atoms), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpHingeLimitsDataAtomsEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpHingeLimitsDataAtomsClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpHingeLimitsData::Atoms::staticClass()
{
    return hkpHingeLimitsDataAtomsClass;
}

void finishLoadedObjecthkpHingeLimitsDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpHingeLimitsData::Atoms(flag);
}

void cleanupLoadedObjecthkpHingeLimitsDataAtoms(void * object)
{
    static_cast<hkpHingeLimitsData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpHingeLimitsDataAtomsTypeInfo("hkpHingeLimitsDataAtoms", finishLoadedObjecthkpHingeLimitsDataAtoms, cleanupLoadedObjecthkpHingeLimitsDataAtoms, 0);

static hkInternalClassMember const hkpHingeLimitsDataClass_Members[] =
{
    { "atoms", &hkpHingeLimitsDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpHingeLimitsData, m_atoms), 0 }
};

hkClass const hkpHingeLimitsDataClass(
    "hkpHingeLimitsData", &hkpConstraintDataClass, sizeof(hkpHingeLimitsData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpHingeLimitsDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpHingeLimitsData::staticClass()
{
    return hkpHingeLimitsDataClass;
}

void finishLoadedObjecthkpHingeLimitsData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpHingeLimitsData(flag);
}

void cleanupLoadedObjecthkpHingeLimitsData(void * object)
{
    static_cast<hkpHingeLimitsData *>(object)->~hkpHingeLimitsData();
}

void const * getVtablehkpHingeLimitsData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpHingeLimitsData)];
    } storage;
    new (storage.bytes) hkpHingeLimitsData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpHingeLimitsDataTypeInfo("hkpHingeLimitsData", finishLoadedObjecthkpHingeLimitsData, cleanupLoadedObjecthkpHingeLimitsData, getVtablehkpHingeLimitsData());

/* ---------- reverse engineering */

// const hkpHingeLimitsData::`RTTI Complete Object Locator'; // "??_R4hkpHingeLimitsData@@6B@"
// hkpHingeLimitsData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpHingeLimitsData@@8"
// hkpHingeLimitsData::`RTTI Base Class Array'; // "??_R2hkpHingeLimitsData@@8"
// hkpHingeLimitsData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpHingeLimitsData@@8"
// class hkClassEnum const *const hkpHingeLimitsDataAtomsAxisEnum; // "?hkpHingeLimitsDataAtomsAxisEnum@@3PBVhkClassEnum@@B"
// class hkpHingeLimitsData::`RTTI Type Descriptor'; // "??_R0?AVhkpHingeLimitsData@@@8"
// class hkClass const hkpHingeLimitsDataAtomsClass; // "?hkpHingeLimitsDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpHingeLimitsDataAtomsTypeInfo; // "?hkpHingeLimitsDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpHingeLimitsDataClass; // "?hkpHingeLimitsDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpHingeLimitsDataTypeInfo; // "?hkpHingeLimitsDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpHingeLimitsData::Atoms::staticClass(void);
// public: static class hkClass const & hkpHingeLimitsData::staticClass(void);
// void finishLoadedObjecthkpHingeLimitsDataAtoms(void *, int);
// void cleanupLoadedObjecthkpHingeLimitsDataAtoms(void *);
// void finishLoadedObjecthkpHingeLimitsData(void *, int);
// void cleanupLoadedObjecthkpHingeLimitsData(void *);
// void const * getVtablehkpHingeLimitsData(void);
// public: static void * hkpHingeLimitsData::Atoms::operator new(unsigned int, void *);
// public: hkpHingeLimitsData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpHingeLimitsData::hkpHingeLimitsData(class hkFinishLoadedObjectFlag);
// merged_8400EA90;
// public: virtual hkpHingeLimitsData::~hkpHingeLimitsData(void);

//public: static class hkClass const & hkpHingeLimitsData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpHingeLimitsData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpHingeLimitsData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpHingeLimitsData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpHingeLimitsDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpHingeLimitsDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpHingeLimitsDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpHingeLimitsDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpHingeLimitsData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpHingeLimitsData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpHingeLimitsData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpHingeLimitsData@@YAXPAX@Z");
//};

//void const * getVtablehkpHingeLimitsData(void)
//{
//    mangled_ppc("?getVtablehkpHingeLimitsData@@YAPBXXZ");
//};

//public: static void * hkpHingeLimitsData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpHingeLimitsData@@SAPAXIPAX@Z");
//};

//public: hkpHingeLimitsData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpHingeLimitsData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpHingeLimitsData::hkpHingeLimitsData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpHingeLimitsData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400EA90
//{
//    mangled_ppc("merged_8400EA90");
//};

//public: virtual hkpHingeLimitsData::~hkpHingeLimitsData(void)
//{
//    mangled_ppc("??1hkpHingeLimitsData@@UAA@XZ");
//};

