/* ---------- headers */

#include "havok\hkpdynamics\hkpStiffSpringChainDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpStiffSpringChainDataConstraintInfoClass_Members[] =
{
    { "pivotInA", 0, 0, 12, 0, 0, 0, offsetof(hkpStiffSpringChainData::ConstraintInfo, m_pivotInA), 0 },
    { "pivotInB", 0, 0, 12, 0, 0, 0, offsetof(hkpStiffSpringChainData::ConstraintInfo, m_pivotInB), 0 },
    { "springLength", 0, 0, 11, 0, 0, 0, offsetof(hkpStiffSpringChainData::ConstraintInfo, m_springLength), 0 }
};

hkClass const hkpStiffSpringChainDataConstraintInfoClass(
    "hkpStiffSpringChainDataConstraintInfo", 0, sizeof(hkpStiffSpringChainData::ConstraintInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStiffSpringChainDataConstraintInfoClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpStiffSpringChainData::ConstraintInfo::staticClass()
{
    return hkpStiffSpringChainDataConstraintInfoClass;
}

void cleanupLoadedObjecthkpStiffSpringChainDataConstraintInfo(void * object)
{
    static_cast<hkpStiffSpringChainData::ConstraintInfo *>(object)->~ConstraintInfo();
}

hkTypeInfo const hkpStiffSpringChainDataConstraintInfoTypeInfo("hkpStiffSpringChainDataConstraintInfo", 0, cleanupLoadedObjecthkpStiffSpringChainDataConstraintInfo, 0);

static hkInternalClassMember const hkpStiffSpringChainDataClass_Members[] =
{
    { "atoms", &hkpBridgeAtomsClass, 0, 25, 0, 0, 0, offsetof(hkpStiffSpringChainData, m_atoms), 0 },
    { "infos", &hkpStiffSpringChainDataConstraintInfoClass, 0, 22, 25, 0, 0, offsetof(hkpStiffSpringChainData, m_infos), 0 },
    { "tau", 0, 0, 11, 0, 0, 0, offsetof(hkpStiffSpringChainData, m_tau), 0 },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpStiffSpringChainData, m_damping), 0 },
    { "cfm", 0, 0, 11, 0, 0, 0, offsetof(hkpStiffSpringChainData, m_cfm), 0 }
};

hkClass const hkpStiffSpringChainDataClass(
    "hkpStiffSpringChainData", &hkpConstraintChainDataClass, sizeof(hkpStiffSpringChainData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStiffSpringChainDataClass_Members), 5,
    0, 0, 0, 0);

hkClass const & hkpStiffSpringChainData::staticClass()
{
    return hkpStiffSpringChainDataClass;
}

void finishLoadedObjecthkpStiffSpringChainData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStiffSpringChainData(flag);
}

void cleanupLoadedObjecthkpStiffSpringChainData(void * object)
{
    static_cast<hkpStiffSpringChainData *>(object)->~hkpStiffSpringChainData();
}

void const * getVtablehkpStiffSpringChainData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpStiffSpringChainData)];
    } storage;
    new (storage.bytes) hkpStiffSpringChainData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpStiffSpringChainDataTypeInfo("hkpStiffSpringChainData", finishLoadedObjecthkpStiffSpringChainData, cleanupLoadedObjecthkpStiffSpringChainData, getVtablehkpStiffSpringChainData());

/* ---------- reverse engineering */

// class hkClass const hkpStiffSpringChainDataConstraintInfoClass; // "?hkpStiffSpringChainDataConstraintInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStiffSpringChainDataConstraintInfoTypeInfo; // "?hkpStiffSpringChainDataConstraintInfoTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpStiffSpringChainDataClass; // "?hkpStiffSpringChainDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStiffSpringChainDataTypeInfo; // "?hkpStiffSpringChainDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpStiffSpringChainData::ConstraintInfo::staticClass(void);
// public: static class hkClass const & hkpStiffSpringChainData::staticClass(void);
// void cleanupLoadedObjecthkpStiffSpringChainDataConstraintInfo(void *);
// void finishLoadedObjecthkpStiffSpringChainData(void *, int);
// void cleanupLoadedObjecthkpStiffSpringChainData(void *);
// void const * getVtablehkpStiffSpringChainData(void);
// public: static void * hkpStiffSpringChainData::operator new(unsigned int, void *);

//public: static class hkClass const & hkpStiffSpringChainData::ConstraintInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@ConstraintInfo@hkpStiffSpringChainData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpStiffSpringChainData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpStiffSpringChainData@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpStiffSpringChainDataConstraintInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStiffSpringChainDataConstraintInfo@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpStiffSpringChainData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStiffSpringChainData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStiffSpringChainData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStiffSpringChainData@@YAXPAX@Z");
//};

//void const * getVtablehkpStiffSpringChainData(void)
//{
//    mangled_ppc("?getVtablehkpStiffSpringChainData@@YAPBXXZ");
//};

//public: static void * hkpStiffSpringChainData::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpStiffSpringChainData@@SAPAXIPAX@Z");
//};

