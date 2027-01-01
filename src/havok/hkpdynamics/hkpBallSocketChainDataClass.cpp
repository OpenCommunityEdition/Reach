/* ---------- headers */

#include "havok\hkpdynamics\hkpBallSocketChainDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpBallSocketChainDataConstraintInfoClass_Members[] =
{
    { "pivotInA", 0, 0, 12, 0, 0, 0, offsetof(hkpBallSocketChainData::ConstraintInfo, m_pivotInA), 0 },
    { "pivotInB", 0, 0, 12, 0, 0, 0, offsetof(hkpBallSocketChainData::ConstraintInfo, m_pivotInB), 0 }
};

hkClass const hkpBallSocketChainDataConstraintInfoClass(
    "hkpBallSocketChainDataConstraintInfo", 0, sizeof(hkpBallSocketChainData::ConstraintInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBallSocketChainDataConstraintInfoClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpBallSocketChainData::ConstraintInfo::staticClass()
{
    return hkpBallSocketChainDataConstraintInfoClass;
}

void cleanupLoadedObjecthkpBallSocketChainDataConstraintInfo(void * object)
{
    static_cast<hkpBallSocketChainData::ConstraintInfo *>(object)->~ConstraintInfo();
}

hkTypeInfo const hkpBallSocketChainDataConstraintInfoTypeInfo("hkpBallSocketChainDataConstraintInfo", 0, cleanupLoadedObjecthkpBallSocketChainDataConstraintInfo, 0);

static hkInternalClassMember const hkpBallSocketChainDataClass_Members[] =
{
    { "atoms", &hkpBridgeAtomsClass, 0, 25, 0, 0, 0, offsetof(hkpBallSocketChainData, m_atoms), 0 },
    { "infos", &hkpBallSocketChainDataConstraintInfoClass, 0, 22, 25, 0, 0, offsetof(hkpBallSocketChainData, m_infos), 0 },
    { "tau", 0, 0, 11, 0, 0, 0, offsetof(hkpBallSocketChainData, m_tau), 0 },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpBallSocketChainData, m_damping), 0 },
    { "cfm", 0, 0, 11, 0, 0, 0, offsetof(hkpBallSocketChainData, m_cfm), 0 },
    { "maxErrorDistance", 0, 0, 11, 0, 0, 0, offsetof(hkpBallSocketChainData, m_maxErrorDistance), 0 }
};

hkClass const hkpBallSocketChainDataClass(
    "hkpBallSocketChainData", &hkpConstraintChainDataClass, sizeof(hkpBallSocketChainData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBallSocketChainDataClass_Members), 6,
    0, 0, 0, 0);

hkClass const & hkpBallSocketChainData::staticClass()
{
    return hkpBallSocketChainDataClass;
}

void finishLoadedObjecthkpBallSocketChainData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBallSocketChainData(flag);
}

void cleanupLoadedObjecthkpBallSocketChainData(void * object)
{
    static_cast<hkpBallSocketChainData *>(object)->~hkpBallSocketChainData();
}

void const * getVtablehkpBallSocketChainData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpBallSocketChainData)];
    } storage;
    new (storage.bytes) hkpBallSocketChainData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpBallSocketChainDataTypeInfo("hkpBallSocketChainData", finishLoadedObjecthkpBallSocketChainData, cleanupLoadedObjecthkpBallSocketChainData, getVtablehkpBallSocketChainData());

/* ---------- reverse engineering */

// class hkClass const hkpBallSocketChainDataConstraintInfoClass; // "?hkpBallSocketChainDataConstraintInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBallSocketChainDataConstraintInfoTypeInfo; // "?hkpBallSocketChainDataConstraintInfoTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpBallSocketChainDataClass; // "?hkpBallSocketChainDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBallSocketChainDataTypeInfo; // "?hkpBallSocketChainDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpBallSocketChainData::ConstraintInfo::staticClass(void);
// public: static class hkClass const & hkpBallSocketChainData::staticClass(void);
// void cleanupLoadedObjecthkpBallSocketChainDataConstraintInfo(void *);
// void finishLoadedObjecthkpBallSocketChainData(void *, int);
// void cleanupLoadedObjecthkpBallSocketChainData(void *);
// void const * getVtablehkpBallSocketChainData(void);
// public: static void * hkpBallSocketChainData::operator new(unsigned int, void *);

//public: static class hkClass const & hkpBallSocketChainData::ConstraintInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@ConstraintInfo@hkpBallSocketChainData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpBallSocketChainData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpBallSocketChainData@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpBallSocketChainDataConstraintInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBallSocketChainDataConstraintInfo@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpBallSocketChainData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpBallSocketChainData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpBallSocketChainData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBallSocketChainData@@YAXPAX@Z");
//};

//void const * getVtablehkpBallSocketChainData(void)
//{
//    mangled_ppc("?getVtablehkpBallSocketChainData@@YAPBXXZ");
//};

//public: static void * hkpBallSocketChainData::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpBallSocketChainData@@SAPAXIPAX@Z");
//};

