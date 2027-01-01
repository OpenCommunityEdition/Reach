/* ---------- headers */

#include "havok\hkpdynamics\hkpPointToPathConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const OrientationConstraintTypeItems[] =
{
    { hkpPointToPathConstraintData::CONSTRAIN_ORIENTATION_INVALID, "CONSTRAIN_ORIENTATION_INVALID" },
    { hkpPointToPathConstraintData::CONSTRAIN_ORIENTATION_NONE, "CONSTRAIN_ORIENTATION_NONE" },
    { hkpPointToPathConstraintData::CONSTRAIN_ORIENTATION_ALLOW_SPIN, "CONSTRAIN_ORIENTATION_ALLOW_SPIN" },
    { hkpPointToPathConstraintData::CONSTRAIN_ORIENTATION_TO_PATH, "CONSTRAIN_ORIENTATION_TO_PATH" },
    { hkpPointToPathConstraintData::CONSTRAIN_ORIENTATION_MAX_ID, "CONSTRAIN_ORIENTATION_MAX_ID" }
};

static hkInternalClassEnum const hkpPointToPathConstraintDataEnums[] =
{
    { "OrientationConstraintType", OrientationConstraintTypeItems, 5, 0, 0 }
};

hkClassEnum const * hkpPointToPathConstraintDataOrientationConstraintTypeEnum = reinterpret_cast<hkClassEnum const *>(hkpPointToPathConstraintDataEnums);

hkInternalClassMember const hkpPointToPathConstraintData::Members[] =
{
    { "atoms", &hkpBridgeAtomsClass, 0, 25, 0, 0, 0, offsetof(hkpPointToPathConstraintData, m_atoms), 0 },
    { "path", &hkpParametricCurveClass, 0, 20, 25, 0, 0, offsetof(hkpPointToPathConstraintData, m_path), 0 },
    { "maxFrictionForce", 0, 0, 11, 0, 0, 0, offsetof(hkpPointToPathConstraintData, m_maxFrictionForce), 0 },
    { "angularConstrainedDOF", 0, hkpPointToPathConstraintDataOrientationConstraintTypeEnum, 24, 3, 0, 0, offsetof(hkpPointToPathConstraintData, m_angularConstrainedDOF), 0 },
    { "transform_OS_KS", 0, 0, 18, 0, 2, 0, offsetof(hkpPointToPathConstraintData, m_transform_OS_KS), 0 }
};

hkClass const hkpPointToPathConstraintDataClass(
    "hkpPointToPathConstraintData", &hkpConstraintDataClass, sizeof(hkpPointToPathConstraintData), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpPointToPathConstraintDataEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpPointToPathConstraintData::Members), 5,
    0, 0, 0, 0);

hkClass const & hkpPointToPathConstraintData::staticClass()
{
    return hkpPointToPathConstraintDataClass;
}

void finishLoadedObjecthkpPointToPathConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPointToPathConstraintData(flag);
}

void cleanupLoadedObjecthkpPointToPathConstraintData(void * object)
{
    static_cast<hkpPointToPathConstraintData *>(object)->~hkpPointToPathConstraintData();
}

void const * getVtablehkpPointToPathConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPointToPathConstraintData)];
    } storage;
    new (storage.bytes) hkpPointToPathConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPointToPathConstraintDataTypeInfo("hkpPointToPathConstraintData", finishLoadedObjecthkpPointToPathConstraintData, cleanupLoadedObjecthkpPointToPathConstraintData, getVtablehkpPointToPathConstraintData());

/* ---------- reverse engineering */

// const hkpPointToPathConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpPointToPathConstraintData@@6B@"
// hkpPointToPathConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPointToPathConstraintData@@8"
// hkpPointToPathConstraintData::`RTTI Base Class Array'; // "??_R2hkpPointToPathConstraintData@@8"
// hkpPointToPathConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPointToPathConstraintData@@8"
// class hkClassEnum const *const hkpPointToPathConstraintDataOrientationConstraintTypeEnum; // "?hkpPointToPathConstraintDataOrientationConstraintTypeEnum@@3PBVhkClassEnum@@B"
// public: static struct hkInternalClassMember const *const const hkpPointToPathConstraintData::Members; // "?Members@hkpPointToPathConstraintData@@2QBUhkInternalClassMember@@B"
// class hkpPointToPathConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpPointToPathConstraintData@@@8"
// class hkClass const hkpPointToPathConstraintDataClass; // "?hkpPointToPathConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPointToPathConstraintDataTypeInfo; // "?hkpPointToPathConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPointToPathConstraintData::staticClass(void);
// void finishLoadedObjecthkpPointToPathConstraintData(void *, int);
// void cleanupLoadedObjecthkpPointToPathConstraintData(void *);
// void const * getVtablehkpPointToPathConstraintData(void);
// public: hkpPointToPathConstraintData::hkpPointToPathConstraintData(class hkFinishLoadedObjectFlag);
// merged_840115D8;
// public: hkEnum<enum hkpPointToPathConstraintData::OrientationConstraintType, signed char>::hkEnum<enum hkpPointToPathConstraintData::OrientationConstraintType, signed char>(void);

//public: static class hkClass const & hkpPointToPathConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPointToPathConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPointToPathConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPointToPathConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPointToPathConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPointToPathConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpPointToPathConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpPointToPathConstraintData@@YAPBXXZ");
//};

//public: hkpPointToPathConstraintData::hkpPointToPathConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPointToPathConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_840115D8
//{
//    mangled_ppc("merged_840115D8");
//};

//public: hkEnum<enum hkpPointToPathConstraintData::OrientationConstraintType, signed char>::hkEnum<enum hkpPointToPathConstraintData::OrientationConstraintType, signed char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4OrientationConstraintType@hkpPointToPathConstraintData@@C@@QAA@XZ");
//};

