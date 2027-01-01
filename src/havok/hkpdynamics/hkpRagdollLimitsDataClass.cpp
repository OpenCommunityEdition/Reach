/* ---------- headers */

#include "havok\hkpdynamics\hkpRagdollLimitsDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const AxisItems[] =
{
    { hkpRagdollLimitsData::Atoms::AXIS_TWIST, "AXIS_TWIST" },
    { hkpRagdollLimitsData::Atoms::AXIS_PLANES, "AXIS_PLANES" },
    { hkpRagdollLimitsData::Atoms::AXIS_CROSS_PRODUCT, "AXIS_CROSS_PRODUCT" }
};

static hkInternalClassEnum const hkpRagdollLimitsDataAtomsEnums[] =
{
    { "Axis", AxisItems, 3, 0, 0 }
};

hkClassEnum const * hkpRagdollLimitsDataAtomsAxisEnum = reinterpret_cast<hkClassEnum const *>(hkpRagdollLimitsDataAtomsEnums);

static hkInternalClassMember const hkpRagdollLimitsDataAtomsClass_Members[] =
{
    { "rotations", &hkpSetLocalRotationsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollLimitsData::Atoms, m_rotations), 0 },
    { "twistLimit", &hkpTwistLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollLimitsData::Atoms, m_twistLimit), 0 },
    { "coneLimit", &hkpConeLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollLimitsData::Atoms, m_coneLimit), 0 },
    { "planesLimit", &hkpConeLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpRagdollLimitsData::Atoms, m_planesLimit), 0 }
};

hkClass const hkpRagdollLimitsDataAtomsClass(
    "hkpRagdollLimitsDataAtoms", 0, sizeof(hkpRagdollLimitsData::Atoms), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpRagdollLimitsDataAtomsEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpRagdollLimitsDataAtomsClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpRagdollLimitsData::Atoms::staticClass()
{
    return hkpRagdollLimitsDataAtomsClass;
}

void finishLoadedObjecthkpRagdollLimitsDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRagdollLimitsData::Atoms(flag);
}

void cleanupLoadedObjecthkpRagdollLimitsDataAtoms(void * object)
{
    static_cast<hkpRagdollLimitsData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpRagdollLimitsDataAtomsTypeInfo("hkpRagdollLimitsDataAtoms", finishLoadedObjecthkpRagdollLimitsDataAtoms, cleanupLoadedObjecthkpRagdollLimitsDataAtoms, 0);

static hkInternalClassMember const hkpRagdollLimitsDataClass_Members[] =
{
    { "atoms", &hkpRagdollLimitsDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpRagdollLimitsData, m_atoms), 0 }
};

hkClass const hkpRagdollLimitsDataClass(
    "hkpRagdollLimitsData", &hkpConstraintDataClass, sizeof(hkpRagdollLimitsData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpRagdollLimitsDataClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpRagdollLimitsData::staticClass()
{
    return hkpRagdollLimitsDataClass;
}

void finishLoadedObjecthkpRagdollLimitsData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRagdollLimitsData(flag);
}

void cleanupLoadedObjecthkpRagdollLimitsData(void * object)
{
    static_cast<hkpRagdollLimitsData *>(object)->~hkpRagdollLimitsData();
}

void const * getVtablehkpRagdollLimitsData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpRagdollLimitsData)];
    } storage;
    new (storage.bytes) hkpRagdollLimitsData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpRagdollLimitsDataTypeInfo("hkpRagdollLimitsData", finishLoadedObjecthkpRagdollLimitsData, cleanupLoadedObjecthkpRagdollLimitsData, getVtablehkpRagdollLimitsData());

/* ---------- reverse engineering */

// const hkpRagdollLimitsData::`RTTI Complete Object Locator'; // "??_R4hkpRagdollLimitsData@@6B@"
// hkpRagdollLimitsData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRagdollLimitsData@@8"
// hkpRagdollLimitsData::`RTTI Base Class Array'; // "??_R2hkpRagdollLimitsData@@8"
// hkpRagdollLimitsData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRagdollLimitsData@@8"
// class hkClassEnum const *const hkpRagdollLimitsDataAtomsAxisEnum; // "?hkpRagdollLimitsDataAtomsAxisEnum@@3PBVhkClassEnum@@B"
// class hkpRagdollLimitsData::`RTTI Type Descriptor'; // "??_R0?AVhkpRagdollLimitsData@@@8"
// class hkClass const hkpRagdollLimitsDataAtomsClass; // "?hkpRagdollLimitsDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRagdollLimitsDataAtomsTypeInfo; // "?hkpRagdollLimitsDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpRagdollLimitsDataClass; // "?hkpRagdollLimitsDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRagdollLimitsDataTypeInfo; // "?hkpRagdollLimitsDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpRagdollLimitsData::Atoms::staticClass(void);
// public: static class hkClass const & hkpRagdollLimitsData::staticClass(void);
// void finishLoadedObjecthkpRagdollLimitsDataAtoms(void *, int);
// void cleanupLoadedObjecthkpRagdollLimitsDataAtoms(void *);
// void finishLoadedObjecthkpRagdollLimitsData(void *, int);
// void cleanupLoadedObjecthkpRagdollLimitsData(void *);
// void const * getVtablehkpRagdollLimitsData(void);
// public: static void * hkpRagdollLimitsData::Atoms::operator new(unsigned int, void *);
// public: hkpRagdollLimitsData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpRagdollLimitsData::hkpRagdollLimitsData(class hkFinishLoadedObjectFlag);
// public: class hkBool hkpRagdollLimitsData::getConeLimitStabilization(void) const;
// merged_8400D298;
// public: virtual hkpRagdollLimitsData::~hkpRagdollLimitsData(void);

//public: static class hkClass const & hkpRagdollLimitsData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpRagdollLimitsData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpRagdollLimitsData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpRagdollLimitsData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpRagdollLimitsDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRagdollLimitsDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRagdollLimitsDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRagdollLimitsDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpRagdollLimitsData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRagdollLimitsData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRagdollLimitsData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRagdollLimitsData@@YAXPAX@Z");
//};

//void const * getVtablehkpRagdollLimitsData(void)
//{
//    mangled_ppc("?getVtablehkpRagdollLimitsData@@YAPBXXZ");
//};

//public: static void * hkpRagdollLimitsData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpRagdollLimitsData@@SAPAXIPAX@Z");
//};

//public: hkpRagdollLimitsData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpRagdollLimitsData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpRagdollLimitsData::hkpRagdollLimitsData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpRagdollLimitsData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: class hkBool hkpRagdollLimitsData::getConeLimitStabilization(void) const
//{
//    mangled_ppc("?getConeLimitStabilization@hkpRagdollLimitsData@@QBA?AVhkBool@@XZ");
//};

//merged_8400D298
//{
//    mangled_ppc("merged_8400D298");
//};

//public: virtual hkpRagdollLimitsData::~hkpRagdollLimitsData(void)
//{
//    mangled_ppc("??1hkpRagdollLimitsData@@UAA@XZ");
//};

